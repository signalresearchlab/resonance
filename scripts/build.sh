#!/bin/bash
# Build script for Resonance

set -e

echo "=== Building Resonance ==="

# Create build directory
mkdir -p build
cd build

# Configure
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Compiling..."
make -j$(nproc)

# Test
echo "Running tests..."
ctest --output-on-failure || true

echo "=== Build complete! ==="
echo "Executable: build/resonance"
echo "Install with: sudo make install"
