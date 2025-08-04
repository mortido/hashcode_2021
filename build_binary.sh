#!/usr/bin/env bash
if [ ! -d "build" ]; then
  mkdir build
fi
rm -rf build/*
(cd build && cmake .. && make)
if [ ! -f "compile_commands.json" ]; then
  ln -s build/compile_commands.json compile_commands.json 
fi
if [ ! -f "binary" ]; then
  ln -s build/binary binary
fi
