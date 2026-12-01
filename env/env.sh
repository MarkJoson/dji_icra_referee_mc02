# MC02 layered environment.  Source this file; it only exports variables.
#
#   . /path/to/rebuild_mc02/env/env.sh
#
# MC02_ROOT is derived from this file's own location, so sourcing it from any
# working directory yields the same tree.  Bash is required (BASH_SOURCE).
#
# Layer boundaries (see docs/LAYERING.md):
#   env/   reproduces the device: firmware, rootfs, kernel/U-Boot material,
#          and both QEMU models.
#   app/   wifiapp / rm_deamon sources, ABI references, build and analysis.
#   tools/ third-party host and cross tools (OpenWrt SDK, qemu-host, Ghidra).
# Cross-layer paths go through these variables; do not guess with dirname $0/.. .
# No absolute host paths are exported.

MC02_ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)
export MC02_ROOT

export MC02_ENV="$MC02_ROOT/env"
export MC02_APP="$MC02_ROOT/app"
export MC02_TOOLS="$MC02_ROOT/tools"
export MC02_FIRMWARE="$MC02_ENV/firmware"
export MC02_SDK="$MC02_TOOLS/toolchain/sdk"
export MC02_BUILD="$MC02_ROOT/build"
export MC02_BUILD_APP="$MC02_BUILD/app"
export MC02_BUILD_QEMU_USER="$MC02_BUILD/env/qemu-user"
export MC02_LOGS="$MC02_ROOT/logs"
export MC02_MANIFESTS="$MC02_ROOT/manifests"
export MC02_ATTIC="$MC02_ROOT/attic/2026-12-01"
