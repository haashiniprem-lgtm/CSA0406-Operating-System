# CSA04 Operating Systems Assignment 1 - Smart Metro Rail Network

Student: Haashini P  
Register number: 192524047

## Assignment

This folder contains the 12-task solution for **Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network**.

## Task reports

Each task folder contains its answer, a task-specific PDF report, and an evidence-status note. Tasks 5, 6, 7, 9, and 10 also include source files and available execution records.

| Task | Report |
| --- | --- |
| 01 | [Task 01 PDF](Task01/Report/Task01_Report.pdf) |
| 02 | [Task 02 PDF](Task02/Report/Task02_Report.pdf) |
| 03 | [Task 03 PDF](Task03/Report/Task03_Report.pdf) |
| 04 | [Task 04 PDF](Task04/Report/Task04_Report.pdf) |
| 05 | [Task 05 PDF](Task05/Report/Task05_Report.pdf) |
| 06 | [Task 06 PDF](Task06/Report/Task06_Report.pdf) |
| 07 | [Task 07 PDF](Task07/Report/Task07_Report.pdf) |
| 08 | [Task 08 PDF](Task08/Report/Task08_Report.pdf) |
| 09 | [Task 09 PDF](Task09/Report/Task09_Report.pdf) |
| 10 | [Task 10 PDF](Task10/Report/Task10_Report.pdf) |
| 11 | [Task 11 PDF](Task11/Report/Task11_Report.pdf) |
| 12 | [Task 12 PDF](Task12/Report/Task12_Report.pdf) |

The [consolidated report (Word)](Report/CO1_Assignment_1_Report.docx) and [consolidated report (PDF)](Report/CO1_Assignment_1_Report.pdf) contain all task material together. Assignment_Instructions.txt and References.md preserve the brief and sources.

## Build and execution

Run these commands on Linux with GCC:

~~~sh
gcc -std=c11 -Wall -Wextra -pedantic Task05/Source_Code/line_count.c -o line_count
gcc -std=c11 -Wall -Wextra -pedantic Task06/Source_Code/process_wait.c -o process_wait
gcc -std=c11 -Wall -Wextra -pedantic Task09/Source_Code/average_access.c -o average_access
./line_count
./process_wait
./average_access
~~~

For Task 10, run sh Task10/Source_Code/run_linux_measurements.sh on Linux with GCC, strace, and /usr/bin/time. Task 7 evidence can be collected with sh Task07/Source_Code/boot_evidence.sh.

## Evidence status

The preparation environment is Windows and has no WSL/Linux distribution, strace, or Linux /usr/bin/time. Linux-only traces, process/zombie captures, boot evidence, and Task 10 benchmark timings are marked as not captured in each task's Supporting_Files/Evidence_Status.md. Task 5 and Task 9 contain genuine Windows-compatible program runs, identified as such. No Linux screenshots or timings have been fabricated.

## Repository location

The brief requests an individual repository named CSA04-192524047-Assignment1. This submission is organized under ASSIGNMENTS/ASSIGNMENT 1 in this repository.
