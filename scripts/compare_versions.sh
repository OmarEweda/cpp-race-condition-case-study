#!/usr/bin/env bash

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")"/.. && pwd)"
BUILD_DIR="$PROJECT_ROOT/build"

echo "========================================"
echo " Concurrency Case Study Runner"
echo "========================================"

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "[1/3] Configuring..."
cmake ..

echo "[2/3] Building..."
cmake --build . -- -j"$(nproc)"

echo ""
echo "========================================"
echo " Running Flawed Version (Race)"
echo "========================================"
./flawed || true

echo ""
echo "========================================"
echo " Running Atomic Fix"
echo "========================================"
./fixed

echo ""
echo "========================================"
echo " Running Mutex Fix"
echo "========================================"
./mutex

echo ""
echo "========================================"
echo " Performance Comparison"
echo "========================================"
./compare

echo ""
echo "========================================"
echo " Done"
echo "========================================"#!/usr/bin/env bash

set -e

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")"/.. && pwd)"
BUILD_DIR="$PROJECT_ROOT/build"

echo "========================================"
echo " Concurrency Case Study Runner"
echo "========================================"

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "[1/3] Configuring..."
cmake ..

echo "[2/3] Building..."
cmake --build . -- -j$(nproc)

echo ""
echo "========================================"
echo " Running Flawed Version (Race)"
echo "========================================"
./flawed || true

echo ""
echo "========================================"
echo " Running Atomic Fix"
echo "========================================"
./fixed

echo ""
echo "========================================"
echo " Running Mutex Fix"
echo "========================================"
./mutex

echo ""
echo "========================================"
echo " Performance Comparison"
echo "========================================"
./compare

echo ""
echo "========================================"
echo " Done"
echo "========================================"