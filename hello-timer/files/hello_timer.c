#include <linux/module.h>
#include <linux/timer.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/jiffies.h>

extern unsigned long volatile jiffies;
static struct timer_list hello_timer;

static void hello_timer_expired(struct timer_list* t) {
    printk("%s called (%ld)\n", __FUNCTION__, jiffies);
}

static int __init hello_timer_init(void) {
    pr_info("Hello Timer module started\n");

    timer_setup(&hello_timer, hello_timer_expired, 0);

    printk("Setup timer to fire in 800ms (%ld)\n", jiffies);
    int err = mod_timer(&hello_timer, jiffies + msecs_to_jiffies(800));
    if (err) {
        pr_err("Hello Timer module failed to setup timer\n");
        return err;
    }
    return 0;
}

static void __exit hello_timer_cleanup(void) {
    int err = del_timer(&hello_timer);
    if (err) {
        pr_err("Hello Timer module unable to delete timer\n");
    }
    pr_info("Hello Timer module exit\n");
}

module_init(hello_timer_init);
module_exit(hello_timer_cleanup);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hello Timer driver");
MODULE_AUTHOR("Mahdiyar Barzegar");