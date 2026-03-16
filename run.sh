#!/bin/bash

# Terminal Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
RESET='\033[0m' # No Color

build_project() {
    echo -e "${BLUE}Rebuilding project...${RESET}"
    if [ ! -d "build" ]; then
        mkdir build
        cmake -B build -S .
    fi
    cmake --build build
    if [ $? -ne 0 ]; then
        echo -e "${RED}Build failed. Aborting...${RESET}"
        exit 1
    fi
}

case "$1" in
    "test")
        build_project
        echo -e "${GREEN}Running Google Tests...${RESET}"
        ./build/tests/compiler_tests
        ;;

    "main")
        build_project
        shift
        echo -e "${GREEN}Running Tiny Compiler...${RESET}"
        ./build/tiny_compiler "$@"
        ;;

    "valgrind")
        build_project
        if [ "$2" == "main" ]; then
            shift 2
            echo -e "${BLUE}Running Valgrind on Tiny Compiler...${RESET}"
            valgrind --leak-check=full --show-leak-kinds=all ./build/tiny_compiler "$@"
        else
            echo -e "${BLUE}Running Valgrind on Google Tests...${RESET}"
            valgrind --leak-check=full --show-leak-kinds=all ./build/tests/compiler_tests
        fi
        ;;

    "clean")
        echo -e "${RED}Cleaning build directory...${RESET}"
        rm -rf build
        echo -e "${GREEN}Cleaned successfully.${RESET}"
        ;;
    *)
        echo -e "${YELLOW}Usage:${RESET} $0 {test|main|valgrind [test|main]|clean}"
        exit 1
        ;;
esac
