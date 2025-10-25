#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static char *name = "mahdiyar";
static char *family = "barzegar";
static int age = 27;

module_param(name, charp, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(name, "name of the user module");

module_param(family, charp, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(family, "family of the user module");

module_param(age, int, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(age, "age of the user module");

static int __init hello_init(void) {
    pr_info("hello-module initialized!\n");
    return 0;
}

static void __exit hello_exit(void) {
    pr_info("hello-module uninitialized!\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hello kernel module");
MODULE_AUTHOR("Mahdiyar Barzegar");