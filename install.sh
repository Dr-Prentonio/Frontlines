#!/bin/bash

# only works on ubuntu

set -e

# preparing
echo "getting update"
sudo apt-get update

echo "installing build tools"
sudo apt-get install -y git build-essential cmake libglm-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

echo "getting repo"
git clone https://github.com/Dr-Prentonio/Frontlines.git
cd Frontlines

# build
mkdir -p build
cd build
cmake ..
cmake --build . -j$(nproc)

echo "done"
