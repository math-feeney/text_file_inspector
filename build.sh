#!/bin/bash
# chmod +x build.sh

# create build directory
if [ ! -d "../build" ]; then
    mkdir ../build
fi

# change directory to build dir then compile there
pushd ../build
g++ -g -DLINUX_BUILD -o test ../src/main.cpp ../src/functions.cpp ../src/linux_functions.cpp
popd 
