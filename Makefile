#
# magic_cube2x2/Makefile
#

all: binaries scripts

.PHONY: clean
clean: ## remove build artifacts
	rm -rf ./build/ ./target/ *.pyc __pycache__/

.PHONY: scripts
scripts: ./target/python/magic_cube2x2.py ./target/python/permutations2x2

./target/python/magic_cube2x2.py: ./magic_cube2x2.py
	mkdir -p ./target/python/
	cp ./magic_cube2x2.py ./target/python/magic_cube2x2.py

./target/python/permutations2x2: ./permutations2x2
	mkdir -p ./target/python/
	cp ./permutations2x2 ./target/python/permutations2x2

.PHONY: binaries
binaries: ./target/permutations2x2

./target/permutations2x2: ./permutations2x2.cxx ./build/magic_cube2x2.a
	mkdir -p ./target/
	g++ -std=c++11 -O3 -o ./target/permutations2x2 permutations2x2.cxx ./build/magic_cube2x2.a

./build/magic_cube2x2.o: ./magic_cube2x2.cxx ./magic_cube2x2.h
	mkdir -p ./build/
	g++ -std=c++11 -O3 -c -o ./build/magic_cube2x2.o ./magic_cube2x2.cxx

./build/magic_cube2x2.a: ./build/magic_cube2x2.o
	ar rc ./build/magic_cube2x2.a ./build/magic_cube2x2.o
