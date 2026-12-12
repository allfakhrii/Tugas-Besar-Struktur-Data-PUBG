#ifndef PUBG_ENGINE_HPP
#define PUBG_ENGINE_HPP

#include "pubg_core.h"
#include <string>
#include <sstream>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cstdint>

#ifndef __EMSCRIPTEN__
#include <mutex>
#endif

// Global State
static Player g_player;
static ListGround g_ground;
#ifndef __EMSCRIPTEN__
static std::mutex g_stateMutex;
#endif
static std::vector<std::string> g_logs;

static void addLog(const std::string& type, const std::string& msg) {
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm* tmPtr = std::localtime(&tt);

    std::ostringstream ss;
    if (tmPtr != NULL) {
        ss << std::put_time(tmPtr, "%H:%M:%S");
    } else {
        ss << "00:00:00";
    }
    ss << " [" << type << "] " << msg;
    g_logs.push_back(ss.str());
    if (g_logs.size() > 50) {
        g_logs.erase(g_logs.begin());
    }
}

// Bebaskan memori heap sebelum reset agar tidak terjadi memory leak
static void cleanupStateMemory() {
    addressGround gCurr = g_ground.first;
    while (gCurr != NULL) {
        addressGround next = gCurr->next;
        deallocateGroundNode(gCurr);
        gCurr = next;
    }
    createListGround(&g_ground);

    addressGround bCurr = g_player.bagItems.first;
    while (bCurr != NULL) {
        addressGround next = bCurr->next;
        deallocateGroundNode(bCurr);
        bCurr = next;
    }
    createListGround(&(g_player.bagItems));

    addressWeapon wCurr = g_player.equippedWeapons.first;
    while (wCurr != NULL) {
        addressWeapon next = wCurr->next;
        deallocateWeaponNode(wCurr);
        wCurr = next;
    }
    createListWeapon(&(g_player.equippedWeapons));
}

// Inisialisasi state awal fokus pada Looting & Inventory Management
static void resetGameState() {
    cleanupStateMemory();

    initPlayer(&g_player, "Survivor_01");
    setBackpackLevel(&g_player, 2); // Max WT: 200

    createListGround(&g_ground);
    populateDefaultGroundLoot(&g_ground);

    // Ambil M416 langsung ke slot 1
    char buf[256];
    EquipWeaponDirect(&g_player, &g_ground, 101, buf, sizeof(buf)); // M416

    // Ambil Kar98k ke slot 2
    EquipWeaponDirect(&g_player, &g_ground, 102, buf, sizeof(buf)); // Kar98k

    // Ambil beberapa attachment ke tas lalu pasang ke M416
    LootItem(&g_player, &g_ground, 201, buf, sizeof(buf)); // Compensator
    LootItem(&g_player, &g_ground, 202, buf, sizeof(buf)); // 4x Scope
    LootItem(&g_player, &g_ground, 203, buf, sizeof(buf)); // Ext Quickdraw

    EquipAttachment(&g_player, 101, 201, buf, sizeof(buf)); // Pasang Compensator ke M416
    EquipAttachment(&g_player, 101, 202, buf, sizeof(buf)); // Pasang 4x Scope ke M416
    EquipAttachment(&g_player, 101, 203, buf, sizeof(buf)); // Pasang Ext Mag ke M416

    // Ambil sisa perbekalan ke dalam tas untuk simulasi beban (135 WT)
    LootItem(&g_player, &g_ground, 401, buf, sizeof(buf)); // 5.56mm Ammo (20 WT)
    LootItem(&g_player, &g_ground, 402, buf, sizeof(buf)); // 7.62mm Ammo (20 WT)
    LootItem(&g_player, &g_ground, 301, buf, sizeof(buf)); // First Aid Kit (10 WT)
    LootItem(&g_player, &g_ground, 204, buf, sizeof(buf)); // Vertical Foregrip (10 WT)
    LootItem(&g_player, &g_ground, 304, buf, sizeof(buf)); // Bandage (2 WT)

    g_logs.clear();
    addLog("INIT", "Sistem PUBG Inventory Manager dimulai.");
    addLog("STATE", "Survivor_01 dimuat: M416 (3 Mods terpasang) & Kar98k.");
    addLog("MEMORY", "Struktur Data Doubly Linked List & Multi Linked List aktif di heap memori.");
}

static std::string ptrToHex(const void* ptr) {
    if (!ptr) return "NULL";
    char b[32];
    snprintf(b, sizeof(b), "0x%lx", (unsigned long)(uintptr_t)ptr);
    return std::string(b);
}

static std::string escapeJson(const std::string& s) {
    std::ostringstream o;
    for (char c : s) {
        if (c == '"') o << "\\\"";
        else if (c == '\\') o << "\\\\";
        else if (c == '\b') o << "\\b";
        else if (c == '\f') o << "\\f";
        else if (c == '\n') o << "\\n";
        else if (c == '\r') o << "\\r";
        else if (c == '\t') o << "\\t";
        else o << c;
    }
    return o.str();
}

static std::string getGameStateJson() {
#ifndef __EMSCRIPTEN__
    std::lock_guard<std::mutex> lock(g_stateMutex);
#endif
    std::ostringstream json;

    json << "{\n";

    // Player Data
    json << "  \"player\": {\n";
    json << "    \"name\": \"" << escapeJson(g_player.playerName) << "\",\n";
    json << "    \"backpackLevel\": " << g_player.backpackLevel << ",\n";
    json << "    \"currentWeight\": " << g_player.currentWeight << ",\n";
    json << "    \"maxWeight\": " << g_player.maxWeight << ",\n";
    json << "    \"bagCount\": " << g_player.bagItems.totalCount << ",\n";
    json << "    \"groundCount\": " << g_ground.totalCount << ",\n";
    json << "    \"weaponCount\": " << g_player.equippedWeapons.weaponCount << "\n";
    json << "  },\n";

    // Equipped Weapons (Multi Linked List: Parent -> Children)
    json << "  \"equippedWeapons\": [\n";
    addressWeapon w = g_player.equippedWeapons.first;
    bool firstW = true;
    while (w != NULL) {
        if (!firstW) json << ",\n";
        firstW = false;

        json << "    {\n";
        json << "      \"idItem\": " << w->info.idItem << ",\n";
        json << "      \"namaItem\": \"" << escapeJson(w->info.namaItem) << "\",\n";
        json << "      \"subType\": \"" << escapeJson(w->info.subType) << "\",\n";
        json << "      \"weight\": " << w->info.weight << ",\n";
        json << "      \"nodeAddress\": \"" << ptrToHex(w) << "\",\n";
        json << "      \"nextAddress\": \"" << ptrToHex(w->next) << "\",\n";
        json << "      \"childMods\": [\n";

        addressAttachment a = w->childMods;
        bool firstA = true;
        while (a != NULL) {
            if (!firstA) json << ",\n";
            firstA = false;
            json << "        {\n";
            json << "          \"idItem\": " << a->info.idItem << ",\n";
            json << "          \"namaItem\": \"" << escapeJson(a->info.namaItem) << "\",\n";
            json << "          \"slotType\": \"" << escapeJson(a->slotType) << "\",\n";
            json << "          \"weight\": " << a->info.weight << ",\n";
            json << "          \"nodeAddress\": \"" << ptrToHex(a) << "\",\n";
            json << "          \"nextAddress\": \"" << ptrToHex(a->next) << "\"\n";
            json << "        }";
            a = a->next;
        }
        json << "\n      ]\n";
        json << "    }";
        w = w->next;
    }
    json << "\n  ],\n";

    // Bag Items (Doubly Linked List)
    json << "  \"bagItems\": [\n";
    addressGround b = g_player.bagItems.first;
    bool firstB = true;
    while (b != NULL) {
        if (!firstB) json << ",\n";
        firstB = false;
        json << "    {\n";
        json << "      \"idItem\": " << b->info.idItem << ",\n";
        json << "      \"namaItem\": \"" << escapeJson(b->info.namaItem) << "\",\n";
        json << "      \"kategori\": \"" << escapeJson(b->info.kategori) << "\",\n";
        json << "      \"subType\": \"" << escapeJson(b->info.subType) << "\",\n";
        json << "      \"weight\": " << b->info.weight << ",\n";
        json << "      \"nodeAddress\": \"" << ptrToHex(b) << "\",\n";
        json << "      \"prevAddress\": \"" << ptrToHex(b->prev) << "\",\n";
        json << "      \"nextAddress\": \"" << ptrToHex(b->next) << "\"\n";
        json << "    }";
        b = b->next;
    }
    json << "\n  ],\n";

    // Ground Items (Doubly Linked List)
    json << "  \"groundItems\": [\n";
    addressGround g = g_ground.first;
    bool firstG = true;
    while (g != NULL) {
        if (!firstG) json << ",\n";
        firstG = false;
        json << "    {\n";
        json << "      \"idItem\": " << g->info.idItem << ",\n";
        json << "      \"namaItem\": \"" << escapeJson(g->info.namaItem) << "\",\n";
        json << "      \"kategori\": \"" << escapeJson(g->info.kategori) << "\",\n";
        json << "      \"subType\": \"" << escapeJson(g->info.subType) << "\",\n";
        json << "      \"weight\": " << g->info.weight << ",\n";
        json << "      \"nodeAddress\": \"" << ptrToHex(g) << "\",\n";
        json << "      \"prevAddress\": \"" << ptrToHex(g->prev) << "\",\n";
        json << "      \"nextAddress\": \"" << ptrToHex(g->next) << "\"\n";
        json << "    }";
        g = g->next;
    }
    json << "\n  ],\n";

    // Activity Logs
    json << "  \"logs\": [\n";
    for (size_t i = 0; i < g_logs.size(); i++) {
        json << "    \"" << escapeJson(g_logs[i]) << "\"" << (i + 1 < g_logs.size() ? "," : "") << "\n";
    }
    json << "  ]\n";

    json << "}\n";
    return json.str();
}

static std::string handleAction(const std::string& action, int idItem, int idWeapon, const std::string& slotType, int level) {
#ifndef __EMSCRIPTEN__
    std::lock_guard<std::mutex> lock(g_stateMutex);
#endif
    char buf[256];
    bool ok = false;

    if (action == "loot") {
        ok = LootItem(&g_player, &g_ground, idItem, buf, sizeof(buf));
        addLog(ok ? "LOOT_OK" : "LOOT_FAIL", buf);
    } else if (action == "drop") {
        ok = DropItemToGround(&g_player, &g_ground, idItem, buf, sizeof(buf));
        addLog(ok ? "DROP_OK" : "DROP_FAIL", buf);
    } else if (action == "equip_weapon") {
        ok = EquipWeaponDirect(&g_player, &g_ground, idWeapon, buf, sizeof(buf));
        addLog(ok ? "WEAPON_OK" : "WEAPON_FAIL", buf);
    } else if (action == "equip_mod") {
        ok = EquipAttachment(&g_player, idWeapon, idItem, buf, sizeof(buf));
        addLog(ok ? "ATTACH_OK" : "ATTACH_FAIL", buf);
    } else if (action == "unequip_mod") {
        ok = UnequipAttachment(&g_player, &g_ground, idWeapon, slotType.c_str(), buf, sizeof(buf));
        addLog(ok ? "DETACH_OK" : "DETACH_FAIL", buf);
    } else if (action == "unequip_weapon") {
        UnequipWeaponCascade(&g_player, &g_ground, idWeapon, buf, sizeof(buf));
        addLog("CASCADE", buf);
        ok = true;
    } else if (action == "set_backpack") {
        setBackpackLevel(&g_player, level);
        snprintf(buf, sizeof(buf), "Ransel diubah ke Level %d. Kapasitas: %d WT.", level, g_player.maxWeight);
        addLog("BACKPACK", buf);
        ok = true;
    } else if (action == "spawn_loot") {
        static int spawnId = 500;
        Item extraItems[] = {
            {spawnId++, "Groza", "Weapon", 43, "AR"},
            {spawnId++, "AWM", "Weapon", 50, "SR"},
            {spawnId++, "Extended Mag AR", "Attachment", 15, "Magazine"},
            {spawnId++, "Suppressor Sniper", "Attachment", 14, "Muzzle"},
            {spawnId++, "Medkit Care Package", "Medical", 20, "Medical"},
            {spawnId++, "Adrenaline Syringe", "Medical", 20, "Medical"},
            {spawnId++, "Ammo .300 Magnum (10x)", "Ammo", 10, "Ammo"}
        };
        int pick = rand() % 7;
        addressGround newNode = allocateGroundNode(extraItems[pick]);
        insertGroundLast(&g_ground, newNode);
        snprintf(buf, sizeof(buf), "[CARE PACKAGE] Air Drop mendarat! %s muncul di area ground loot (Heap Node: %s).",
                 extraItems[pick].namaItem, ptrToHex(newNode).c_str());
        addLog("SPAWN", buf);
        ok = true;
    } else if (action == "reset") {
        resetGameState();
        ok = true;
        snprintf(buf, sizeof(buf), "State simulasi berhasil di-reset ke kondisi awal.");
        addLog("RESET", buf);
    } else {
        snprintf(buf, sizeof(buf), "Aksi tidak dikenali: %s", action.c_str());
        addLog("ERROR", buf);
    }

    std::ostringstream resp;
    resp << "{\"success\": " << (ok ? "true" : "false") << ", \"message\": \"" << escapeJson(buf) << "\"}";
    return resp.str();
}

#endif // PUBG_ENGINE_HPP
