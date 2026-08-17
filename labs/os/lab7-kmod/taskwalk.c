/* Lab 7 Part B: /proc/taskwalk, walk the kernel task list (skeleton).
 *
 * Creates /proc/taskwalk; reading it should list every process:
 *   PID     PPID    STATE  COMM
 * See README hints for the exact loop.
 */
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/sched/signal.h>	/* for_each_process */
#include <linux/seq_file.h>

static int taskwalk_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%-7s %-7s %-5s %s\n", "PID", "PPID", "STATE", "COMM");

	/* TODO:
	 *   struct task_struct *task;
	 *   rcu_read_lock();
	 *   for_each_process(task) {
	 *       seq_printf(m, "%-7d %-7d %-5c %s\n",
	 *                  task->pid,
	 *                  task->real_parent->pid,
	 *                  task_state_to_char(task),
	 *                  task->comm);
	 *   }
	 *   rcu_read_unlock();
	 *
	 * Stretch: add task->se.vruntime as a column (u64, print with %llu).
	 */
	seq_puts(m, "(TODO: implement the walk)\n");
	return 0;
}

static int taskwalk_open(struct inode *inode, struct file *file)
{
	return single_open(file, taskwalk_show, NULL);
}

/* proc_ops replaced file_operations for procfs in kernel 5.6 (LKD3 shows
 * the old API; this is the current one). */
static const struct proc_ops taskwalk_ops = {
	.proc_open	= taskwalk_open,
	.proc_read	= seq_read,
	.proc_lseek	= seq_lseek,
	.proc_release	= single_release,
};

static struct proc_dir_entry *entry;

static int __init taskwalk_init(void)
{
	entry = proc_create("taskwalk", 0444, NULL, &taskwalk_ops);
	if (!entry)
		return -ENOMEM;
	pr_info("taskwalk: /proc/taskwalk created\n");
	return 0;
}

static void __exit taskwalk_exit(void)
{
	proc_remove(entry);
	pr_info("taskwalk: removed\n");
}

module_init(taskwalk_init);
module_exit(taskwalk_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Faizan");
MODULE_DESCRIPTION("Lab 7: walk the task list via /proc/taskwalk");
