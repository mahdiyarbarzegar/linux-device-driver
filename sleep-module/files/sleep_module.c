#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/time.h>
#include <linux/delay.h>
#include <linux/workqueue.h>

static DECLARE_WAIT_QUEUE_HEAD(my_wq);
static int condition = 0;

static struct work_struct do_sleep_work;

static void do_sleep_callback(struct work_struct *work) {
    printk("Waitqueue module handler %s\n", __FUNCTION__);

    msleep(4000);

    pr_info("Wake up the sleeping module\n");

    condition = 1;
    wake_up_interruptible(&my_wq);
}

static int __init sleep_module_init(void) {
    pr_info("sleeo module init started!\n");

    INIT_WORK(&do_sleep_work, do_sleep_callback);
    schedule_work(&do_sleep_work);

    pr_info("going to sleep\n");
    wait_event_interruptible(my_wq, condition != 0);

    pr_info("woken up by the work job\n");
    return 0;
}

static void __exit sleep_module_exit(void) {
    pr_info("Waitqueue module exit\n");
}

module_init(sleep_module_init);
module_exit(sleep_module_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Kernel module that test sleeping mechanism");
MODULE_AUTHOR("Mahdiyar Barzegar");