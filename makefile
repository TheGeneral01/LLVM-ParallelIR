# Quick file to make the thing work.

CXX = clang++-23
CXXFLAGS = -std=c++20 -fexceptions -frtti
LDLIBS = -lLLVM-23

SRC = main.cpp passFlags.cpp readTree.cpp
OUTDIR = tmp
OUT = test

INCLUDE = -I/usr/lib/llvm-23/include -L/usr/lib/llvm-23/lib -Wl,-rpath,/usr/lib/llvm-23/lib

all: MKFLDR
	$(CXX) $(CXXFLAGS) $(SRC) $(INCLUDE) $(LDLIBS) -o $(OUTDIR)/$(OUT)

MKFLDR:
	mkdir -p $(OUTDIR)

verify:
	$(CXX) $(CXXFLAGS) verifications/verification.cpp passFlags.cpp readTree.cpp $(INCLUDE) $(LDLIBS) -o verify

build:
	cmake -S . -B build -G Ninja -DLLVM_DIR=/usr/lib/llvm-23/lib/cmake/llvm
	cmake --build build
clean:
	rm -rf build

# -S filename.cpp -emit-llvm -fno-discard-values-names yields LLVM IR from clang. Can technically drop last arg.
# opt-23 -load-pass-plugin=./build/libParallelIR.so -passes=parallel-ir basicParallelTest.ll -S -o /dev/null To run program.