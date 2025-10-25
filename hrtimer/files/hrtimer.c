#include <linux/module.h>
#include <linux/init.h>
#include <linux/hrtimer.h>
#include <linux/ktime.h>
#include <linux/kernel.h>

static struct hrtimer hr_timer;
static u32 count = 0;

static enum hrtimer_restart hrtimer_callback(struct hrtimer *hr_timer){
    pr_info("timer callback function called %d\n", count++);
    ktime_t cb_time = hrtimer_cb_get_time(hr_timer);
    hrtimer_forward(hr_timer, cb_time, ktime_set(3, 20));
    return HRTIMER_RESTART;
}

static int __init hrtimer_module_init(void){
    ktime_t k_time = ktime_set(4, 10);
    //hrtimer_init(&hr_timer, CLOCK_REALTIME, HRTIMER_MODE_REL);
    hrtimer_init(&hr_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
    hr_timer.function = &hrtimer_callback;
    hrtimer_start(&hr_timer, k_time, HRTIMER_MODE_REL);

    pr_info("HR-Timer initialized\n");
    return 0;
}

static void __exit hrtimer_module_exit(void){
    int err = hrtimer_cancel(&hr_timer);
    if (err)
        pr_err("hrtimer: timer was still active\n");

    pr_info("HR-Timer uninitialized\n");
}

module_init(hrtimer_module_init);
module_exit(hrtimer_module_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("A module to test high resolution timer");
MODULE_AUTHOR("Mahdiyar Barzegar");