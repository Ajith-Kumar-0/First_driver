#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("AJITH");
MODULE_DESCRIPTION("MY FIRST LINUX DRIVER");

// RUNS WHEN YOU LOAD THE DRIVER INTO THE KERNEL

static int __init hello_init(void)

{
        printk(KERN_INFO "FIRST_DRIVER: Hello World from the Kernel!\n");
        return 0;
}

// RUNS WHEN YOU UNLOAD THE DRIVER FROM THE KERNEL

static void __exit hello_exit(void)

{
        printk(KERN_INFO "FIRST_DRIVER: Goodbye from the linux kernel!\n");
}

module_init(hello_init);
module_exit(hello_exit);
