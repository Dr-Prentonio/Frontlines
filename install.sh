#!/bin/bash

# only works on ubuntu

set -e

# preparing
echo "getting update"
sudo apt-get update

echo "installing build tools"
sudo apt-get install -y git build-essential cmake libglm-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

# installing newest compiler
sudo apt install -y software-properties-common
sudo add-apt-repository ppa:ubuntu-toolchain-r/test -y
sudo apt update
sudo apt install -y gcc-16 g++-16

# git
echo "getting repo"
git clone https://github.com/Dr-Prentonio/Frontlines.git
cd Frontlines

# build
mkdir -p build
cd build
cmake -DCMAKE_C_COMPILER=gcc-16 -DCMAKE_CXX_COMPILER=g++-16 ..
cmake --build . -j$(nproc)

# making game dir
if [ ! -f "./strategie_game" ]; then
  echo "couldnt find 'strategie_game' aborting"
  exit 1
else
  echo "starting making game directory"
fi

mkdir -p ../../Game
cd ../../Game

mkdir -p logs
cp -r ./../Frontlines/lib .
cp -r ./../Frontlines/assets .
cp -r ./../Frontlines/config .
cp ./../Frontlines/build/strategie_game .
cp ./../Frontlines/knigaCar.jpg .

echo "done"