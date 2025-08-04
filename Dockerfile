FROM ubuntu:18.04

RUN apt-get update
RUN apt-get install -y wget gnupg software-properties-common

RUN add-apt-repository ppa:mhier/libboost-latest
RUN add-apt-repository ppa:ubuntu-toolchain-r/test
RUN apt-get update

RUN apt-get install -y \
    build-essential \
    cmake \
    libboost1.68-dev \
    curl

RUN apt-get install -y \
    gcc-9 \
    g++-9 \
    gdb \
    clang-format

RUN apt-get install -y \
    python3 \
    python3-dev \
    python3-venv \
    python3-six \
    python3-pip

RUN pip3 install numpy \
                 ortools

# To share permissions with the host system for the files created inside docker
# https://vsupalov.com/docker-shared-permissions/
ARG USER_ID
# ARG GROUP_ID

# RUN addgroup --gid $GROUP_ID user
# RUN adduser --disabled-password --gecos '' --uid $USER_ID --gid $GROUP_ID user
RUN adduser --disabled-password --gecos '' --uid $USER_ID user
USER user
