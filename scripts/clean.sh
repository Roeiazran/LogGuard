#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: $0"
    echo "Delete build-debug/ and build-release/, then rebuild and test both with build.sh."
    echo
    echo "  -h, --help     show this help"
    echo
    echo "Exit codes: 0 all passed, 1 not inside the LogGuard repository, 2 invalid arguments,"
    echo "otherwise build.sh's code."
}

if (( $# > 1 )); then
    usage >&2
    exit 2
fi

case "${1:-}" in
    "")
        ;;
    -h|--help)
        usage
        exit 0
        ;;
    *)
        usage >&2
        exit 2
        ;;
esac

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$script_dir/.." && pwd)"

if [[ ! -f "$root/CMakeLists.txt" ]]; then
    echo "error: $root is not the LogGuard root" >&2
    exit 1
fi

echo "==> Removing build-debug/ and build-release/"
rm -rf -- "${root:?root is empty}/build-debug" "${root:?root is empty}/build-release"

"$script_dir/build.sh"
