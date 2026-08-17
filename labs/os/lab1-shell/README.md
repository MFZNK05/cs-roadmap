# Lab 1: mysh, a Unix shell

## Goal

Build a working shell: fork/exec/wait, builtins, output and input redirection, N-stage pipelines, background jobs with zombie reaping, and correct signal behavior. This is the classic process-API lab (modeled on the OSTEP `wish` project, tests included here are self-contained).

Estimated time: 8 hours.

## Background reading

- OSTEP ch 5 (Process API), ch 6 (Limited Direct Execution)
- LKD3 ch 3 (what fork/clone actually do in the kernel)
- TLPI ch 24 (Process Creation), ch 25 (Process Termination), ch 26 (Monitoring Child Processes, SIGCHLD), ch 27 (Program Execution), ch 44 (Pipes)
- man pages: `man 2 fork`, `man 3 execvp`, `man 2 waitpid`, `man 2 pipe`, `man 2 dup2`, `man 2 sigaction`, `man 7 signal`

## Spec

Behavior contract (the tests depend on these exactly):

1. **Prompt**: print `mysh> ` before each line, but only when stdin is a TTY (`isatty(0)`). Reading a script or a pipe prints no prompt, so test output stays clean.
2. **Reading**: one command line per input line. EOF (ctrl-D or end of piped input) exits the shell.
3. **Builtins**:
   - `exit`: terminate the shell (already wired in the skeleton).
   - `cd <dir>`: `chdir` in the shell process itself (why can this not be an external program?). On failure print an error to stderr and continue.
4. **External commands**: everything else. `fork`, then `execvp` (it searches `$PATH` for you). If exec fails, the child prints an error to stderr and `_exit(127)`. The shell continues.
5. **Redirection**: `cmd args > file` truncates/creates `file` for stdout. `cmd args < file` reads stdin from `file`. Operators are whitespace-separated tokens (handling `echo hi>file` without spaces is a stretch goal, not required).
6. **Pipelines**: `a | b | c` with any number of stages. Redirections may appear on the first stage (`<`) and last stage (`>`).
7. **Background**: a trailing `&` runs the pipeline without waiting. Print nothing extra. The shell must not accumulate zombies: install a `SIGCHLD` handler that reaps with `waitpid(-1, NULL, WNOHANG)` in a loop.
8. **Signals**: the shell itself ignores `SIGINT` (ctrl-C must not kill your shell). Children restore default disposition before exec, so ctrl-C kills the foreground command only.
9. **Errors**: bad syntax or failed commands print to stderr; the shell keeps going. Only `exit` and EOF end it.

## Milestones

1. Run a single command with arguments (`ls -la`), foreground wait works.
2. `cd` and error handling; unknown command does not kill the shell.
3. Redirection `>` and `<` via `open` + `dup2` in the child.
4. Two-stage pipe, then generalize to N stages.
5. Background `&` + SIGCHLD reaping; signal behavior for ctrl-C.

## Done when

- `tests/run_tests.sh` passes all cases.
- `tests/test_zombies.sh` reports zero zombies after background jobs finish.
- Manual check: run `./mysh` interactively, press ctrl-C at the prompt (shell survives), run `sleep 5` and ctrl-C it (sleep dies, shell survives).

## Hints

- Parse into the provided `struct pipeline` (stages, each stage has argv + optional in/out file, plus a background flag). Parsing and executing are separate problems; do parsing first and print the parsed structure to debug it.
- Pipe wiring: for N stages you need N-1 pipes. Create them in the parent before forking. Each child dup2's its ends onto stdin/stdout and then closes ALL pipe fds (both ends, every pipe). The parent closes all pipe fds after forking everyone. Miss one close and a downstream `wc` never sees EOF: the classic hang.
- Foreground wait: `waitpid(pid, &st, 0)` per stage pid. Your SIGCHLD handler may reap a foreground child first; `waitpid` then returns -1 with `errno == ECHILD`. Treat that as "already reaped, fine". (Alternative: block SIGCHLD around the foreground wait with `sigprocmask`; cleaner, slightly more code.)
- Signal setup: `signal(SIGINT, SIG_IGN)` in the shell after startup; in each child, `signal(SIGINT, SIG_DFL)` before `execvp`. Dispositions survive exec, ignored stays ignored.
- The SIGCHLD handler must only call async-signal-safe functions: `waitpid` yes, `printf` no.
- `errno` is clobbered by handlers; save/restore it inside the handler.
