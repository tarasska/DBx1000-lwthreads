#!/bin/bash

OUTPUT_FILE_TXT="./bench_output/rundb_output.txt"
BENCH_FILE_CSV="./bench_output/bench.csv"
BENCH_FILE_CSV_PATH=$(realpath $BENCH_FILE_CSV)

if [ $# -eq 0 ]; then
    echo "Default threads list will be used"
    numbers=(1 2 4 8 16 32 64 128 256 512 1024)
else
    numbers=("$@")
fi

> "$OUTPUT_FILE_TXT"

echo "workers,threads,txn_cnt,run_time,total_thr" > "$BENCH_FILE_CSV_PATH"

for num in "${numbers[@]}"; do
    echo ">>> Run with threads=$num"
    ./rundb "-W6" "-t$num" "-o" "$BENCH_FILE_CSV_PATH" 2>&1 | tee -a "$OUTPUT_FILE_TXT"
    echo "----------------------------------------"
done

echo "All logs saved to $OUTPUT_FILE_TXT"