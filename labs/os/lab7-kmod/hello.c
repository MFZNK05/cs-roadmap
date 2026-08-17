/* Lab 7 Part A: hello world kernel module. COMPLETE.
 *
 * Build:  make
 * Load:   sudo insmod hello.ko    then  sudo dmesg | tail
 * Unload: sudo rmmod hello
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/utsname.h>

static int __init hello_init(void)
{
	pr_info("hello: loaded into kernel %s\n", init_uts_ns.name.release);
	return 0;
}

static void __exit hello_exit(void)
{
	pr_info("hello: goodbye\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Faizan");
MODULE_DESCRIPTION("Lab 7 hello world module");
