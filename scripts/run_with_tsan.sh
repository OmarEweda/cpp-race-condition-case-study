#!/usr/bin/env bash

set -e

rm -rf build_tsan
mkdir build_tsan
cd build_tsan

cmake .. -DCMAKE_CXX_FLAGS="-fsanitize=thread -g -O1"
make -j"$(nproc)"

echo "Running flawed version under ThreadSanitizer..."
./flawed