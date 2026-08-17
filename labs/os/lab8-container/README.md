# Lab 8: Container From Scratch (optional, Phase 11 week 30, ~1 weekend)

## Goal

Build `tinyctr`, a minimal container runtime in Go: namespaces + rootfs + cgroups v2. After this, "container" stops being a docker incantation and becomes three kernel features in a trench coat. Directly relevant to Neverinstall infra and to understanding what Kubernetes actually schedules.

In Go on purpose: the canonical reference talk is in Go, and this warms up Go before the 6.824 labs in Phase 10 (do this lab earlier if you want the warmup first, it has no Phase 11 dependency).

## Background

- Liz Rice, "Containers From Scratch" talk (GOTO 2018), search YouTube. Same author as your Learning eBPF book. Watch first, 40 min.
- man 7 namespaces, man 7 cgroups, man 2 clone, man 2 pivot_root
- LKD3 ch 3 clone flags section (you read it in Phase 6; namespaces are clone flags grown up)

## Spec

```
sudo ./tinyctr run <cmd> [args...]
```

Runs cmd inside: new UTS + PID + mount namespaces, its own rootfs, a cgroup with a memory limit.

Implementation pattern (the /proc/self/exe trick): `run` re-executes itself as `child` with CLONE_NEW* flags set via SysProcAttr; `child` does the inside-the-namespace setup (hostname, rootfs, /proc mount, cgroup) then execs the target command. The skeleton has both entry points stubbed.

## Milestones

1. **UTS namespace**: CLONE_NEWUTS, sethostname("container"). Verify: `hostname` inside differs, outside unchanged.
2. **PID namespace**: add CLONE_NEWPID, mount fresh /proc inside. Verify: `ps aux` inside shows your shell as PID 1 with a handful of processes.
3. **Rootfs**: chroot into an Alpine mini rootfs (tests/get_rootfs.sh downloads it) + chdir("/"). Verify: `/bin/sh` is Alpine's busybox, host filesystem invisible. Read the pivot_root man page NOTES on why real runtimes use pivot_root instead of chroot; write 3 sentences in NOTES.md.
4. **cgroup v2 memory limit**: create /sys/fs/cgroup/tinyctr, write memory.max=100M, add child pid to cgroup.procs. Verify: a memory hog inside gets OOM-killed at ~100M while the host stays healthy.
5. **Stretch, network namespace**: CLONE_NEWNET + veth pair, ping container from host. Fiddly, only if hungry.

## Done when

- [ ] All 4 core milestones verified with tests/check.sh (needs sudo)
- [ ] Memory hog demo: killed inside container at limit, unlimited outside
- [ ] Unmount/cleanup clean: no stale /proc mounts or cgroup dirs after exit
- [ ] NOTES.md: chroot vs pivot_root, and one paragraph mapping each milestone to the docker flag it replaces (-h, --pid, --rootfs via image, -m)

## Hints

- Order inside child matters: hostname, then chroot, then chdir, then mount proc, then exec.
- Mount proc AFTER chroot so it lands in the container's /proc.
- cgroup: do it at the top of child() before exec, writing your own pid (os.Getpid() is 1 in the namespace but cgroup.procs wants the global view, so write from the parent OR write "0" which means "current process", check cgroups(7)).
- syscall.Sethostname takes []byte.
- Cleanup: defer syscall.Unmount("proc", 0) will not run after exec replaces the process; the mount dies with the mount namespace. Know why (NOTES.md candidate).
- If check.sh says cgroup controllers missing: your cgroup v2 tree may need `echo +memory > /sys/fs/cgroup/cgroup.subtree_control`.
