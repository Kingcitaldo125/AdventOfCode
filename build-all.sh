#!/bin/bash

for dir in $(dirname `find . -name CMakeLists.txt`); do
    pushd $PWD >/dev/null
    cd $dir && cmake -S . -B build && cmake --build build/ --parallel $(nproc)
    popd >/dev/null
done
