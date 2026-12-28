# Task 10 - Measure and compare

The measurement sources are in `Source_Code/` and the Linux runner is `run_linux_measurements.sh`. It measures `read()` counts for three file sizes and buffer sizes, separately times one million `getpid()` calls and one million ordinary function calls, and separately times 1,000 sequential `fork()`/`waitpid()` pairs. `/usr/bin/time -p` captures wall, user, and system CPU time for each benchmark mode. Use the same Linux machine, compiler flags, idle/load conditions, and file-cache conditions for a fair comparison. Record the OS/kernel, CPU, compiler, and exact command with the result.

## Analytical read-count baseline

For a regular file of n bytes and read buffer b, assuming each call returns the full requested amount except the last, the program's count including EOF is `ceil(n/b) + 1`.

| File bytes | b=8 | b=64 | b=4096 |
|---:|---:|---:|---:|
| 69 | 10 | 3 | 2 |
| 4,096 | 513 | 65 | 2 |
| 1,048,576 | 131,073 | 16,385 | 257 |

These are calculated counts from the algorithm, not `strace` measurements. `strace -c` includes process startup and other calls; the program's own printed read count isolates the loop's count. The script writes the trace summaries for comparison.

## Measurement status and interpretation

No Linux distribution, `strace`, or Linux `/usr/bin/time` is installed in the available Windows environment, so real Linux timings and traces are not claimed. The required results table must be filled by running the script on Linux. Expected trend: larger buffers reduce `read()` calls; `getpid()` costs more kernel time than a normal user-space call; 1,000 process launches cost much more than one ordinary function loop because each child needs creation, scheduling, and reaping. Exact timings depend on hardware and system load and must not be guessed.

The vDSO is a kernel-provided user-space mapping used for selected calls, commonly time-related functions such as `clock_gettime()`/`gettimeofday()` when supported. It can avoid a mode switch because the information is exposed through shared memory and a normal function. `getpid()` is not generally a vDSO function; current glibc invokes the real syscall (the old PID cache was removed in glibc 2.25). Therefore the assignment's vDSO `getpid()` question is hypothetical. If it were safely answered in user space, per-call latency and kernel transitions would fall, but the PID must still be correct across process creation. Calls that change protected kernel state or perform I/O cannot generally be replaced by a simple read-only vDSO lookup.
