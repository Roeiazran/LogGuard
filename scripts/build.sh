#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: $0 [debug|release]"
    echo "Configure, build and test LogGuard with CMake and CTest."
    echo
    echo "  (no argument)  Debug and Release, in build-debug/ and build-release/"
    echo "  debug          Debug only, in build-debug/"
    echo "  release        Release only, in build-release/"
    echo "  -h, --help     show this help"
    echo
    echo "Exit codes: 0 all passed, 2 invalid arguments, otherwise the failing command's code."
}

if (( $# > 1 )); then
    usage >&2
    exit 2
fi

case "${1:-}" in
    "")
        build_debug=true
        build_release=true
        ;;
    debug)
        build_debug=true
        build_release=false
        ;;
    release)
        build_debug=false
        build_release=true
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

build_one() {
    local cmake_type="$1"
    local build_dir="$2"

    echo "==> $cmake_type: configure"
    cmake -S "$root" -B "$build_dir" -DCMAKE_BUILD_TYPE="$cmake_type"
    echo "==> $cmake_type: build"
    cmake --build "$build_dir"
    echo "==> $cmake_type: test"
    ctest --test-dir "$build_dir" --output-on-failure
}

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$script_dir/.." && pwd)"

if [[ $build_debug == true ]]; then
    build_one Debug "$root/build-debug"
fi

if [[ $build_release == true ]]; then
    build_one Release "$root/build-release"
fi

echo "==> All builds and tests passed"
