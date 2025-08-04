#!/usr/bin/env bash
docker build -f Dockerfile -t hashcode-ya \
  --build-arg USER_ID=$(id -u) .
# --build-arg GROUP_ID=$(id -g) .
