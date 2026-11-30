CC = clang
CXX = clang++
CFLAGS = -Wall -Wextra -std=c99
CXXFLAGS = -Wall -Wextra -std=c++17 -lpthread

.PHONY: all clean run run-cli help

all: pubg_gui pubg_cli

# Target 1: Modern C++ GUI with HTML
pubg_gui: src/pubg_core.cpp src/pubg_server.cpp
	$(CXX) $(CXXFLAGS) src/pubg_core.cpp src/pubg_server.cpp -o pubg_gui
	@echo ">>> Kompilasi pubg_gui berhasil!"

# Target 2: Classic Modular C Console Application (BAB VI)
pubg_cli: src/classic_c/main.c src/classic_c/ground_list.c src/classic_c/weapon_mll.c src/classic_c/inventory.c src/classic_c/ui.c
	$(CC) $(CFLAGS) src/classic_c/main.c src/classic_c/ground_list.c src/classic_c/weapon_mll.c src/classic_c/inventory.c src/classic_c/ui.c -o pubg_cli
	@echo ">>> Kompilasi pubg_cli berhasil!"

run: pubg_gui
	@echo "Menjalankan PUBG GUI Web Server..."
	./pubg_gui

run-cli: pubg_cli
	@echo "Menjalankan PUBG Console CLI..."
	./pubg_cli

clean:
	rm -f pubg_gui pubg_cli *.o src/*.o src/classic_c/*.o

help:
	@echo "Pilihan target make:"
	@echo "  make         - Mengompilasi pubg_gui dan pubg_cli"
	@echo "  make run     - Menjalankan Web GUI (http://localhost:8080)"
	@echo "  make run-cli - Menjalankan antarmuka teks konsol terminal"
	@echo "  make clean   - Menghapus binary keluaran kompilasi"
