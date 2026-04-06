# Default recipe
default: build run

build:
    mkdir -p bin
    clang++ -std=c++17 \
        -I./lib \
        main.cpp \
        $(find ./lib -name "*.cpp") \
        $(pkg-config --cflags --libs ntl) \
        -o ./bin/main

run: build
    ./bin/main

build-test:
    mkdir -p bin
    clang++ -std=c++17 \
        -I./lib \
        test.cpp \
        $(find ./lib -name "*.cpp") \
        $(pkg-config --cflags --libs ntl) \
        -o ./bin/test

test: build-test
    ./bin/test

clean:
    rm -rf ./bin/*

ingest:
    gitingest -e digest.txt -e .direnv -e flake.lock -e .clangd -e bin -e test.cpp
    pbcopy < digest.txt
