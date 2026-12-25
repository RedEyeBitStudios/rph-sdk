#!/usr/bin/env bash
BUILD_DIR="/tmp/rph_sdk-build"

git fetch && git pull

mkdir ${BUILD_DIR}
cmake -S . -B ${BUILD_DIR} -G "Ninja Multi-Config" -DCMAKE_TOOLCHAIN_FILE="$(realpath .)/root/cmake/toolchains/x86_64-gnulinux.cmake"
ninja -C ${BUILD_DIR} -f build-Debug.ninja
ninja -C ${BUILD_DIR} -f build-Release.ninja

mkdir ${BUILD_DIR}/package
cp -R ./root/cmake ${BUILD_DIR}/package
cp -R ./root/include ${BUILD_DIR}/package
mkdir ${BUILD_DIR}/package/bin-x86_64
mkdir ${BUILD_DIR}/package/lib-x86_64

mv ${BUILD_DIR}/Debug/*.a ${BUILD_DIR}/package/lib-x86_64
cd ${BUILD_DIR}/package || exit
tar -cvf $HOME/rph_sdk-package.tar.xz * -J

rm -rf ${BUILD_DIR}