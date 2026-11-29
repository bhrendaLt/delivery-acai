.PHONY: all roda verifica limpa

all:
	cmake -B build
	cmake --build build

roda: all
	./build/delivery_app

verifica: all
	./build/delivery_app | tee /dev/stderr | tail -n 1 | grep -qx "vivos=0"

limpa:
	rm -rf build