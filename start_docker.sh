#!/usr/bin/env bash
# options for gdb
# https://github.com/leimao/CPP-Debug-Docker
docker run \
  --name hashcode-ya \
  -it -d \
  --cap-add=SYS_PTRACE --security-opt seccomp=unconfined \
  -v $(pwd):/hashcode-ya  \
  hashcode-ya:latest

# Attach but you can exit using `exit` and ctrl+c
docker exec -w /hashcode-ya -ti hashcode-ya bash
