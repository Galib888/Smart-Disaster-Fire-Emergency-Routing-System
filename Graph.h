
#pragma once

#include <iostream>
#include <climits>

template <typename T>
class Graph {
private:
    int** adjMatrix;
    int vertices;
    int edges;

    void search_paths(int current, int destination, bool* visited, int* currentPath,
        int currentLength, int currentDistance, int* bestPath,
        int& bestLength, int& bestDistance) const {

        if (current == destination) {
            if (currentDistance < bestDistance) {
                bestDistance = currentDistance;
                bestLength = currentLength;

                for (int i = 0; i < currentLength; ++i) {
                    bestPath[i] = currentPath[i];
                }
            }
            return;
        }

        if (currentDistance >= bestDistance) return;

        for (int neighbor = 0; neighbor < vertices; ++neighbor) {

            int distance = adjMatrix[current][neighbor];

            
            if (distance == -1) continue;

            
            if (visited[neighbor]) continue;

            
            if (currentDistance > INT_MAX - distance) continue;

            int nextDistance = currentDistance + distance;

            
            if (nextDistance >= bestDistance) continue;

            visited[neighbor] = true;
            currentPath[currentLength] = neighbor;

            search_paths(neighbor, destination, visited, currentPath,
                currentLength + 1, nextDistance, bestPath,
                bestLength, bestDistance);

            
            visited[neighbor] = false;
        }
    }

public:
    Graph(int vertexCount)
        : adjMatrix(nullptr),
        vertices(vertexCount > 0 ? vertexCount : 0),
        edges(0) {

        if (vertices > 0) {
            adjMatrix = new int* [vertices];

            for (int i = 0; i < vertices; ++i) {
                adjMatrix[i] = new int[vertices];

                for (int j = 0; j < vertices; ++j) {
                    adjMatrix[i][j] = -1;
                }
            }
        }
    }

    int vertex_count() const {
        return vertices;
    }

    int edge_count() const {
        return edges;
    }

    bool add_edge(int source, int destination, int distance = 1) {
        if (source < 0 || source >= vertices ||
            destination < 0 || destination >= vertices ||
            distance < 0)
            return false;

        if (has_edge(source, destination)) return false;

        adjMatrix[source][destination] = distance;
        adjMatrix[destination][source] = distance;

        ++edges;
        return true;
    }

    bool has_edge(int source, int destination) const {
        if (source < 0 || source >= vertices ||
            destination < 0 || destination >= vertices)
            return false;

        return adjMatrix[source][destination] != -1;
    }

    // Brute-force search
    bool brute_force_shortest_path(int source, int destination, int* path,
        int& pathLength, int& totalDistance) const {

        pathLength = 0;
        totalDistance = 0;

        if (path == nullptr ||
            source < 0 || source >= vertices ||
            destination < 0 || destination >= vertices)
            return false;

        bool* visited = new bool[vertices]();
        int* currentPath = new int[vertices];
        int* bestPath = new int[vertices];

        int bestLength = 0;
        int bestDistance = INT_MAX;

        visited[source] = true;
        currentPath[0] = source;

        search_paths(source, destination, visited, currentPath, 1, 0,
            bestPath, bestLength, bestDistance);

        bool found = bestLength > 0;

        if (found) {
            pathLength = bestLength;
            totalDistance = bestDistance;

            for (int i = 0; i < bestLength; ++i) {
                path[i] = bestPath[i];
            }
        }

        delete[] visited;
        delete[] currentPath;
        delete[] bestPath;

        return found;
    }

    ~Graph() {
        for (int i = 0; i < vertices; ++i) {
            delete[] adjMatrix[i];
        }

        delete[] adjMatrix;
    }
};
