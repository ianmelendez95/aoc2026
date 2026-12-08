#!/usr/bin/env bash

set -eof pipefail

DAY="$1"

echo "Building day: ${DAY}"

BUILD_TOOL="Ninja"
BUILD_DIR="build"

cmake -DCMAKE_BUILD_TYPE=Debug -G "${BUILD_TOOL}" -B "${BUILD_DIR}"
cmake --build "${BUILD_DIR}" --target "${DAY}"
