#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/interrupt.h>

struct ext_data {
    unsigned long data;
    char msg[];
};

static struct ext_data my_data = {10, "Hello World"};

void tasklet_handler(struct tasklet_struct *t);

DECLARE_TASKLET(my_tasklet, tasklet_handler);

void tasklet_handler(struct tasklet_struct *t) {
    struct ext_data *pext = (struct ext_data *)t->data;

    printk(KERN_INFO "tasklet; data: %ld\tmsg: %s\n", pext->data, pext->msg);
}

static int __init tasklet_module_init(void) {
    my_tasklet.data = (unsigned long)&my_data;
    tasklet_schedule(&my_tasklet);
    return 0;
}

static void __exit tasklet_module_exit(void) {
    tasklet_kill(&my_tasklet);
}

module_init(tasklet_module_init);
module_exit(tasklet_module_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mahdiyar Barzegar");
