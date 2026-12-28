#!/bin/sh
# Run this script on Linux after installing gcc, strace, and /usr/bin/time.
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
OUT="$ROOT/Task10/Evidence"
mkdir -p "$OUT"
cd "$OUT"
gcc -std=c11 -Wall -Wextra -O0 "$ROOT/Task10/Source_Code/read_count_bench.c" -o read_count_bench
gcc -std=c11 -Wall -Wextra -O0 "$ROOT/Task10/Source_Code/measurement_bench.c" -o measurement_bench
for size in 69 4096 1048576; do
  head -c "$size" /dev/zero > "input_${size}.bin"
  for buffer in 8 64 4096; do
    gcc -std=c11 -Wall -Wextra -O0 -DREAD_BUFFER_SIZE="$buffer" \
      "$ROOT/Task10/Source_Code/read_count_bench.c" -o "read_${buffer}"
    "./read_${buffer}" "input_${size}.bin" > "run_${size}_${buffer}.txt"
    strace -c -o "strace_${size}_${buffer}.txt" "./read_${buffer}" "input_${size}.bin" \
      > "strace_program_${size}_${buffer}.txt"
  done
done
for mode in getpid ordinary fork; do
  /usr/bin/time -p -o "time_${mode}.txt" ./measurement_bench "$mode" \
    > "bench_${mode}_output.txt"
done
echo "Evidence written to $OUT"
