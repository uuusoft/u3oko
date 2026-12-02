#!/bin/bash
# prepare-ubuntu-26.04.sh
# author      Erashov Anton erashov2026@proton.me
# date        01.12.2026
# copyright   Erashov A.I.

sudo apt update 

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
