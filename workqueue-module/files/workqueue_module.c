#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/workqueue.h>
#include <linux/slab.h>

struct workqueue_struct *workqueue;
struct work_ctx {
    struct work_struct work;
    unsigned long data;
};

static void work_handler(struct work_struct *work) {
    struct work_ctx *ctx = container_of(work, struct work_ctx, work);

    printk("Work queue module handler: %s, data is %lu\n", __FUNCTION__, ctx->data);

    kfree(ctx);
}

static int __init workqueue_module_init(void) {
    struct work_ctx* my_ctx = kmalloc(sizeof(struct work_ctx), GFP_KERNEL);
    my_ctx->data = 16;

    workqueue = create_singlethread_workqueue("my_singlethread_workqeueuu");
    INIT_WORK(&my_ctx->work, work_handler);
    queue_work(workqueue, &my_ctx->work);

    pr_info("workqueue module initialized\n");

    return 0;
}

static void __exit workqueue_module_exit(void) {
    flush_workqueue(workqueue);
    destroy_workqueue(workqueue);
    pr_info("workqueue module uninitialized\n");
}

module_init(workqueue_module_init);
module_exit(workqueue_module_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Workqueue module description");
MODULE_AUTHOR("Mahdiyar Barzegar");