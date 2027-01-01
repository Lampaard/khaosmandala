#!/bin/bash
# Simple build helper for KhaosMandala
set -e
cd "$(dirname "$0")"
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j"$(nproc)"
echo ""
echo "Build complete."
echo "Run with: ./khaosmandala"
echo "(from the build/ directory)"
