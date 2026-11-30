#include <iostream>
#include <limits>
#include <string>

#include "Graph.h"
#include "HashTable.h"
#include "MaxHeap.h"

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
    "Rajshahi Fire Station (Dargapara)",
    "Rajshahi North Fire Station (Goalpara)",
    "Rajshahi University Fire Station",
    "Rajshahi Medical College Hospital (Laxmipur)",
    "Rajshahi College",
    "Varendra Research Museum",
    "Shaheb Bazar Zero Point",
    "Rajshahi Railway Station",
    "Rajshahi Court Station",
    "Padma Garden (T-Bandh)",
    "Shaheed A.H.M. Kamaruzzaman Central Park and Zoo",
    "University of Rajshahi Main Gate (Motihar)",
    "Rajshahi University Railway Station",
    "RUET (Kazla)",
    "University of Rajshahi Binodpur Gate",
    "Shah Makhdum Airport",
    "Rajshahi Central Bus Terminal (Shiroil)",
    "Varendra University (Chandrima, Rajshahi Bypass Road)",
    "District Judge Court, Rajshahi",
    "Bangladesh Bank Rajshahi Office (Natore Road, Majhi Hata)"
};

const auto LOCATION_COUNT = sizeof(LOCATION_NAMES) / sizeof(LOCATION_NAMES[0]);

void show_locations() {
    std::cout << "\nLocations (enter the exact name):\n";
    for (int i = 0; i < LOCATION_COUNT; ++i)
        std::cout << "  " << i << ". " << LOCATION_NAMES[i] << '\n';
}

void show_route(Graph<int>& roads, const HashTable<std::string, int>& locations,
                const std::string& fromName, const std::string& toName) {
    int from = -1;
    int to = -1;
    if (!locations.get(fromName, from) || !locations.get(toName, to)) {
        std::cout << "Unknown location. Use the exact names from the location list.\n";
        return;
    }

    int path[LOCATION_COUNT];
    int pathLength = 0;
    int distance = 0;
    if (!roads.brute_force_shortest_path(from, to, path, pathLength, distance)) {
        std::cout << "No route is available between those locations.\n";
        return;
    }

    std::cout << "Shortest route: ";
    for (int i = 0; i < pathLength; ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << LOCATION_NAMES[path[i]];
    }
    std::cout << "\nTotal distance: " << distance << " km\n";
}

void dispatch_request(Graph<int>& roads, const HashTable<std::string, int>& locations,
                      const RescueRequest& request) {
    const int fireStations[] = { 0, 1, 2 };
    int bestPath[LOCATION_COUNT];
    int candidatePath[LOCATION_COUNT];
    int bestLength = 0;
    int bestDistance = (std::numeric_limits<int>::max)();

    int destination = -1;
    locations.get(request.location, destination);

    for (int station : fireStations) {
        int candidateLength = 0;
        int candidateDistance = 0;
        if (destination >= 0 && roads.brute_force_shortest_path(station, destination, candidatePath,
                                                                 candidateLength, candidateDistance) &&
            candidateDistance < bestDistance) {
            bestDistance = candidateDistance;
            bestLength = candidateLength;
            for (int i = 0; i < candidateLength; ++i) bestPath[i] = candidatePath[i];
        }
    }

    std::cout << "Dispatching for " << request.caller << " (priority " << request.priority << ").\n";
    if (bestLength == 0) {
        std::cout << "No route is available to this incident location.\n";
        return;
    }

    std::cout << "Nearest station: " << LOCATION_NAMES[bestPath[0]] << "\nRoute: ";
    for (int i = 0; i < bestLength; ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << LOCATION_NAMES[bestPath[i]];
    }
    std::cout << "\nEstimated sample-map distance: " << bestDistance << " km\n";
}

int main() {
    HashTable<std::string, int> locations;
    for (int i = 0; i < static_cast<int>(LOCATION_COUNT); ++i) locations.put(LOCATION_NAMES[i], i);

    // Simplified sample road connections and distances (km), not live navigation data.
    Graph<int> roads(static_cast<int>(LOCATION_COUNT));
    roads.add_edge(0, 9, 1);   // Rajshahi Fire Station to Padma Garden
    roads.add_edge(0, 6, 2);   // Rajshahi Fire Station to Shaheb Bazar Zero Point
    roads.add_edge(0, 8, 2);   // Rajshahi Fire Station to Rajshahi Court Station
    roads.add_edge(1, 10, 3);  // Rajshahi North Fire Station to Central Park and Zoo
    roads.add_edge(1, 15, 7);  // Rajshahi North Fire Station to Shah Makhdum Airport
    roads.add_edge(1, 7, 4);   // Rajshahi North Fire Station to Rajshahi Railway Station
    roads.add_edge(2, 11, 2);  // Rajshahi University Fire Station to RU Main Gate
    roads.add_edge(2, 12, 3);  // Rajshahi University Fire Station to RU Railway Station
    roads.add_edge(3, 6, 2);   // Rajshahi Medical College Hospital to Shaheb Bazar Zero Point
    roads.add_edge(4, 6, 2);   // Rajshahi College to Shaheb Bazar Zero Point
    roads.add_edge(4, 5, 2);   // Rajshahi College to Varendra Research Museum
    roads.add_edge(5, 6, 1);   // Varendra Research Museum to Shaheb Bazar Zero Point
    roads.add_edge(6, 7, 2);   // Shaheb Bazar Zero Point to Rajshahi Railway Station
    roads.add_edge(6, 8, 2);   // Shaheb Bazar Zero Point to Rajshahi Court Station
    roads.add_edge(6, 9, 2);   // Shaheb Bazar Zero Point to Padma Garden
    roads.add_edge(6, 11, 7);  // Shaheb Bazar Zero Point to RU Main Gate
    roads.add_edge(6, 16, 2);  // Shaheb Bazar Zero Point to Shiroil Bus Terminal
    roads.add_edge(7, 10, 4);  // Rajshahi Railway Station to Central Park and Zoo
    roads.add_edge(7, 16, 2);  // Rajshahi Railway Station to Shiroil Bus Terminal
    roads.add_edge(10, 15, 5); // Central Park and Zoo to Shah Makhdum Airport
    roads.add_edge(11, 12, 3); // RU Main Gate to RU Railway Station
    roads.add_edge(11, 14, 4); // RU Main Gate to RU Binodpur Gate
    roads.add_edge(12, 14, 3); // RU Railway Station to RU Binodpur Gate
    roads.add_edge(13, 14, 3); // RUET to RU Binodpur Gate
    // Added locations are placed using their mapped city areas; weights remain illustrative.
    roads.add_edge(17, 14, 5); // Varendra University to RU Binodpur Gate
    roads.add_edge(17, 15, 7); // Varendra University to Shah Makhdum Airport
    roads.add_edge(18, 8, 1);  // District Judge Court to Rajshahi Court Station
    roads.add_edge(18, 19, 2); // District Judge Court to Bangladesh Bank Rajshahi Office
    roads.add_edge(19, 6, 3);  // Bangladesh Bank Rajshahi Office to Shaheb Bazar Zero Point
    roads.add_edge(19, 3, 3);  // Bangladesh Bank Rajshahi Office to Rajshahi Medical College Hospital
    roads.add_edge(19, 4, 2);  // Bangladesh Bank Rajshahi Office to Rajshahi College

    MaxHeap<RescueRequest> requests;
    int nextOrder = 0;
    bool running = true;

    std::cout << "Smart Disaster & Fire Emergency Routing System\n"
              << "Sample map for a data structures project.\n";

    while (running) {
        std::cout << "\n1. Find shortest route\n"
                  << "2. Add rescue request\n"
                  << "3. Process highest-priority request\n"
                  << "4. Display road map\n"
                  << "5. Show locations\n"
                  << "0. Exit\n"
                  << "Choose an option: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Please enter a number from the menu.\n";
            continue;
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

        if (choice == 1) {
            show_locations();
            std::string from;
            std::string to;
            std::cout << "Starting location: ";
            std::getline(std::cin, from);
            std::cout << "Destination: ";
            std::getline(std::cin, to);
            show_route(roads, locations, from, to);
        } else if (choice == 2) {
            RescueRequest request;
            std::cout << "Caller name: ";
            std::getline(std::cin, request.caller);
            show_locations();
            std::cout << "Incident location: ";
            std::getline(std::cin, request.location);
            int locationId;
            if (request.caller.empty() || !locations.get(request.location, locationId)) {
                std::cout << "Request not added. Enter a caller and a listed location.\n";
                continue;
            }
            std::cout << "Priority (1 = low, 5 = critical): ";
            if (!(std::cin >> request.priority) || request.priority < 1 || request.priority > 5) {
                std::cin.clear();
                std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                std::cout << "Priority must be a number from 1 to 5.\n";
                continue;
            }
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            request.order = nextOrder++;
            requests.insert(request);
            std::cout << "Rescue request added to the priority queue.\n";
        } else if (choice == 3) {
            RescueRequest request;
            if (!requests.peek(request)) {
                std::cout << "There are no pending rescue requests.\n";
                continue;
            }
            requests.pop();
            dispatch_request(roads, locations, request);
        } else if (choice == 4) {
            std::cout << "Roads are undirected. Use the location list IDs to read this map.\n";
            roads.display();
        } else if (choice == 5) {
            show_locations();
        } else if (choice == 0) {
            running = false;
        } else {
            std::cout << "Please choose an option from the menu.\n";
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}
