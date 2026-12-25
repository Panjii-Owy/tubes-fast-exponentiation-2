# Makefile - macOS / Linux
#   make          : build program utama  -> build/tubes
#   make run      : build lalu jalankan dengan data/ (dataset asli dari Kaggle)
#   make demo     : jalankan dengan data contoh buatan (tests/sample)
#   make test     : jalankan uji kebenaran
#   make windows  : cross-compile .exe (butuh: brew install mingw-w64)
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
SRC = src/main.cpp src/power.hpp src/growth.hpp src/dataset.hpp

all: build/tubes

build/tubes: $(SRC)
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/main.cpp -o build/tubes

build/test_power: tests/test_power.cpp src/power.hpp src/growth.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/test_power.cpp -o build/test_power

run: build/tubes
	./build/tubes --data data

demo: build/tubes
	./build/tubes --data tests/sample

test: build/test_power
	./build/test_power

windows: $(SRC)
	mkdir -p build
	x86_64-w64-mingw32-g++ -std=c++17 -O2 -static src/main.cpp -o build/tubes.exe

clean:
	rm -rf build

.PHONY: all run demo test windows clean
