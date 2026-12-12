#include "pubg_engine.hpp"
#include <emscripten/emscripten.h>

static std::string g_wasmStateBuffer;
static std::string g_wasmActionBuffer;

extern "C" {

EMSCRIPTEN_KEEPALIVE
void wasm_init() {
    srand(static_cast<unsigned int>(std::time(nullptr)));
    resetGameState();
}

EMSCRIPTEN_KEEPALIVE
const char* wasm_get_state() {
    g_wasmStateBuffer = getGameStateJson();
    return g_wasmStateBuffer.c_str();
}

EMSCRIPTEN_KEEPALIVE
const char* wasm_handle_action(const char* action, int idItem, int idWeapon, const char* slotType, int level) {
    std::string actStr = action ? action : "";
    std::string slotStr = slotType ? slotType : "";
    g_wasmActionBuffer = handleAction(actStr, idItem, idWeapon, slotStr, level);
    return g_wasmActionBuffer.c_str();
}

}
