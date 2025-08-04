# Docker
Build docker `./build_docker.sh`.
Start docker `./start_docker.sh`.

Attach to already started docker `./attach_docker.sh`.

Stop and clear docker `./kill_docker.sh`.

# Inside container
`./build_binary.sh` builds solution

Run binary `./binary data/a_example.txt`

Auto format code e.g. `clang-format src/main.cpp`

# Improvements since 2019
* Stacktrace on crash.
* You can print containers for e.g. `vector<int> a = {1, 2, 3}; cout << a << endl` due to prettyprint.
* Scores are saved in data. Leads to easier git merges.
* Code your solution in your own namespace.
* Docker
