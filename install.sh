#!/bin/bash

# only works on ubuntu

set -e

# preparing
echo "getting update"
sudo apt-get update

echo "installing build tools"
sudo apt-get install -y git build-essential cmake libglm-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

# getting compiler version
version=$(c++ -dumpversion | cut -d"." -f1)

if [ "$version" -lt 16 ]; then
  echo "GCC Version is NOT 16 or newer, cant compile, aborting"
  exit 1
else
  echo "GCC Version is 16 or higher, proceeding"
fi

# git
echo "getting repo"
git clone https://github.com/Dr-Prentonio/Frontlines.git
cd Frontlines

# build
mkdir -p build
cd build
cmake ..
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