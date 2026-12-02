
#pragma once

#include <iostream>
#include <climits>

template <typename T>
class Graph {
private:
    int** adjMatrix;
    int vertices;
    int edges;

    void search_paths(int current, int destination, bool* visited,
        int* path, int length, int distance,
        int* bestPath, int& bestLength, int& bestDistance) const {

        
        if (current == destination) {

            if (distance < bestDistance) {

                bestDistance = distance;
                bestLength = length;

                for (int i = 0; i < length; i++) {
                    bestPath[i] = path[i];
                }
            }

            return;
        }

        
        if (distance >= bestDistance) return;

        
        for (int i = 0; i < vertices; i++) {

            if (adjMatrix[current][i] == -1)
                continue;

            if (visited[i])
                continue;

            int newDistance = distance + adjMatrix[current][i];

            if (newDistance >= bestDistance)
                continue;

            
            visited[i] = true;
            path[length] = i;

            search_paths(i, destination, visited, path,
                length + 1, newDistance,
                bestPath, bestLength, bestDistance);

            
            visited[i] = false;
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
