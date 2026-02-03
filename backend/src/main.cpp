#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <iomanip>
#include "pathfinding.h"

// Get current timestamp as formatted string
std::string getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

// Log a request with details
void logRequest(
    const std::string& method,
    const std::string& endpoint,
    int statusCode,
    const std::string& algorithm,
    int gridRows,
    int gridCols,
    long long processingTimeMs
) {
    std::cout << "[" << getCurrentTimestamp() << "] "
              << method << " " << endpoint << " "
              << statusCode << " | "
              << "algo=" << algorithm << " "
              << "grid=" << gridRows << "x" << gridCols << " "
              << "time=" << processingTimeMs << "ms"
              << std::endl;
}

// Log a simple request (OPTIONS, etc.)
void logSimpleRequest(
    const std::string& method,
    const std::string& endpoint,
    int statusCode
) {
    std::cout << "[" << getCurrentTimestamp() << "] "
              << method << " " << endpoint << " "
              << statusCode
              << std::endl;
}

// Simple JSON parsing and generation
// For production, consider using a proper JSON library like nlohmann/json

std::string escapeJson(const std::string& str) {
    std::ostringstream o;
    for (char c : str) {
        switch (c) {
            case '"': o << "\\\""; break;
            case '\\': o << "\\\\"; break;
            case '\b': o << "\\b"; break;
            case '\f': o << "\\f"; break;
            case '\n': o << "\\n"; break;
            case '\r': o << "\\r"; break;
            case '\t': o << "\\t"; break;
            default: o << c;
        }
    }
    return o.str();
}

std::string vectorToJson(const std::vector<std::vector<int>>& vec) {
    std::ostringstream json;
    json << "[";
    for (size_t i = 0; i < vec.size(); i++) {
        json << "[";
        for (size_t j = 0; j < vec[i].size(); j++) {
            json << vec[i][j];
            if (j < vec[i].size() - 1) json << ",";
        }
        json << "]";
        if (i < vec.size() - 1) json << ",";
    }
    json << "]";
    return json.str();
}

std::string createResponse(const PathfindingResult& result, double computationTimeMs) {
    std::ostringstream json;
    json << std::fixed << std::setprecision(2);
    json << "{";
    // Always return visited and path (path is empty if no path found)
    json << "\"visited\":" << vectorToJson(result.visited) << ",";
    json << "\"path\":" << vectorToJson(result.path) << ",";
    json << "\"computationTime\":" << computationTimeMs;
    json << "}";
    return json.str();
}

// Simple HTTP server implementation using sockets
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
// Link with -lws2_32 when compiling with g++
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#include <thread>
#include <vector>

class SimpleHTTPServer {
private:
    int serverSocket;
    bool running;

    void handleRequest(int clientSocket) {
        std::string request;
        char buffer[4096] = {0};
        int totalBytesRead = 0;
        
        // Read the full request (may need multiple reads)
        while (true) {
            int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (bytesRead <= 0) break;
            
            buffer[bytesRead] = '\0';
            request += std::string(buffer, bytesRead);
            totalBytesRead += bytesRead;
            
            // Check if we've received the full request
            size_t headerEnd = request.find("\r\n\r\n");
            if (headerEnd != std::string::npos) {
                // Check Content-Length if present
                size_t contentLengthPos = request.find("Content-Length:");
                if (contentLengthPos != std::string::npos) {
                    size_t lengthStart = contentLengthPos + 15;
                    size_t lengthEnd = request.find("\r\n", lengthStart);
                    size_t contentLength = std::stoul(request.substr(lengthStart, lengthEnd - lengthStart));
                    size_t bodyStart = headerEnd + 4;
                    if (request.length() - bodyStart >= contentLength) {
                        break; // We have the full body
                    }
                } else {
                    break; // No Content-Length, assume request is complete
                }
            }
            
            if (totalBytesRead > 100000) break; // Safety limit
        }
        
        if (request.empty()) {
            #ifdef _WIN32
            closesocket(clientSocket);
            #else
            close(clientSocket);
            #endif
            return;
        }
        
        // Check if it's a POST request to /pathfinding
        if (request.find("POST /pathfinding") != std::string::npos) {
            // Extract JSON body
            size_t bodyStart = request.find("\r\n\r\n");
            if (bodyStart != std::string::npos) {
                std::string body = request.substr(bodyStart + 4);
                
                // Simple JSON parsing (for production, use a proper JSON library)
                // Parse algorithm, grid, start, end, allowDiagonal
                std::string algorithm = "A_STAR";
                std::vector<std::vector<int>> grid;
                std::vector<int> start, end;
                bool allowDiagonal = true;
                
                // Extract algorithm
                size_t algoPos = body.find("\"algorithm\"");
                if (algoPos != std::string::npos) {
                    size_t algoStart = body.find("\"", algoPos + 11) + 1;
                    size_t algoEnd = body.find("\"", algoStart);
                    algorithm = body.substr(algoStart, algoEnd - algoStart);
                }
                
                // Extract grid (2D array)
                size_t gridPos = body.find("\"grid\"");
                if (gridPos != std::string::npos) {
                    size_t gridStart = body.find("[", gridPos);
                    if (gridStart != std::string::npos) {
                        int bracketCount = 0;
                        size_t i = gridStart;
                        std::vector<int> currentRow;
                        
                        while (i < body.length()) {
                            if (body[i] == '[') {
                                bracketCount++;
                                if (bracketCount == 2) {
                                    currentRow.clear();
                                }
                            } else if (body[i] == ']') {
                                if (bracketCount == 2 && !currentRow.empty()) {
                                    grid.push_back(currentRow);
                                    currentRow.clear();
                                }
                                bracketCount--;
                                if (bracketCount == 0) break;
                            } else if (bracketCount == 2) {
                                if (body[i] >= '0' && body[i] <= '9') {
                                    // Handle multi-digit numbers
                                    int num = 0;
                                    while (i < body.length() && body[i] >= '0' && body[i] <= '9') {
                                        num = num * 10 + (body[i] - '0');
                                        i++;
                                    }
                                    currentRow.push_back(num);
                                    i--; // Adjust for loop increment
                                }
                            }
                            i++;
                        }
                    }
                }
                
                // Extract start
                size_t startPos = body.find("\"start\"");
                if (startPos != std::string::npos) {
                    size_t startStart = body.find("[", startPos) + 1;
                    size_t startEnd = body.find("]", startStart);
                    std::string startStr = body.substr(startStart, startEnd - startStart);
                    // Remove whitespace
                    startStr.erase(std::remove_if(startStr.begin(), startStr.end(), ::isspace), startStr.end());
                    size_t comma = startStr.find(",");
                    if (comma != std::string::npos) {
                        start.push_back(std::stoi(startStr.substr(0, comma)));
                        start.push_back(std::stoi(startStr.substr(comma + 1)));
                    }
                }
                
                // Extract end
                size_t endPos = body.find("\"end\"");
                if (endPos != std::string::npos) {
                    size_t endStart = body.find("[", endPos) + 1;
                    size_t endEnd = body.find("]", endStart);
                    std::string endStr = body.substr(endStart, endEnd - endStart);
                    // Remove whitespace
                    endStr.erase(std::remove_if(endStr.begin(), endStr.end(), ::isspace), endStr.end());
                    size_t comma = endStr.find(",");
                    if (comma != std::string::npos) {
                        end.push_back(std::stoi(endStr.substr(0, comma)));
                        end.push_back(std::stoi(endStr.substr(comma + 1)));
                    }
                }
                
                // Extract allowDiagonal
                size_t diagPos = body.find("\"allowDiagonal\"");
                if (diagPos != std::string::npos) {
                    size_t diagStart = body.find(":", diagPos) + 1;
                    std::string diagStr = body.substr(diagStart, 5);
                    allowDiagonal = (diagStr.find("true") != std::string::npos);
                }
                
                // Validate required fields
                if (grid.empty() || start.size() != 2 || end.size() != 2) {
                    std::string errorResponse = "{\"visited\":[],\"path\":[]}";
                    std::string httpResponse = 
                        "HTTP/1.1 400 Bad Request\r\n"
                        "Content-Type: application/json\r\n"
                        "Access-Control-Allow-Origin: *\r\n"
                        "Access-Control-Allow-Methods: POST, OPTIONS\r\n"
                        "Access-Control-Allow-Headers: Content-Type\r\n"
                        "Content-Length: " + std::to_string(errorResponse.length()) + "\r\n"
                        "\r\n" + errorResponse;
                    send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
                    logRequest("POST", "/pathfinding", 400, algorithm, 0, 0, 0);
                } else {
                    // Run pathfinding with timing
                    auto startTime = std::chrono::high_resolution_clock::now();
                    
                    PathfindingResult result = Pathfinding::findPath(
                        algorithm, grid, start, end, allowDiagonal
                    );
                    
                    auto endTime = std::chrono::high_resolution_clock::now();
                    auto durationUs = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
                    double computationTimeMs = durationUs.count() / 1000.0;
                    
                    // Send response with appropriate status code
                    std::string response = createResponse(result, computationTimeMs);
                    int statusCode = result.success ? 200 : 404;
                    std::string statusLine = result.success ? "HTTP/1.1 200 OK\r\n" : "HTTP/1.1 404 Not Found\r\n";
                    std::string httpResponse = 
                        statusLine +
                        "Content-Type: application/json\r\n"
                        "Access-Control-Allow-Origin: *\r\n"
                        "Access-Control-Allow-Methods: POST, OPTIONS\r\n"
                        "Access-Control-Allow-Headers: Content-Type\r\n"
                        "Content-Length: " + std::to_string(response.length()) + "\r\n"
                        "\r\n" + response;
                    
                    send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
                    
                    // Log the request
                    int gridRows = grid.size();
                    int gridCols = grid.empty() ? 0 : grid[0].size();
                    logRequest("POST", "/pathfinding", statusCode, algorithm, gridRows, gridCols, static_cast<long long>(computationTimeMs));
                }
            }
        } else if (request.find("OPTIONS") != std::string::npos) {
            // Handle CORS preflight
            std::string httpResponse = 
                "HTTP/1.1 200 OK\r\n"
                "Access-Control-Allow-Origin: *\r\n"
                "Access-Control-Allow-Methods: POST, OPTIONS\r\n"
                "Access-Control-Allow-Headers: Content-Type\r\n"
                "\r\n";
            send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
            logSimpleRequest("OPTIONS", "/pathfinding", 200);
        }
        
        #ifdef _WIN32
        closesocket(clientSocket);
        #else
        close(clientSocket);
        #endif
    }

public:
    SimpleHTTPServer() : serverSocket(-1), running(false) {}

    bool start(int port) {
        #ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            return false;
        }
        #endif

        serverSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSocket < 0) {
            std::cerr << "Socket creation failed" << std::endl;
            return false;
        }

        int opt = 1;
        #ifdef _WIN32
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
        #else
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        #endif

        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);

        if (bind(serverSocket, (sockaddr*)&address, sizeof(address)) < 0) {
            std::cerr << "Bind failed" << std::endl;
            return false;
        }

        if (listen(serverSocket, 10) < 0) {
            std::cerr << "Listen failed" << std::endl;
            return false;
        }

        running = true;
        std::cout << "Server listening on port " << port << std::endl;

        while (running) {
            sockaddr_in clientAddr;
            #ifdef _WIN32
            int addrLen = sizeof(clientAddr);
            #else
            socklen_t addrLen = sizeof(clientAddr);
            #endif
            int clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &addrLen);

            if (clientSocket >= 0) {
                std::thread(&SimpleHTTPServer::handleRequest, this, clientSocket).detach();
            }
        }

        return true;
    }

    void stop() {
        running = false;
        #ifdef _WIN32
        closesocket(serverSocket);
        WSACleanup();
        #else
        close(serverSocket);
        #endif
    }
};

int main() {
    SimpleHTTPServer server;
    std::cout << "Starting Pathfinding Server..." << std::endl;
    std::cout << "Server will run on http://localhost:8080" << std::endl;
    
    if (!server.start(8080)) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }

    return 0;
}
