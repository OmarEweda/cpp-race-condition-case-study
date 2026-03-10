#!/usr/bin/env bash

set -e

mkdir -p build
cd build

cmake ..
make -j"$(nproc)"

echo "Running deadlock test (5 second timeout)..."

timeout 5 ./deadlock || echo "Deadlock detected (program did not finish)"