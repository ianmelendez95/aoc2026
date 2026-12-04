#!/usr/bin/env bash

set -eof pipefail

DEBUG=0
DAY=""

for arg in "$@"; do
  case "${arg}" in
    --debug) DEBUG=1 ;;
    *) DAY="${arg}" ;;
  esac
done

if [[ -z "${DAY}" ]]; then
  echo "usage: $0 [--debug] <day>" >&2
  exit 1
fi

./build.sh "${DAY}"

EXE="./build/${DAY}/${DAY}"

if [[ "${DEBUG}" -eq 1 ]]; then
  lldb -- "${EXE}"
else
  "${EXE}"
fi
