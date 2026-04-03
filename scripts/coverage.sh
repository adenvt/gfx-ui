#!/bin/bash
set -e

echo "Running tests..."
pio test -e native

echo ""
echo "Generating coverage..."
gcovr --filter src/ --object-directory .pio/build/native --gcov-ignore-errors=no_working_dir_found
gcovr --filter src/ --object-directory .pio/build/native --gcov-ignore-errors=no_working_dir_found --html-details coverage/index.html

echo ""
echo "HTML report: coverage/index.html"
