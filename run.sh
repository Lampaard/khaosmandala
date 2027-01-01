#!/bin/bash
# Easy launcher for KhaosMandala
cd "$(dirname "$0")"
if [ ! -f build/khaosmandala ]; then
    echo "Binary not found. Building..."
    mkdir -p build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j"$(nproc)" && cd ..
fi
cd build
./khaosmandala
