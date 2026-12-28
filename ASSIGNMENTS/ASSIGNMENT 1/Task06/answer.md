# Task 6 - Evaluate process control system calls

`fork()` creates a child process, usually with copy-on-write memory mappings. `exec()` replaces the calling process image with a new program while retaining the PID. `wait()`/`waitpid()` lets a parent collect a child termination status. `exit()` performs normal user-space cleanup; `_exit()` terminates without flushing copied stdio buffers. A shell typically forks, the child execs the requested command, and the parent waits and reports the child's exit status. `fork()` plus `exec()` separates process creation from program selection and supports redirection, pipelines, and shell setup before `exec()`.

### Job process diagram

```text
Parent shell         Child after fork          New program
     | fork() ------------>|                         |
     |                     | exec(true/sh) --------->|
     | waitpid(pid) <-------| exits or signal         |
     | inspect status       |                         |
```

`process_wait.c` implements the requested status decoding: `WIFEXITED` gates `WEXITSTATUS`, and `WIFSIGNALED` gates `WTERMSIG`. `fflush(stdout)` before `fork()` prevents buffered parent output from being duplicated and flushed by both processes. A terminated child not yet waited for is a zombie: it retains a PID and termination status so the parent can collect them, while most execution resources are freed. `waitpid()` reaps it. If the parent exits, the child is reparented and eventually collected by the system's subreaper/init.

`zombie_demo.c` deliberately pauses the parent for 30 seconds. In a Linux terminal run `./zombie_demo`; in a second terminal use `ps -o pid,ppid,stat,cmd -p <parent>,<child>` and look for `Z` for the child, then let the parent exit. This demonstration was not run here because this environment has no Linux distribution.

## Alternative: `posix_spawn()` or threads

`posix_spawn()` can combine process creation and program setup with less exposed fork work, especially on constrained systems. Threads share an address space and can be cheaper to start, but they do not provide the same memory and crash isolation as separate processes. For 1,000 launches, process start cost is O(1000) and throughput is limited by process creation, loader work, and scheduling; copy-on-write avoids eagerly copying all pages, though page tables and child metadata still cost memory. There is no universal numeric time without measurement on a specified Linux host.
