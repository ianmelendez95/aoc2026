#!/usr/bin/env bash

set -eof pipefail

DEBUG=0
POSITIONAL=()

for arg in "$@"; do
  case "${arg}" in
    --debug) DEBUG=1 ;;
    *) POSITIONAL+=("${arg}") ;;
  esac
done

DAY="${POSITIONAL[0]:-}"
INPUT="${POSITIONAL[1]:-}"

if [[ -z "${DAY}" ]]; then
  echo "usage: $0 [--debug] <day> [input]" >&2
  exit 1
fi

./build.sh "${DAY}"

EXE="./build/${DAY}/${DAY}"

if [[ "${DEBUG}" -eq 1 ]]; then
  lldb -- "${EXE}" ${INPUT:+"${INPUT}"}
else
  "${EXE}" ${INPUT:+"${INPUT}"}
fi
