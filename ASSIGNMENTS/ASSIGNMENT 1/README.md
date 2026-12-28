# CSA04 Operating Systems Assignment 1 - Smart Metro Rail Network

Student: Hitesh C  
Register number: 192524005

## Assignment and interpretation

This package addresses the complete 12-task, 50-mark brief **“Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network.”**

## Build and execution

Portable C examples can be compiled with GCC using:

```sh
gcc -std=c11 -Wall -Wextra -pedantic Task05/Source_Code/line_count.c -o line_count
gcc -std=c11 -Wall -Wextra -pedantic Task06/Source_Code/process_wait.c -o process_wait
gcc -std=c11 -Wall -Wextra -pedantic Task09/Source_Code/average_access.c -o average_access
```

Run `./line_count`, `./process_wait`, and `./average_access` on Linux. For Task 10, use `sh Task10/Source_Code/run_linux_measurements.sh` on Linux with GCC, strace, and `/usr/bin/time` installed. Task 7 evidence can be collected with `sh Task07/Source_Code/boot_evidence.sh`.

## Linux evidence status

This preparation environment is Windows and has no WSL distribution, `strace`, or Linux `/usr/bin/time`. Linux-only traces, `ps` zombie evidence, `dmesg`, `systemd-analyze`, and Task 10 benchmark timings are therefore marked **not captured**. Calculated read-call counts and the Task 9 formula output are distinguished from Linux measurements. No Linux screenshots or timings have been invented. Run the commands on a Linux machine and add genuine captures before final submission.

## Repository requirement

The assignment brief requests an individual repository named `CSA04-192524005-Assignment1`. This package is being organized under `ASSIGNMENTS/ASSIGNMENT 1` in the repository selected for this submission.

## Task folders

`Task01` through `Task12` each contain an answer. Tasks 5, 6, 7, 9, and 10 include executable source or a Linux evidence script. `Report/` contains the consolidated report in Word and PDF. `References.md` lists the operating-system documentation used.
