CC = clang
CXX = clang++
EMXX ?= em++
CFLAGS = -Wall -Wextra -std=c99
CXXFLAGS = -Wall -Wextra -std=c++17 -lpthread

.PHONY: all clean run run-cli wasm help

all: pubg_gui pubg_cli

# Target 1: Modern C++ GUI with HTML
pubg_gui: src/pubg_core.cpp src/pubg_server.cpp src/pubg_engine.hpp
	$(CXX) $(CXXFLAGS) src/pubg_core.cpp src/pubg_server.cpp -o pubg_gui
	@echo ">>> Kompilasi pubg_gui berhasil!"

# Target 3: WebAssembly build untuk deploy static (Vercel)
wasm: src/pubg_core.cpp src/pubg_wasm.cpp src/pubg_engine.hpp
	$(EMXX) -O2 -std=c++17 src/pubg_core.cpp src/pubg_wasm.cpp \
		-s MODULARIZE=1 \
		-s EXPORT_NAME="createPubgWasm" \
		-s EXPORTED_FUNCTIONS='["_wasm_init","_wasm_get_state","_wasm_handle_action"]' \
		-s EXPORTED_RUNTIME_METHODS='["ccall","UTF8ToString"]' \
		-s ALLOW_MEMORY_GROWTH=1 \
		-s FILESYSTEM=0 \
		-s ENVIRONMENT='web' \
		-o web/pubg_wasm.js
	@echo ">>> Kompilasi WebAssembly (web/pubg_wasm.js + web/pubg_wasm.wasm) berhasil!"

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
	@echo "  make wasm    - Mengompilasi core C++ ke WebAssembly (web/pubg_wasm.wasm)"
	@echo "  make clean   - Menghapus binary keluaran kompilasi"
