# Lab 7: Your First Kernel Module

## Goal

The LKD payoff lab. Build and load a hello-world kernel module, then write
`taskwalk`: a module that creates `/proc/taskwalk` and walks the kernel's
task list, printing pid, comm, state, and parent pid for every process.
Your own `ps`, implemented from inside the kernel, reading the same
`task_struct`s LKD3 chapter 3 describes.

## Background reading

- LKD3 ch 3 (process management: `task_struct`, the task list), ch 17
  (modules), ch 18 (debugging, printk)
- `Documentation/kbuild/modules.rst` in the kernel source (online at
  kernel.org) for how out-of-tree builds work
- Linux Device Drivers 3rd ed (free online) ch 2 if you want more module
  mechanics
- Read `/proc/self/status` and `man 5 proc` to see what the real proc
  filesystem exposes per task

## Prerequisites

```
sudo apt install build-essential linux-headers-$(uname -r)
```

Secure Boot warning: if Secure Boot is enabled (`mokutil --sb-state`),
`insmod` of an unsigned module fails with "Key was rejected by service" or
taints refuse to load. Options: disable Secure Boot in firmware, or enroll
a MOK signing key. Check this BEFORE debugging "why won't it load".

## Spec

### Part A: hello module (`hello.c`, provided COMPLETE)

- `make` builds `hello.ko` against your running kernel's headers.
- `sudo insmod hello.ko`, check `sudo dmesg | tail`, see the hello line.
- `sudo rmmod hello`, see the goodbye line.
- `modinfo hello.ko` shows license/author/description.

### Part B: taskwalk (`taskwalk.c`, skeleton)

- On load: create `/proc/taskwalk` via `proc_create` + seq_file.
- On read: iterate every process with `for_each_process` under
  `rcu_read_lock()`, print one line per task:

  ```
  PID     PPID    STATE  COMM
  1       0       S      systemd
  2       0       S      kthreadd
  ...
  ```

- On unload: `proc_remove` the entry. `rmmod` must leave the system clean
  (no oops in dmesg, `/proc/taskwalk` gone).

### Stretch

- Add each task's scheduler vruntime (`task->se.vruntime`) as a column and
  watch relative values while a CPU hog runs.
- Add thread counting: for each process, walk `for_each_thread` and print
  the thread count.

## Milestones

1. Headers installed, `make` succeeds, both `.ko` files exist.
2. hello loads/unloads with correct dmesg lines.
3. `/proc/taskwalk` exists after `insmod taskwalk.ko` and `cat` shows output.
4. Line count sanity: `cat /proc/taskwalk | wc -l` within a few of
   `ps -e --no-headers | wc -l` (they race, exact match not expected).
5. Load/unload 10 times in a loop, dmesg clean, no leaks reported.

## Done when

- `tests/check.sh` passes (build + modinfo checks; loading is manual and
  root-only, the script does not insmod for you).
- Milestones 3-5 verified by hand.
- You can explain: why the walk needs `rcu_read_lock` (tasks can exit while
  you iterate; RCU keeps the memory alive for readers), what `comm` is
  (16-byte fixed name, not the full cmdline), and why this must be GPL
  licensed (`for_each_process` uses GPL-only exports).

## Hints

- The seq_file single-shot pattern (fine here, output is small):

  ```c
  static int taskwalk_show(struct seq_file *m, void *v) { ... }
  static int taskwalk_open(struct inode *inode, struct file *file)
  {
      return single_open(file, taskwalk_show, NULL);
  }
  static const struct proc_ops taskwalk_ops = {
      .proc_open    = taskwalk_open,
      .proc_read    = seq_read,
      .proc_lseek   = seq_lseek,
      .proc_release = single_release,
  };
  ```

  `struct proc_ops` replaced `file_operations` for procfs in kernel 5.6.
  LKD3 predates this: the book's concepts hold, its exact API does not.
- The iteration core you are writing:

  ```c
  struct task_struct *task;
  rcu_read_lock();
  for_each_process(task) {
      /* seq_printf one line: task->pid, task->real_parent->pid,
       * task_state_to_char(task), task->comm */
  }
  rcu_read_unlock();
  ```

- Includes you will need: `<linux/module.h>`, `<linux/proc_fs.h>`,
  `<linux/seq_file.h>`, `<linux/sched/signal.h>` (for `for_each_process`).
- `printk(KERN_INFO ...)` or the nicer `pr_info(...)`. Watch live with
  `sudo dmesg -w` in a second terminal.
- If your kernel is very new and an API moved again, the error messages
  from the build are your friend; grep the kernel headers under
  `/usr/src/linux-headers-$(uname -r)/include/`.
