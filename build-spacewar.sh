#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
# Requires a kernel-capable LLVM toolchain on PATH.
set -euo pipefail

src=$(cd -- "$(dirname -- "$0")" && pwd)
out=${1:-"$src/../out-spacewar"}
mkdir -p -- "$out"
out=$(cd -- "$out" && pwd)

build=(make -C "$src" O="$out" ARCH=arm64 LLVM="${LLVM:-1}")
"${build[@]}" gki_defconfig vendor/tundra.config vendor/dubai.config vendor/spacewar.config
"${build[@]}" -j"${JOBS:-$(nproc)}" Image dtbs

dt_dir=$out/arch/arm64/boot/dts/vendor/qcom
printf '\n%s\n' "$out/arch/arm64/boot/Image" "$dt_dir/yupik.dtb" \
	"$dt_dir/yupik-qrd-overlay.dtbo" "$dt_dir/yupik-qrd-pm7250b-overlay.dtbo"
