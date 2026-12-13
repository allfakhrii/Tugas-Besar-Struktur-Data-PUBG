#include "pubg_engine.hpp"
#include <iostream>
#include <fstream>
#include <thread>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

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
    } else if (path == "/svg_assets.js") {
        contentType = "application/javascript; charset=utf-8";
        responseBody = readFile("web/svg_assets.js");
    } else if (path == "/pubg_wasm.js") {
        contentType = "application/javascript; charset=utf-8";
        responseBody = readFile("web/pubg_wasm.js");
    } else if (path == "/pubg_wasm.wasm") {
        contentType = "application/wasm";
        responseBody = readFile("web/pubg_wasm.wasm");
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
