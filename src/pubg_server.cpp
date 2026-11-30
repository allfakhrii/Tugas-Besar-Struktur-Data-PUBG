#include "pubg_core.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <fstream>
#include <thread>
#include <mutex>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cstring>
#include <cstdlib>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

// Global State
static Player g_player;
static ListGround g_ground;
static std::mutex g_stateMutex;
static std::vector<std::string> g_logs;

static void addLog(const std::string& type, const std::string& msg) {
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&tt);

    std::ostringstream ss;
    ss << std::put_time(&tm, "%H:%M:%S") << " [" << type << "] " << msg;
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

    // Sisa barang tetap di tanah: Medkit, Painkiller, 8x Scope, Red Dot, Beryl M762, dll.

    g_logs.clear();
    addLog("INIT", "Sistem PUBG Inventory Manager dimulai.");
    addLog("STATE", "Survivor_01 dimuat: M416 (3 Mods terpasang) & Kar98k.");
    addLog("MEMORY", "Struktur Data Doubly Linked List & Multi Linked List aktif di heap memori.");
}

static std::string ptrToHex(const void* ptr) {
    if (!ptr) return "NULL";
    char b[32];
    snprintf(b, sizeof(b), "%p", ptr);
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
    std::lock_guard<std::mutex> lock(g_stateMutex);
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
    std::lock_guard<std::mutex> lock(g_stateMutex);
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
        snprintf(buf, sizeof(buf), "[CARE PACKAGE] Air Drop mendarat! %s muncul di area ground loot (Heap Node: %p).",
                 extraItems[pick].namaItem, (void*)newNode);
        addLog("SPAWN", buf);
        ok = true;
    } else if (action == "reset") {
        // Bersihkan memori lama
        // Reset state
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

static std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

static void handleClient(int clientSocket) {
    std::string req;
    char buffer[4096];
    size_t contentLength = 0;
    bool headersDone = false;

    while (true) {
        ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead <= 0) break;
        buffer[bytesRead] = '\0';
        req.append(buffer, bytesRead);

        if (!headersDone) {
            size_t hEnd = req.find("\r\n\r\n");
            if (hEnd != std::string::npos) {
                headersDone = true;
                std::string clHeader = "Content-Length:";
                size_t clPos = req.find(clHeader);
                if (clPos == std::string::npos) {
                    clHeader = "content-length:";
                    clPos = req.find(clHeader);
                }
                if (clPos != std::string::npos && clPos < hEnd) {
                    size_t vStart = req.find_first_not_of(" \t", clPos + clHeader.length());
                    size_t vEnd = req.find("\r\n", vStart);
                    if (vStart != std::string::npos && vEnd != std::string::npos) {
                        try { contentLength = std::stoul(req.substr(vStart, vEnd - vStart)); } catch(...) {}
                    }
                }
                size_t bodyGot = req.length() - (hEnd + 4);
                if (bodyGot >= contentLength) break;
            }
        } else {
            size_t hEnd = req.find("\r\n\r\n");
            size_t bodyGot = req.length() - (hEnd + 4);
            if (bodyGot >= contentLength) break;
        }
    }

    if (req.empty()) {
        close(clientSocket);
        return;
    }

    std::istringstream stream(req);
    std::string method, path, protocol;
    stream >> method >> path >> protocol;

    // Check query params if any
    std::string queryStr;
    size_t qPos = path.find('?');
    if (qPos != std::string::npos) {
        queryStr = path.substr(qPos + 1);
        path = path.substr(0, qPos);
    }

    std::string contentType = "text/plain";
    std::string responseBody;
    int statusCode = 200;
    std::string statusMsg = "OK";

    if (method == "OPTIONS") {
        statusCode = 204;
        statusMsg = "No Content";
        responseBody = "";
    } else if (method == "GET" && path == "/api/state") {
        contentType = "application/json";
        responseBody = getGameStateJson();
    } else if ((method == "POST" || method == "GET") && path == "/api/action") {
        contentType = "application/json";

        // Parse params from query string or body
        std::string rawData = queryStr;
        if (method == "POST") {
            size_t bodyPos = req.find("\r\n\r\n");
            if (bodyPos != std::string::npos) {
                std::string body = req.substr(bodyPos + 4);
                if (!body.empty()) rawData = body;
            }
        }

        // Helper extraction
        auto getParam = [&](const std::string& key) -> std::string {
            // First check JSON format: "key": "value" or "key": 123
            std::string qKey = "\"" + key + "\"";
            size_t kPos = rawData.find(qKey);
            if (kPos != std::string::npos) {
                size_t colon = rawData.find(':', kPos + qKey.length());
                if (colon != std::string::npos) {
                    size_t vStart = rawData.find_first_not_of(" \t\r\n", colon + 1);
                    if (vStart != std::string::npos) {
                        if (rawData[vStart] == '"') {
                            vStart++;
                            size_t vEnd = rawData.find('"', vStart);
                            if (vEnd != std::string::npos) {
                                return rawData.substr(vStart, vEnd - vStart);
                            }
                        } else {
                            size_t vEnd = rawData.find_first_of(",}\" \t\r\n", vStart);
                            if (vEnd == std::string::npos) vEnd = rawData.length();
                            return rawData.substr(vStart, vEnd - vStart);
                        }
                    }
                }
            }
            // URL params: key=value
            size_t pPos = rawData.find(key + "=");
            if (pPos != std::string::npos) {
                size_t vStart = pPos + key.length() + 1;
                size_t vEnd = rawData.find('&', vStart);
                if (vEnd == std::string::npos) vEnd = rawData.length();
                return rawData.substr(vStart, vEnd - vStart);
            }
            return "";
        };

        std::string act = getParam("action");
        int idItem = 0, idWeapon = 0, level = 0;
        try { idItem = std::stoi(getParam("idItem")); } catch(...) {}
        try { idWeapon = std::stoi(getParam("idWeapon")); } catch(...) {}
        try { level = std::stoi(getParam("level")); } catch(...) {}
        std::string slotType = getParam("slotType");

        responseBody = handleAction(act, idItem, idWeapon, slotType, level);
    } else if (path == "/" || path == "/index.html") {
        contentType = "text/html; charset=utf-8";
        responseBody = readFile("web/index.html");
        if (responseBody.empty()) {
            statusCode = 404;
            responseBody = "<h1>404 Not Found: web/index.html</h1>";
        }
    } else if (path == "/style.css") {
        contentType = "text/css; charset=utf-8";
        responseBody = readFile("web/style.css");
    } else if (path == "/app.js") {
        contentType = "application/javascript; charset=utf-8";
        responseBody = readFile("web/app.js");
    } else {
        statusCode = 404;
        responseBody = "Not Found";
    }

    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusMsg << "\r\n";
    response << "Content-Type: " << contentType << "\r\n";
    response << "Content-Length: " << responseBody.length() << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Access-Control-Allow-Methods: GET, POST, OPTIONS, HEAD\r\n";
    response << "Access-Control-Allow-Headers: Content-Type, Accept, X-Requested-With\r\n";
    response << "Access-Control-Max-Age: 86400\r\n";
    response << "Connection: close\r\n\r\n";
    response << responseBody;

    std::string fullResp = response.str();
    send(clientSocket, fullResp.c_str(), fullResp.length(), 0);
    close(clientSocket);
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    resetGameState();

    int serverFd = -1;
    sockaddr_in address{};
    int opt = 1;

    // Coba bind ke port, jika sibuk, coba fallback ke port berikutnya (8080, 8081, 8085, dsb)
    int maxAttempts = 10;
    while (maxAttempts-- > 0) {
        serverFd = socket(AF_INET, SOCK_STREAM, 0);
        if (serverFd < 0) {
            std::cerr << "Gagal membuat socket!" << std::endl;
            return 1;
        }

        setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        std::memset(&address, 0, sizeof(address));
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);

        if (bind(serverFd, (struct sockaddr*)&address, sizeof(address)) == 0) {
            break; // Berhasil bind
        }

        close(serverFd);
        port++;
    }

    if (listen(serverFd, 20) < 0) {
        std::cerr << "Gagal listening pada socket di port " << port << "!" << std::endl;
        if (serverFd >= 0) close(serverFd);
        return 1;
    }

    std::cout << "========================================================\n";
    std::cout << "   PUBG BATTLEGROUNDS - INVENTORY MANAGEMENT SYSTEM     \n";
    std::cout << "        DOUBLY LINKED LIST & MULTI LINKED LIST          \n";
    std::cout << "========================================================\n";
    std::cout << "[SERVER BERJALAN] Web GUI aktif di:\n";
    std::cout << "   >>> http://localhost:" << port << " <<<\n";
    std::cout << "Membuka peramban (browser) otomatis...\n";
    std::cout << "Tekan Ctrl+C di terminal ini untuk menghentikan server.\n";
    std::cout << "========================================================\n" << std::endl;

    // Buka browser otomatis
#if defined(__APPLE__)
    std::string cmd = "open http://localhost:" + std::to_string(port) + " &";
    system(cmd.c_str());
#elif defined(_WIN32)
    std::string cmd = "start http://localhost:" + std::to_string(port);
    system(cmd.c_str());
#else
    std::string cmd = "xdg-open http://localhost:" + std::to_string(port) + " >/dev/null 2>&1 &";
    system(cmd.c_str());
#endif

    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        int clientSocket = accept(serverFd, (struct sockaddr*)&clientAddr, &clientLen);
        if (clientSocket >= 0) {
            std::thread(handleClient, clientSocket).detach();
        }
    }

    close(serverFd);
    return 0;
}
