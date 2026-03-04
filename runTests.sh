#!/bin/bash
cmake -B build -DTESTS=ON
cmake --build build
cd build
ctest --output-on-failure
lcov --capture --directory . --output-file coverage.info --ignore-errors inconsistent
lcov --remove coverage.info '/usr/*' '*/gtest/*' --output-file coverage.info --ignore-errors inconsistent
genhtml coverage.info --output-directory coverage --ignore-errors inconsistent
pid=$!
wait $pid
xdg-open coverage/index.html
