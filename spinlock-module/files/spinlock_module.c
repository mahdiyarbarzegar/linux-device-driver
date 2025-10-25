#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/spinlock.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/delay.h>

static spinlock_t global_spl;
static unsigned int global_counter = 0;
static struct task_struct *thread_1, *thread_2;

static int thread_function_1(void* pv){
    spinlock_t *spl = (spinlock_t *)pv;

    if(!spl){
        pr_err("spinlock received is null, thread '%s'\n", current->comm);
        return -EINVAL;
    }

    while(!kthread_should_stop()){
        if(!spin_is_locked(spl)){
           pr_info("Spinlock is not locked in thread function 1\r\n");
        }
        spin_lock(spl);
        if(spin_is_locked(spl)){
            pr_info("Spinlock is locked in thread function 1\r\n");
        }
        global_counter++;
        pr_info("Inside thread 1 %lu\n", global_counter);
        spin_unlock(spl);
        msleep(2000);
    }

    return 0;
}

int thread_function_2(void* pv){
    spinlock_t *spl = (spinlock_t *)pv;

    if(!spl){
        pr_err("spinlock received is null, thread '%s'\n", current->comm);
        return -EINVAL;
    }

    while(!kthread_should_stop()){
        spin_lock(spl);
        global_counter++;
        pr_info("Inside thread 2 %lu\n", global_counter);
        spin_unlock(spl);
        msleep(2000);
    }

    return 0;
}

static int __init spinlock_module_init(void) {
    spin_lock_init(&global_spl);

    thread_1 = kthread_run(thread_function_1, &global_spl, "Thread 1");
    if(IS_ERR(thread_1)){
        pr_err("Thread 1 creation failed\n");
        goto stop_thread_1;
    } else {
        pr_info("Thread 1 created successfully\n");
    }

    thread_2 = kthread_run(thread_function_2, &global_spl, "Thread 2");
    if(IS_ERR(thread_2)){
        pr_err("Thread 2 creation failed\n");
        goto stop_thread_2;
    } else {
        pr_info("Thread 2 created successfully\n");
    }

    return 0;

stop_thread_2:
    if(thread_2) kthread_stop(thread_2);
stop_thread_1:
    if(thread_1) kthread_stop(thread_1);

    return -ENODEV;
}

static void __exit spinlock_module_exit(void) {
    kthread_stop(thread_1);
    kthread_stop(thread_2);
    pr_info("Module unloaded\n");
}

module_init(spinlock_module_init);
module_exit(spinlock_module_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mahdiyar Barzegar");
MODULE_DESCRIPTION("A Module to test spinlock using kthreads");
