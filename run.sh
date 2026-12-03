#!/usr/bin/env bash

setopt -eof pipefail

DAY="${1}"

./build.sh
./build/${DAY}/${DAY}
