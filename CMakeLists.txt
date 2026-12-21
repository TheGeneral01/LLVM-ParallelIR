cmake_minimum_required(VERSION 3.20)
project(LLVM-ParallelIR LANGUAGES CXX)

# Find the installed LLVM 18. On Ubuntu this comes from the llvm-18-dev package.
# LLVM_DIR can be passed to point at another install:
#   cmake -S . -B build -G Ninja -DLLVM_DIR=/usr/lib/llvm-18/lib/cmake/llvm
# LLVM's CMake package does not declare a compatible version, so check it by hand.
find_package(LLVM REQUIRED CONFIG)
message(STATUS "Using LLVM ${LLVM_PACKAGE_VERSION} from ${LLVM_DIR}")
if(NOT LLVM_VERSION_MAJOR EQUAL 18)
    message(FATAL_ERROR "LLVM-ParallelIR targets LLVM 18, but found LLVM ${LLVM_VERSION_MAJOR}")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write compile_commands.json for editors and clangd.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# Pass plugin: libParallelIR.so
#
# This is a MODULE library, not a normal shared library. clang and opt load it
# at runtime with:
#   clang++ -O2 -fpass-plugin=./build/libParallelIR.so foo.cpp -o foo
#   opt -load-pass-plugin=./build/libParallelIR.so -passes=pir foo.ll -S
#
# Add your .cpp files to this target. Do not add main() here.
# ---------------------------------------------------------------------------
add_library(ParallelIR MODULE
    readTree.cpp
)

target_include_directories(ParallelIR PRIVATE ${LLVM_INCLUDE_DIRS})

# LLVM_DEFINITIONS is a space-separated string; turn it into a list.
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND "${LLVM_DEFINITIONS}")
target_compile_definitions(ParallelIR PRIVATE ${LLVM_DEFINITIONS_LIST})

# LLVM is built without RTTI and exceptions. Match that, or llvm::isa and
# llvm::dyn_cast will not behave correctly.
target_compile_options(ParallelIR PRIVATE
    -fno-rtti
    -fno-exceptions
    -Wall
    -Wextra
)

# Ubuntu's clang and opt both use the shared libLLVM-18.so, so the plugin links
# against the same library. Code and type info are shared, not duplicated.
target_link_libraries(ParallelIR PRIVATE LLVM)

# ---------------------------------------------------------------------------
# Standalone tools (optional)
#
# main.cpp is the start of a test driver. It is not built yet because it has no
# main() function. When it does, uncomment this block:
# ---------------------------------------------------------------------------
# add_executable(pir-driver main.cpp)
# target_link_libraries(pir-driver PRIVATE LLVM)
