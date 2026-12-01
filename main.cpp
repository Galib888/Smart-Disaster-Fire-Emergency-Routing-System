
#include <iostream>
#include <limits>
#include <string>

#include "Graph.h"
#include "MaxHeap.h"

using namespace std;

struct RescueRequest {
    string caller;
    string location;
    int priority;
    int order;

    bool operator<(const RescueRequest& other) const {
        if (priority != other.priority)
            return priority < other.priority;

        return order > other.order;
    }
};

const string LOCATION_NAMES[] = {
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

const int LOCATION_COUNT = sizeof(LOCATION_NAMES) / sizeof(LOCATION_NAMES[0]);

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

int find_location_id(const string& name) {
    for (int i = 0; i < LOCATION_COUNT; ++i) {
        if (LOCATION_NAMES[i] == name) return i;
    }
    return -1;
}

void show_locations() {
    cout << "\nLocations (enter the exact name):\n";

    for (int i = 0; i < LOCATION_COUNT; i++) {
        cout << "  " << i << ". " << LOCATION_NAMES[i] << '\n';
    }
}

void show_route(Graph<int>& roads, const string& fromName, const string& toName) {
    int from = find_location_id(fromName);
    int to = find_location_id(toName);

    if (from < 0 || to < 0) {
        cout << "Unknown location.\n";
        return;
    }

    int path[LOCATION_COUNT];
    int pathLength = 0;
    int distance = 0;

    if (!roads.brute_force_shortest_path(from, to, path, pathLength, distance)) {
        cout << "No route is available between these locations.\n";
        return;
    }

    cout << "Shortest route: ";

    for (int i = 0; i < pathLength; i++) {
        if (i > 0)
            cout << " -> ";

        cout << LOCATION_NAMES[path[i]];
    }

    cout << "\nTotal distance: " << distance << " km\n";
}

void dispatch_request(Graph<int>& roads, const RescueRequest& request) {
    const int fireStations[] = {
        RAJSHAHI_FIRE_STATION,
        RAJSHAHI_NORTH_FIRE_STATION,
        RAJSHAHI_UNIVERSITY_FIRE_STATION
    };

    int bestPath[LOCATION_COUNT];
    int candidatePath[LOCATION_COUNT];
    int bestLength = 0;
    int bestDistance = (numeric_limits<int>::max)();

    const int destination = find_location_id(request.location);

    for (int station : fireStations) {
        int candidateLength = 0;
        int candidateDistance = 0;

        if (destination >= 0 &&
            roads.brute_force_shortest_path(station, destination, candidatePath,
                candidateLength, candidateDistance) &&
            candidateDistance < bestDistance) {

            bestDistance = candidateDistance;
            bestLength = candidateLength;

            for (int i = 0; i < candidateLength; i++) {
                bestPath[i] = candidatePath[i];
            }
        }
    }

    cout << "Dispatching for " << request.caller
        << " (priority " << request.priority << ").\n";

    if (bestLength == 0) {
        cout << "No route is available.\n";
        return;
    }

    cout << "Nearest station: " << LOCATION_NAMES[bestPath[0]] << "\nRoute: ";

    for (int i = 0; i < bestLength; i++) {
        if (i > 0)
            cout << " -> ";

        cout << LOCATION_NAMES[bestPath[i]];
    }

    cout << "\nMap distance: " << bestDistance << " km\n";
}

int main() {
    Graph<int> roads(LOCATION_COUNT);

    roads.add_edge(0, 9, 1);   // Fire Station to Padma Garden
    roads.add_edge(0, 4, 1);   // Fire Station to Rajshahi College
    roads.add_edge(0, 6, 2);   // Fire Station to Shaheb Bazar

    roads.add_edge(4, 5, 1);   // Rajshahi College to Varendra Museum
    roads.add_edge(4, 6, 1);   // Rajshahi College to Shaheb Bazar
    roads.add_edge(5, 6, 1);   // Varendra Museum to Shaheb Bazar
    roads.add_edge(6, 9, 2);   // Shaheb Bazar to Padma Garden
    roads.add_edge(6, 7, 2);   // Shaheb Bazar to Railway Station
    roads.add_edge(6, 16, 2);  // Shaheb Bazar to Bus Terminal
    roads.add_edge(6, 3, 2);   // Shaheb Bazar to RMCH
    roads.add_edge(6, 19, 2);  // Shaheb Bazar to Bangladesh Bank

    roads.add_edge(7, 16, 1);  // Railway Station to Bus Terminal
    roads.add_edge(7, 1, 3);   // Railway Station to North Fire Station
    roads.add_edge(7, 10, 3);  // Railway Station to Central Park
    roads.add_edge(16, 13, 4); // Bus Terminal to RUET

    roads.add_edge(3, 19, 1);  // RMCH to Bangladesh Bank
    roads.add_edge(3, 10, 1);  // RMCH to Central Park
    roads.add_edge(10, 9, 2);  // Central Park to Padma Garden
    roads.add_edge(10, 18, 2); // Central Park to District Judge Court
    roads.add_edge(18, 8, 1);  // District Judge Court to Court Station
    roads.add_edge(18, 19, 2); // District Judge Court to Bangladesh Bank
    roads.add_edge(8, 19, 2);  // Court Station to Bangladesh Bank

    roads.add_edge(1, 15, 7);  // North Fire Station to Airport
    roads.add_edge(1, 17, 3);  // North Fire Station to Varendra University
    roads.add_edge(17, 15, 7); // Varendra University to Airport
    roads.add_edge(17, 16, 4); // Varendra University to Bus Terminal
    roads.add_edge(17, 14, 5); // Varendra University to Binodpur Gate

    roads.add_edge(6, 13, 4);  // Shaheb Bazar to RUET
    roads.add_edge(13, 11, 1); // RUET to RU Main Gate
    roads.add_edge(11, 14, 2); // RU Main Gate to Binodpur Gate
    roads.add_edge(13, 14, 3); // RUET to Binodpur Gate
    roads.add_edge(2, 11, 2);  // RU Fire Station to RU Main Gate
    roads.add_edge(2, 13, 2);  // RU Fire Station to RUET
    roads.add_edge(2, 12, 2);  // RU Fire Station to Railway Station
    roads.add_edge(11, 12, 2); // RU Main Gate to Railway Station
    roads.add_edge(12, 14, 2); // Railway Station to Binodpur Gate

    MaxHeap<RescueRequest> requests;

    int nextOrder = 0;
    bool running = true;

    cout << "Smart Disaster & Fire Emergency Routing System\n";

    while (running) {
        cout << "\n1. Find shortest route\n"
            << "2. Add rescue request\n"
            << "3. Process highest priority request\n"
            << "4. Display road map\n"
            << "5. Show locations\n"
            << "0. Exit\n"
            << "Choose an option: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');

            cout << "Enter a number from the menu.\n";
            continue;
        }

        if (choice == 1) {
            show_locations();

            string from, to;

            cout << "Starting location: ";
            getline(cin >> ws, from);

            cout << "Destination: ";
            getline(cin >> ws, to);

            show_route(roads, from, to);
        }
        else if (choice == 2) {
            RescueRequest request;

            cout << "Caller name: ";
            getline(cin >> ws, request.caller);

            show_locations();

            cout << "Incident location: ";
            getline(cin >> ws, request.location);

            if (request.caller.empty() || find_location_id(request.location) < 0) {
                cout << "Request not added.\n";
                continue;
            }

            cout << "Priority (1 = low, 5 = critical): ";

            if (!(cin >> request.priority) ||
                request.priority < 1 || request.priority > 5) {

                cin.clear();
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');

                cout << "Priority must be a number from 1 to 5.\n";
                continue;
            }

            request.order = nextOrder++;
            requests.insert(request);

            cout << "Rescue request added to the priority queue.\n";
        }
        else if (choice == 3) {
            RescueRequest request;

            if (!requests.peek(request)) {
                cout << "There is no pending rescue requests.\n";
                continue;
            }

            requests.pop();
            dispatch_request(roads, request);
        }
        else if (choice == 4) {
            cout << "Roads are undirected.\n";
            roads.display();
        }
        else if (choice == 5) {
            show_locations();
        }
        else if (choice == 0) {
            running = false;
        }
        else {
            cout << "Please choose an option from the menu.\n";
        }
    }

    cout << "Goodbye.\n";

    return 0;
}
