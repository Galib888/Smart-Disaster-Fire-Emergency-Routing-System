#define WIN32_LEAN_AND_MEAN

#include <winsock2.h>
#include <ws2tcpip.h>

#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

#include "Graph.h"

#include "MaxHeap.h"
#include "css.h"
#include "index.h"
#include "js.h"

#pragma comment(lib, "Ws2_32.lib")

struct RescueRequest {
    std::string caller;
    std::string location;
    int priority;
    int order;

    bool operator<(const RescueRequest& other) const {
        if (priority != other.priority) return priority < other.priority;
        return order > other.order;
    }
};

const std::string LOCATION_NAMES[] = {
    "Rajshahi Fire Station",
    "Rajshahi North Fire Station",
    "Rajshahi University Fire Station",
    "Rajshahi Medical College Hospital",
    "Rajshahi College",
    "Varendra Research Museum",
    "Shaheb Bazar Zero Point",
    "Rajshahi Railway Station",
    "Rajshahi Court Station",
    "Padma Garden (T-Bandh)",
    "Shaheed A.H.M. Kamaruzzaman Central Park and Zoo",
    "University of Rajshahi Main Gate",
    "Rajshahi University Railway Station",
    "RUET",
    "University of Rajshahi Binodpur Gate",
    "Shah Makhdum Airport",
    "Rajshahi Central Bus Terminal",
    "Varendra University",
    "District Judge Court, Rajshahi",
    "Bangladesh Bank Rajshahi Office"
};

const auto LOCATION_COUNT = sizeof(LOCATION_NAMES) / sizeof(LOCATION_NAMES[0]);

const int RAJSHAHI_FIRE_STATION = 0;
const int RAJSHAHI_NORTH_FIRE_STATION = 1;
const int RAJSHAHI_UNIVERSITY_FIRE_STATION = 2;
const int RAJSHAHI_MEDICAL_COLLEGE_HOSPITAL = 3;
const int RAJSHAHI_COLLEGE = 4;
const int VARENDRA_RESEARCH_MUSEUM = 5;
const int SHAHEB_BAZAR_ZERO_POINT = 6;
const int RAJSHAHI_RAILWAY_STATION = 7;
const int RAJSHAHI_COURT_STATION = 8;
const int PADMA_GARDEN_T_BANDH = 9;
const int SHAHEED_AHM_KAMRUZZAMAN_PARK_AND_ZOO = 10;
const int RAJSHAHI_UNIVERSITY_MAIN_GATE = 11;
const int RAJSHAHI_UNIVERSITY_RAILWAY_STATION = 12;
const int RUET = 13;
const int RAJSHAHI_UNIVERSITY_BINODPUR_GATE = 14;
const int SHAH_MAKHDUM_AIRPORT = 15;
const int RAJSHAHI_CENTRAL_BUS_TERMINAL = 16;
const int VARENDRA_UNIVERSITY = 17;
const int DISTRICT_JUDGE_COURT = 18;
const int BANGLADESH_BANK_RAJSHAHI_OFFICE = 19;

int find_location_id(const std::string& name) {
    for (int i = 0; i < static_cast<int>(LOCATION_COUNT); ++i) {
        if (LOCATION_NAMES[i] == name) return i;
    }
    return -1;
}

struct ApplicationState {
    Graph<int>& roads;

    MaxHeap<RescueRequest>& requests;
    int& nextRequestOrder;
};

void add_sample_roads(Graph<int>& roads) {
    // Verified real-world road connections and distances (km) across Rajshahi Metropolitan Area.

    // Dargapara / Riverfront / Old Town
    roads.add_edge(0, 9, 1);   // Rajshahi Fire Station to Padma Garden (T-Bandh)
    roads.add_edge(0, 4, 1);   // Rajshahi Fire Station to Rajshahi College
    roads.add_edge(0, 6, 2);   // Rajshahi Fire Station to Shaheb Bazar Zero Point

    // Central & Commercial Core (Shaheb Bazar & Heritage)
    roads.add_edge(4, 5, 1);   // Rajshahi College to Varendra Research Museum
    roads.add_edge(4, 6, 1);   // Rajshahi College to Shaheb Bazar Zero Point
    roads.add_edge(5, 6, 1);   // Varendra Research Museum to Shaheb Bazar Zero Point
    roads.add_edge(6, 9, 2);   // Shaheb Bazar Zero Point to Padma Garden (T-Bandh)
    roads.add_edge(6, 7, 2);   // Shaheb Bazar Zero Point to Rajshahi Railway Station
    roads.add_edge(6, 16, 2);  // Shaheb Bazar Zero Point to Shiroil Bus Terminal
    roads.add_edge(6, 3, 2);   // Shaheb Bazar Zero Point to RMCH (Laxmipur)
    roads.add_edge(6, 19, 2);  // Shaheb Bazar Zero Point to Bangladesh Bank (Kazihata)

    // Shiroil Transport Hub & Connections
    roads.add_edge(7, 16, 1);  // Rajshahi Railway Station to Shiroil Bus Terminal
    roads.add_edge(7, 1, 3);   // Rajshahi Railway Station to Rajshahi North Fire Station (Goalpara)
    roads.add_edge(7, 10, 3);  // Rajshahi Railway Station to Central Park and Zoo
    roads.add_edge(16, 13, 4); // Shiroil Bus Terminal to RUET (Kazla)

    // West Zone (Court, Kazihata, Laxmipur, Central Park)
    roads.add_edge(3, 19, 1);  // RMCH (Laxmipur) to Bangladesh Bank (Kazihata)
    roads.add_edge(3, 10, 1);  // RMCH (Laxmipur) to Central Park and Zoo
    roads.add_edge(10, 9, 2);  // Central Park and Zoo to Padma Garden (T-Bandh)
    roads.add_edge(10, 18, 2); // Central Park and Zoo to District Judge Court
    roads.add_edge(18, 8, 1);  // District Judge Court to Rajshahi Court Station
    roads.add_edge(18, 19, 2); // District Judge Court to Bangladesh Bank (Kazihata)
    roads.add_edge(8, 19, 2);  // Rajshahi Court Station to Bangladesh Bank (Kazihata)

    // North Zone (Goalpara, Airport, Varendra University)
    roads.add_edge(1, 15, 7);  // Rajshahi North Fire Station to Shah Makhdum Airport
    roads.add_edge(1, 17, 3);  // Rajshahi North Fire Station to Varendra University (Chandrima)
    roads.add_edge(17, 15, 7); // Varendra University to Shah Makhdum Airport
    roads.add_edge(17, 16, 4); // Varendra University to Shiroil Bus Terminal
    roads.add_edge(17, 14, 5); // Varendra University to RU Binodpur Gate

    // East Corridor (RUET, RU Main Gate, Binodpur, RU Fire Station, RU Station)
    roads.add_edge(6, 13, 4);  // Shaheb Bazar Zero Point to RUET (Kazla)
    roads.add_edge(13, 11, 1); // RUET (Kazla) to RU Main Gate (Motihar)
    roads.add_edge(11, 14, 2); // RU Main Gate to RU Binodpur Gate
    roads.add_edge(13, 14, 3); // RUET (Kazla) to RU Binodpur Gate
    roads.add_edge(2, 11, 2);  // RU Fire Station to RU Main Gate
    roads.add_edge(2, 13, 2);  // RU Fire Station to RUET (Kazla)
    roads.add_edge(2, 12, 2);  // RU Fire Station to RU Railway Station
    roads.add_edge(11, 12, 2); // RU Main Gate to RU Railway Station
    roads.add_edge(12, 14, 2); // RU Railway Station to RU Binodpur Gate
}

std::string json_escape(const std::string& value) {
    std::ostringstream escaped;
    for (unsigned char character : value) {
        switch (character) {
        case '"': escaped << "\\\""; break;
        case '\\': escaped << "\\\\"; break;
        case '\b': escaped << "\\b"; break;
        case '\f': escaped << "\\f"; break;
        case '\n': escaped << "\\n"; break;
        case '\r': escaped << "\\r"; break;
        case '\t': escaped << "\\t"; break;
        default:
            if (character < 0x20) {
                const char hex[] = "0123456789abcdef";
                escaped << "\\u00" << hex[character >> 4] << hex[character & 0x0f];
            } else {
                escaped << static_cast<char>(character);
            }
        }
    }
    return escaped.str();
}

bool json_value_start(const std::string& body, const std::string& key, size_t& position) {
    const std::string field = "\"" + key + "\"";
    position = body.find(field);
    if (position == std::string::npos) return false;
    position = body.find(':', position + field.size());
    if (position == std::string::npos) return false;
    ++position;
    while (position < body.size() && (body[position] == ' ' || body[position] == '\r' ||
                                      body[position] == '\n' || body[position] == '\t')) ++position;
    return position < body.size();
}

bool json_string(const std::string& body, const std::string& key, std::string& value) {
    size_t position;
    if (!json_value_start(body, key, position) || body[position] != '"') return false;
    ++position;
    value.clear();
    while (position < body.size()) {
        char character = body[position++];
        if (character == '"') return true;
        if (character == '\\' && position < body.size()) {
            char escaped = body[position++];
            switch (escaped) {
            case '"': value += '"'; break;
            case '\\': value += '\\'; break;
            case '/': value += '/'; break;
            case 'n': value += '\n'; break;
            case 'r': value += '\r'; break;
            case 't': value += '\t'; break;
            default: value += escaped; break;
            }
        } else {
            value += character;
        }
    }
    return false;
}

bool json_integer(const std::string& body, const std::string& key, int& value) {
    size_t position;
    if (!json_value_start(body, key, position)) return false;
    size_t end = position;
    if (body[end] == '-') ++end;
    const size_t firstDigit = end;
    while (end < body.size() && body[end] >= '0' && body[end] <= '9') ++end;
    if (end == firstDigit) return false;
    try {
        value = std::stoi(body.substr(position, end - position));
    } catch (...) {
        return false;
    }
    return true;
}

std::string make_locations_json() {
    std::ostringstream json;
    json << "{\"locations\":[";
    for (int i = 0; i < static_cast<int>(LOCATION_COUNT); ++i) {
        if (i > 0) json << ',';
        json << "{\"id\":" << i << ",\"name\":\"" << json_escape(LOCATION_NAMES[i]) << "\"}";
    }
    json << "]}";
    return json.str();
}

std::string make_roads_json(const Graph<int>& roads) {
    std::ostringstream json;
    json << "{\"roads\":[";
    bool first = true;
    for (int source = 0; source < roads.vertex_count(); ++source) {
        const int neighbors = roads.adjacent_count(source);
        for (int i = 0; i < neighbors; ++i) {
            int destination;
            int distance;
            if (!roads.adjacent_at(source, i, destination, distance) || source >= destination) continue;
            if (!first) json << ',';
            first = false;
            json << "{\"from\":\"" << json_escape(LOCATION_NAMES[source])
                 << "\",\"to\":\"" << json_escape(LOCATION_NAMES[destination])
                 << "\",\"distance\":" << distance << '}';
        }
    }
    json << "]}";
    return json.str();
}

std::string make_path_json(const int* path, int pathLength) {
    std::ostringstream json;
    json << '[';
    for (int i = 0; i < pathLength; ++i) {
        if (i > 0) json << ',';
        json << "{\"id\":" << path[i] << ",\"name\":\""
             << json_escape(LOCATION_NAMES[path[i]]) << "\"}";
    }
    json << ']';
    return json.str();
}

std::string make_state_json(const ApplicationState& state) {
    std::ostringstream json;
    json << "{\"locations\":" << state.roads.vertex_count()
         << ",\"roads\":" << state.roads.edge_count()
         << ",\"pending\":" << state.requests.heap_size() << '}';
    return json.str();
}

void send_response(SOCKET client, int status, const std::string& contentType,
                   const std::string& body) {
    const char* statusText = status == 200 ? "OK"
        : status == 400 ? "Bad Request"
        : status == 404 ? "Not Found"
        : status == 405 ? "Method Not Allowed"
        : "Internal Server Error";
    std::ostringstream response;
    response << "HTTP/1.1 " << status << ' ' << statusText << "\r\n"
             << "Content-Type: " << contentType << "; charset=utf-8\r\n"
             << "Content-Length: " << body.size() << "\r\n"
             << "Connection: close\r\nCache-Control: no-store\r\n\r\n" << body;
    const std::string output = response.str();
    size_t sent = 0;
    while (sent < output.size()) {
        const int chunk = static_cast<int>((std::min)(output.size() - sent,
                                      static_cast<size_t>((std::numeric_limits<int>::max)())));
        const int result = send(client, output.c_str() + sent, chunk, 0);
        if (result == SOCKET_ERROR || result == 0) break;
        sent += static_cast<size_t>(result);
    }
}

std::string lowercase(std::string text) {
    for (char& character : text)
        if (character >= 'A' && character <= 'Z') character = static_cast<char>(character - 'A' + 'a');
    return text;
}

bool receive_more(SOCKET client, std::string& request) {
    char buffer[4096];
    const int received = recv(client, buffer, sizeof(buffer), 0);
    if (received <= 0) return false;
    request.append(buffer, received);
    return request.size() <= 65536;
}

void handle_client(SOCKET client, ApplicationState& state) {
    std::string request;
    size_t headersEnd = std::string::npos;
    while ((headersEnd = request.find("\r\n\r\n")) == std::string::npos) {
        if (!receive_more(client, request)) {
            send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Invalid request.\"}");
            closesocket(client);
            return;
        }
    }

    const std::string headers = request.substr(0, headersEnd);
    const std::string lowerHeaders = lowercase(headers);
    size_t contentLength = 0;
    const size_t lengthHeader = lowerHeaders.find("content-length:");
    if (lengthHeader != std::string::npos) {
        const size_t valueStart = lowerHeaders.find_first_not_of(" \t", lengthHeader + 15);
        if (valueStart != std::string::npos) {
            try { contentLength = static_cast<size_t>(std::stoul(lowerHeaders.substr(valueStart))); }
            catch (...) { contentLength = 0; }
        }
    }
    const size_t bodyStart = headersEnd + 4;
    if (contentLength > 65536 || bodyStart + contentLength > 65536) {
        send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Request is too large.\"}");
        closesocket(client);
        return;
    }
    while (request.size() < bodyStart + contentLength) {
        if (!receive_more(client, request)) {
            send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Incomplete request.\"}");
            closesocket(client);
            return;
        }
    }

    const size_t lineEnd = request.find("\r\n");
    if (lineEnd == std::string::npos) {
        send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Invalid request line.\"}");
        closesocket(client);
        return;
    }
    std::istringstream requestLine(request.substr(0, lineEnd));
    std::string method, path, protocol;
    requestLine >> method >> path >> protocol;
    const std::string body = request.substr(bodyStart, contentLength);

    if (method == "GET" && path == "/") {
        send_response(client, 200, "text/html", index_html);
    } else if (method == "GET" && path == "/app.css") {
        send_response(client, 200, "text/css", css_content);
    } else if (method == "GET" && path == "/app.js") {
        send_response(client, 200, "application/javascript", js_content);
    } else if (method == "GET" && path == "/api/state") {
        send_response(client, 200, "application/json", make_state_json(state));
    } else if (method == "GET" && path == "/api/locations") {
        send_response(client, 200, "application/json", make_locations_json());
    } else if (method == "GET" && path == "/api/roads") {
        send_response(client, 200, "application/json", make_roads_json(state.roads));
    } else if (method == "POST" && path == "/api/route") {
        int from = -1;
        int to = -1;
        if (!json_integer(body, "from", from) || !json_integer(body, "to", to) ||
            from < 0 || from >= static_cast<int>(LOCATION_COUNT) ||
            to < 0 || to >= static_cast<int>(LOCATION_COUNT)) {
            send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Choose two valid locations.\"}");
        } else {
            int route[LOCATION_COUNT];
            int routeLength = 0;
            int distance = 0;
            if (!state.roads.brute_force_shortest_path(from, to, route, routeLength, distance)) {
                send_response(client, 200, "application/json", "{\"ok\":false,\"message\":\"No route connects those locations.\"}");
            } else {
                std::ostringstream json;
                json << "{\"ok\":true,\"distance\":" << distance
                     << ",\"path\":" << make_path_json(route, routeLength) << '}';
                send_response(client, 200, "application/json", json.str());
            }
        }
    } else if (method == "POST" && path == "/api/requests") {
        std::string caller;
        int location = -1;
        int priority = 0;
        if (!json_string(body, "caller", caller) || caller.empty() ||
            !json_integer(body, "location", location) || location < 0 ||
            location >= static_cast<int>(LOCATION_COUNT) ||
            !json_integer(body, "priority", priority) || priority < 1 || priority > 5) {
            send_response(client, 400, "application/json", "{\"ok\":false,\"message\":\"Enter a caller, valid location, and priority from 1 to 5.\"}");
        } else {
            RescueRequest request{ caller, LOCATION_NAMES[location], priority, state.nextRequestOrder++ };
            state.requests.insert(request);
            std::ostringstream json;
            json << "{\"ok\":true,\"pending\":" << state.requests.heap_size()
                 << ",\"message\":\"Rescue request added to the priority queue.\"}";
            send_response(client, 200, "application/json", json.str());
        }
    } else if (method == "POST" && path == "/api/dispatch") {
        RescueRequest request;
        if (!state.requests.peek(request)) {
            send_response(client, 200, "application/json", "{\"ok\":false,\"message\":\"There are no pending rescue requests.\"}");
        } else {
            state.requests.pop();
            const int fireStations[] = {
                RAJSHAHI_FIRE_STATION,
                RAJSHAHI_NORTH_FIRE_STATION,
                RAJSHAHI_UNIVERSITY_FIRE_STATION
            };
            int bestRoute[LOCATION_COUNT];
            int candidateRoute[LOCATION_COUNT];
            int bestLength = 0;
            int bestDistance = (std::numeric_limits<int>::max)();
            int incidentLocation = -1;
            incidentLocation = find_location_id(request.location);

            for (int station : fireStations) {
                int candidateLength = 0;
                int candidateDistance = 0;
                if (incidentLocation >= 0 && state.roads.brute_force_shortest_path(
                        station, incidentLocation, candidateRoute, candidateLength, candidateDistance) &&
                    candidateDistance < bestDistance) {
                    bestDistance = candidateDistance;
                    bestLength = candidateLength;
                    for (int i = 0; i < candidateLength; ++i) bestRoute[i] = candidateRoute[i];
                }
            }

            if (bestLength == 0) {
                send_response(client, 200, "application/json", "{\"ok\":false,\"message\":\"No route is available to this incident location.\"}");
            } else {
                std::ostringstream json;
                json << "{\"ok\":true,\"caller\":\"" << json_escape(request.caller)
                     << "\",\"priority\":" << request.priority
                     << ",\"station\":\"" << json_escape(LOCATION_NAMES[bestRoute[0]])
                     << "\",\"distance\":" << bestDistance
                     << ",\"path\":" << make_path_json(bestRoute, bestLength) << '}';
                send_response(client, 200, "application/json", json.str());
            }
        }
    } else {
        send_response(client, 404, "application/json", "{\"ok\":false,\"message\":\"Page or API endpoint not found.\"}");
    }

    closesocket(client);
}

int main() {

    Graph<int> roads(static_cast<int>(LOCATION_COUNT));
    add_sample_roads(roads);

    MaxHeap<RescueRequest> requests;
    int nextRequestOrder = 0;
    ApplicationState state{ roads, requests, nextRequestOrder };

    WSADATA winsock;
    if (WSAStartup(MAKEWORD(2, 2), &winsock) != 0) {
        std::cerr << "Could not start Windows networking.\n";
        return 1;
    }

    const SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) {
        std::cerr << "Could not create the local web server socket.\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8099);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    const int bindResult = ::bind(server, reinterpret_cast<const sockaddr*>(&address),
                                  static_cast<int>(sizeof(address)));
    const int listenResult = ::listen(server, SOMAXCONN);
    if (bindResult == SOCKET_ERROR || listenResult == SOCKET_ERROR) {
        std::cerr << "Could not start the local web server at 127.0.0.1:8099.\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    std::cout << "Smart Disaster & Fire Emergency Routing System is running.\n"
              << "Open http://127.0.0.1:8099 in your browser.\n"
              << "Press Ctrl+C in this window to stop the local server.\n";

    while (true) {
        const SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET) break;
        handle_client(client, state);
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
