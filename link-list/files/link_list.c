#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/module.h>

static int ip_num = 5;
module_param(ip_num, int, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(ip_num, "Number of the IP node that this driver handle");

static struct ip_node {
    struct list_head list;
    int id;
    char name[20];
    bool status;
};

LIST_HEAD(ip_list);

static int __init llist_init(void) {
    pr_info("link-list driver initialization started!\n");

    for(int i = 0; i < ip_num; i++) {
        struct ip_node *node = kzalloc(sizeof(struct ip_node), GFP_KERNEL);
        if(node == NULL) {
            return -ENOMEM;
        }

        INIT_LIST_HEAD(&node->list);
//        list_add(&node->list, &ip_list);
        list_add_tail(&node->list, &ip_list);

        node->id = i;
        node->status = true;
        snprintf(node->name, 20, "ip_%d", i);
    }

    return 0;
}

static void __exit llist_exit(void) {
    struct ip_node *node, *tmp;
    list_for_each_entry_safe(node, tmp, &ip_list, list) {
        printk(KERN_INFO "IP node %d, status: %d, name: %s\n", node->id, node->status, node->name);
        list_del(&node->list);
        kfree(node);
    }

    pr_info("link-list driver unloading!\n");
}

module_init(llist_init);
module_exit(llist_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mahdiyar Barzegar");
MODULE_DESCRIPTION("Link list module");