# CSA04 Operating Systems Assignment 1 - Smart Metro Rail Network

Student: Hitesh C  
Register number: 192524005

## Assignment

This folder contains the 12-task solution for **Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network**.

## Contents

- Task01 through Task12 contain the task analyses.
- Task05, Task06, Task07, Task09, and Task10 also contain their source files and available execution/evidence notes.
- [Consolidated report (Word)](Report/CO1_Assignment_1_Report.docx)
- [Consolidated report (PDF)](Report/CO1_Assignment_1_Report.pdf)
- Assignment_Instructions.txt and References.md preserve the brief and source list.

## Build and execution

Run these on Linux with GCC:

```sh
gcc -std=c11 -Wall -Wextra -pedantic Task05/line_count.c -o line_count
gcc -std=c11 -Wall -Wextra -pedantic Task06/process_wait.c -o process_wait
gcc -std=c11 -Wall -Wextra -pedantic Task09/average_access.c -o average_access
./line_count
./process_wait
./average_access
```

Task10 measurement command: `sh Task10/run_linux_measurements.sh` (requires GCC, strace, and /usr/bin/time). Task07 collection script: `sh Task07/boot_evidence.sh`.

## Evidence status

The preparation environment is Windows and has no WSL/Linux distribution, strace, or Linux /usr/bin/time. Linux-only traces, process/zombie captures, dmesg, systemd-analyze, and Task10 Linux benchmark timings are marked as not captured. The included native Windows compatibility runs are identified as such; they are not Linux execution evidence. No Linux output screenshots or timing values have been fabricated. Run the Linux scripts and add genuine screenshots/logs before final submission.

## Repository location

The brief names a dedicated repository CSA04-192524005-Assignment1. This submission is placed under ASSIGNMENTS/ASSIGNMENT 1 in the repository selected for this work.
