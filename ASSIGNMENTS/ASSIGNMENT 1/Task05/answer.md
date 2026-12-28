# Task 5 - Examine system calls

## Categories and `read()` path

System-call categories include process control, file management, device management, information maintenance, communication, and protection. A C program usually calls a libc wrapper. For `read(fd, buf, count)`, the wrapper arranges the system-call number and arguments according to the architecture ABI, executes a trap/syscall instruction, and the CPU enters privileged mode. The kernel validates the file descriptor and user buffer, performs the file operation, and returns a byte count or an error. The wrapper restores user mode and exposes `errno` when needed. Parameters may be passed in registers, with larger arguments or data in user-memory blocks; exact register conventions depend on the CPU ABI. The kernel must validate user pointers before accessing them.

`strace` observes a process's system-call interface and signals. For this program, `strace -e trace=read,write,openat ./line_count` displays calls and results; `strace -c ./line_count` aggregates counts and time. The program's printed `read() calls` counts only reads inside `count_file()` and includes the final EOF read. `strace -c` can also show startup/library reads, so compare the trace lines to the program's count instead of assuming every traced read belongs to the function.

## Completed code and buffer analysis

The complete source is `Source_Code/line_count.c`. It checks `read()` until zero for EOF, adds positive byte counts, counts newline bytes, and closes the descriptor. The assignment data has 69 bytes and five newline-terminated lines. On a regular file with full reads except the final partial block, the read calls including EOF are `ceil(n/b) + 1`:

| Buffer b | Data reads | EOF read | Program count |
|---:|---:|---:|---:|
| 8 bytes | 9 | 1 | 10 |
| 64 bytes | 2 | 1 | 3 |
| 4096 bytes | 1 | 1 | 2 |

These are deterministic for this small regular file under the stated read behavior. Short reads or errors can change counts for pipes and devices. The companion source uses `READ_BUFFER_SIZE` so the same implementation can be compiled with different sizes.

### Captured native compatibility run

The source was compiled and run with the available Windows-compatible C toolchain. It reported 5 lines and 69 bytes for all three builds. The observed read-call counts were 11 for buffer 8, 3 for buffer 64, and 2 for buffer 4096. The buffer-8 count differs from the full-block calculation of 10, consistent with a short read in that runtime. This is a real local program run, but it is **not** Linux evidence and does not replace the required `strace` trace.

## Alternative: `fopen()` and `fgets()`

The stdio layer manages a user-space buffer. With a buffer of B bytes, the kernel reads are roughly `ceil(n/B)` plus any final refill, while `fgets()` may return lines from that buffer without a system call each time. It adds approximately B bytes per stream plus `FILE` metadata. The overall byte-processing work remains O(n); buffering reduces system-call transitions from O(n) or O(n/b) to approximately O(n/B). The prompt's 4096-byte example is an estimate, not a guarantee about every libc or file type.
