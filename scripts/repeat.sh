#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: scripts/repeat.sh N command [args...]
  N: number of runs, 1-999999" >&2
}

repeat_command() {

    if (( $# < 2 )); then
        usage
        return 2
    fi

    local count="$1"

    if [[ ! $count =~ ^[1-9][0-9]{0,5}$ ]]; then
        usage
        return 2
    fi

    shift

    local i
    for (( i = 1; i <= count; i++ )); do
        "$@" || {
            local status="$?"

            echo "Command failed on iteration $i with exit code $status" >&2
            return "$status"
        }
    done

    return 0
}

repeat_command "$@"
