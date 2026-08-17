// lab8-container: tinyctr, a minimal container runtime.
//
// Usage: sudo ./tinyctr run <cmd> [args...]
//
// Pattern: "run" re-execs /proc/self/exe as "child" inside new namespaces;
// "child" sets up the container view (hostname, rootfs, /proc, cgroup) and
// execs the target command.
package main

import (
	"fmt"
	"os"
	"os/exec"
	"syscall"
)

const rootfsPath = "rootfs" // populated by tests/get_rootfs.sh

func main() {
	if len(os.Args) < 3 {
		fmt.Fprintf(os.Stderr, "usage: %s run <cmd> [args...]\n", os.Args[0])
		os.Exit(1)
	}
	switch os.Args[1] {
	case "run":
		run()
	case "child":
		child()
	default:
		fmt.Fprintf(os.Stderr, "unknown command %q\n", os.Args[1])
		os.Exit(1)
	}
}

// run re-executes this binary as "child" inside new namespaces.
func run() {
	cmd := exec.Command("/proc/self/exe", append([]string{"child"}, os.Args[2:]...)...)
	cmd.Stdin, cmd.Stdout, cmd.Stderr = os.Stdin, os.Stdout, os.Stderr

	// TODO(m1): new UTS namespace: set Cloneflags in SysProcAttr
	//   cmd.SysProcAttr = &syscall.SysProcAttr{Cloneflags: syscall.CLONE_NEWUTS}
	// TODO(m2): add CLONE_NEWPID | CLONE_NEWNS
	// TODO(m4): create cgroup + memory.max here in the parent, then add
	//   cmd.Process.Pid to cgroup.procs after Start() (or do it from the
	//   child with "0"; see README hint)

	if err := cmd.Run(); err != nil {
		fmt.Fprintln(os.Stderr, "run:", err)
		os.Exit(1)
	}
}

// child runs inside the new namespaces; set up the container view then exec.
func child() {
	// TODO(m1): syscall.Sethostname([]byte("container"))

	// TODO(m3): syscall.Chroot(rootfsPath) + os.Chdir("/")
	//   (order: hostname, chroot, chdir, mount proc, exec)

	// TODO(m2): syscall.Mount("proc", "/proc", "proc", 0, "")
	//   after chroot so it lands inside the container's /proc

	argv := os.Args[2:]
	path, err := exec.LookPath(argv[0])
	if err != nil {
		fmt.Fprintln(os.Stderr, "child:", err)
		os.Exit(1)
	}
	if err := syscall.Exec(path, argv, os.Environ()); err != nil {
		fmt.Fprintln(os.Stderr, "exec:", err)
		os.Exit(1)
	}
}
