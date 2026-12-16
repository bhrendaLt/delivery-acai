.PHONY: all sem_gui roda roda_gui verifica limpa

all:
	cmake -B build -DBUILD_GUI=ON
	cmake --build build

sem_gui:
	cmake -B build-sem-gui -DBUILD_GUI=OFF
	cmake --build build-sem-gui

roda: all
	./build/delivery_app

roda_gui: all
	./build/delivery_gui

verifica: all
	./build/delivery_app | tee /dev/stderr | tail -n 1 | grep -qx "vivos=0"

limpa:
	rm -rf build build-sem-gui
