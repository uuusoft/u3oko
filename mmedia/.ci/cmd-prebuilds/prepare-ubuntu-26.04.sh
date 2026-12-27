#!/bin/bash
# prepare-ubuntu-26.04.sh
# author      Erashov Anton erashov2026@proton.me
# date        01.12.2026
# copyright   Erashov A.I.

sudo apt update 

echo cross-compile 
sudo dpkg --add-architecture arm64

# Vulkan SDK
sudo apt update
sudo apt install -y libxcb-xinput0 libxcb-xinerama0 libxcb-cursor-dev xz-utils
sudo apt update && sudo apt install glslang-tools

# Configure APT sources to fetch arm64 packages from https://ubuntu.com (if your host is x86_64). 
# Add [arch=amd64] to your existing entries in /etc/apt/sources.list (or /etc/apt/sources.list.d/ubuntu.sources on Ubuntu 24.04+), 
# then add the ports repository for your Ubuntu release (e.g., noble or jammy):
#deb [arch=arm64] http://ports.ubuntu.com/ubuntu-ports noble main universe
#deb [arch=arm64] http://ports.ubuntu.com/ubuntu-ports noble-updates main universe
sudo apt update
sudo apt install opencl-headers ocl-icd-opencl-dev:arm64

sudo apt update
sudo apt install ocl-icd-libopencl1 ocl-icd-opencl-dev opencl-headers clinfo
sudo apt install intel-opencl-icd
#sudo apt install nvidia-driver-xxx
sudo add-apt-repository universe
sudo apt update
sudo apt install rocm-opencl-runtime
sudo usermod -aG render,video $USER
sudo apt install pocl-opencl-icd


echo "install clang 23.0"
sudo apt install build-essential
wget -qO- https://apt.llvm.org/llvm.sh | sudo bash -s -- 23
sudo update-alternatives --install /usr/bin/clang clang /usr/bin/clang-23 100 --slave /usr/bin/clang++ clang++ /usr/bin/clang++-23
sudo apt install clang-format-23
sudo ln -sf /usr/bin/clang-format-23 /usr/bin/clang-format
sudo apt install clang-tidy

echo "install direct tools"
sudo apt install autoconf automake libtool
sudo apt update && sudo apt-get install pkg-config
sudo apt install meson
sudo apt install ninja-build
sudo apt install -y nasm
sudo apt install libx11-dev
sudo apt install libdrm-dev
sudo apt install libsystemd-dev

echo "install cross-compile tools {x86->arm}"
sudo dpkg --add-architecture armhf && apt update 
sudo apt install binutils gcc-arm-linux-gnueabihf crossbuild-essential-armhf
sudo apt install -y libstdc++-10-dev:armhf 

echo "install media"
#sudo add-apt-repository ppa:pipewire-debian/pipewire-upstream
#sudo apt install pipewire-media-session-wireplumber
#sudo apt install libpipewire-0.3-{0,dev,modules}
#sudo apt install pipewire-audio-client-libraries
#sudo apt install libavutil-dev
#sudo apt install libavcodec-dev
#sudo apt install libavformat-dev
#sudo apt install libavfilter-dev

echo "install ktlint 1.8.0 {android build}"
sudo apt install default-jre -y
curl -sSLO https://github.com/ktlint/ktlint/releases/download/1.8.0/ktlint && chmod a+x ktlint && sudo mv ktlint /usr/local/bin/
