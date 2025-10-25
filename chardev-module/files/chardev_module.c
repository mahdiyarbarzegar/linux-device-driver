#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/kdev_t.h>
#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/ioctl.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>


#define MODULE_NAME "chardev-module"
#define MEM_SIZE_BYTES 1024

#define CHRDEV_WRITE_VALUE _IOW('C', 0x1, uint32_t*)
#define CHRDEV_READ_VALUE _IOR('C', 0x2, uint32_t*)

static dev_t dev_id;
static struct class *dev_class;
static struct device *dev;
static struct cdev my_cdev;

struct memory {
    uint8_t *buffer;
    size_t size_bytes;
    struct mutex mtx;
    uint32_t value;
};
static struct memory mem;

static ssize_t cdev_read(struct file *, char __user *, size_t, loff_t *);
static ssize_t cdev_write(struct file *, const char __user *, size_t, loff_t *);
static long cdev_ioctl(struct file *, unsigned int, unsigned long);
static int cdev_open(struct inode *, struct file *);
static int cdev_release(struct inode *, struct file *);

static struct file_operations cdev_fops = {
    .owner = THIS_MODULE,
    .read = cdev_read,
    .write = cdev_write,
    .unlocked_ioctl = cdev_ioctl,
    .open = cdev_open,
    .release = cdev_release,
};

static int cdev_open(struct inode *inode, struct file *f){
    pr_info("cdev open ops called\n");
    return 0;
}

static int cdev_release(struct inode *inode, struct file *f){
    pr_info("cdev release ops called\n");
    return 0;
}

static ssize_t cdev_read(struct file *f, char __user * buf, size_t len, loff_t *offset){
    pr_info("%s: %s about to read %ld bytes from buffer position %lld\n", KBUILD_MODNAME, __func__, len, *offset);

    if (*offset >= mem.size_bytes){
        return -EINVAL;
    }

    size_t read_bytes = min(len, mem.size_bytes - *offset);
    copy_to_user(buf, mem.buffer + *offset, read_bytes);
    *offset += read_bytes;
    return read_bytes;
}

static ssize_t cdev_write(struct file *f, const char __user * buf, size_t len, loff_t *offset){
    pr_info("%s: %s about to write %ld bytes to buffer position %lld\n", KBUILD_MODNAME, __func__, len, *offset);

    if (*offset >= mem.size_bytes) {
        return -EINVAL;
    }

    size_t write_bytes = min(len, mem.size_bytes - *offset);
    mutex_lock(&mem.mtx);
    copy_from_user(mem.buffer + *offset, buf, write_bytes);
    *offset += write_bytes;
    mutex_unlock(&mem.mtx);
    return write_bytes;
}

static long cdev_ioctl(struct file *f, unsigned int cmd, unsigned long arg){
    switch (cmd) {
        case CHRDEV_WRITE_VALUE:
            return get_user(mem.value, (uint32_t*)arg);
        case CHRDEV_READ_VALUE:
            return put_user(mem.value, (uint32_t*)arg);
        default:
            return -ENOTTY;
    }
}

static int __init chardev_module_init(void) {
    int err;

    err = alloc_chrdev_region(&dev_id, 0, 1, MODULE_NAME);
    if (err != 0){
        pr_err("alloc_chrdev_region");
        return err;
    }

    dev_class = class_create("chardev");
    if(IS_ERR(dev_class)) {
        pr_err("class creation failed");
        goto unregister_chrdev;
    }

    dev = device_create(dev_class, NULL, dev_id, NULL, "chardev");
    if(IS_ERR(dev)) {
        pr_err("device create failed");
        goto remove_class;
    }

    cdev_init(&my_cdev, &cdev_fops);
    my_cdev.owner = THIS_MODULE;

    err = cdev_add(&my_cdev, dev_id, 1);
    if(err != 0) {
        pr_err("character device add failed");
        goto destroy_device;
    }

    mem.size_bytes = MEM_SIZE_BYTES;
    mem.buffer = (uint8_t *)kzalloc(mem.size_bytes, GFP_KERNEL);
    if(mem.buffer == 0) {
        pr_err("cannot allocate memory buffer");
        goto destroy_device;
    }
    mutex_init(&mem.mtx);

    pr_info("Major: %d\tMinor: %d\n", MAJOR(dev_id), MINOR(dev_id));

    pr_info("module initilazied successfully\n");
    return 0;

destroy_device:
    device_destroy(dev_class, dev_id);

remove_class:
    class_destroy(dev_class);

unregister_chrdev:
    unregister_chrdev_region(dev_id, 1);

    return -1;
}

static void __exit chardev_module_exit(void) {
    kfree(mem.buffer);
    device_destroy(dev_class, dev_id);
    class_destroy(dev_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_id, 1);
    pr_info("module uninitialized successfully\n");
}

module_init(chardev_module_init);
module_exit(chardev_module_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("An example of character device driver");
MODULE_AUTHOR("Mahdiyar Barzegar");