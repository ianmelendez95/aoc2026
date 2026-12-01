#!/usr/bin/env bash

BUILD_TOOL="Ninja"
BUILD_DIR=".build"

cmake -G "${BUILD_TOOL}" -B "${BUILD_DIR}"
cmake --build "${BUILD_DIR}" --clean-first
