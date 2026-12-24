# Quick file to make the thing work.

CXX = clang++-23
CXXFLAGS = -std=c++20 -fexceptions -frtti
LDLIBS = -lLLVM-23

SRC = main.cpp passFlagManagement.cpp irParser.cpp
OUTDIR = tmp
OUT = test

INCLUDE = -I/usr/lib/llvm-23/include -L/usr/lib/llvm-23/lib -Wl,-rpath,/usr/lib/llvm-23/lib

all: MKFLDR
	$(CXX) $(CXXFLAGS) $(SRC) $(INCLUDE) $(LDLIBS) -o $(OUTDIR)/$(OUT)

MKFLDR:
	mkdir -p $(OUTDIR)

verify:
	$(CXX) $(CXXFLAGS) verifications/verification.cpp passFlags.cpp $(INCLUDE) $(LDLIBS) -o verify