#pragma once

#include <iostream>
#include <limits>

template <typename T>
class Graph;

template <typename T>
class GraphNode {
private:
    T vertex;
    int distance;
    GraphNode<T>* next;

public:
    GraphNode(T vertex, int distance) : vertex(vertex), distance(distance), next(nullptr) {}
    friend class Graph<T>;
};

template <typename T>
class Graph {
private:
    GraphNode<T>** adjList;
    int vertices;
    int edges;

    void search_paths(int current, int destination, bool* visited, int* currentPath,
                      int currentLength, int currentDistance, int* bestPath,
                      int& bestLength, int& bestDistance) const {
        if (current == destination) {
            if (currentDistance < bestDistance) {
                bestDistance = currentDistance;
                bestLength = currentLength;
                for (int i = 0; i < currentLength; ++i) bestPath[i] = currentPath[i];
            }
            return;
        }

        if (currentDistance >= bestDistance) return;

        for (GraphNode<T>* edge = adjList[current]; edge != nullptr; edge = edge->next) {
            int neighbor = static_cast<int>(edge->vertex);
            if (visited[neighbor]) continue;

            const int maxDistance = (std::numeric_limits<int>::max)();
            if (currentDistance > maxDistance - edge->distance) continue;

            int nextDistance = currentDistance + edge->distance;
            if (nextDistance >= bestDistance) continue;

            visited[neighbor] = true;
            currentPath[currentLength] = neighbor;
            search_paths(neighbor, destination, visited, currentPath, currentLength + 1,
                         nextDistance, bestPath, bestLength, bestDistance);
            visited[neighbor] = false;
        }
    }

public:
    explicit Graph(int vertexCount) : adjList(nullptr), vertices(vertexCount > 0 ? vertexCount : 0), edges(0) {
        adjList = new GraphNode<T>*[vertices]();
    }

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    int vertex_count() const { return vertices; }
    int edge_count() const { return edges; }

    bool add_edge(int source, int destination, int distance = 1) {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices || distance < 0)
            return false;

        if (has_edge(source, destination)) return false;

        GraphNode<T>* forward = new GraphNode<T>(static_cast<T>(destination), distance);
        forward->next = adjList[source];
        adjList[source] = forward;

        GraphNode<T>* backward = new GraphNode<T>(static_cast<T>(source), distance);
        backward->next = adjList[destination];
        adjList[destination] = backward;
        ++edges;
        return true;
    }

    bool has_edge(int source, int destination) const {
        if (source < 0 || source >= vertices || destination < 0 || destination >= vertices) return false;
        for (GraphNode<T>* current = adjList[source]; current != nullptr; current = current->next)
            if (current->vertex == static_cast<T>(destination)) return true;
        return false;
    }

    int adjacent_count(int source) const {
        if (source < 0 || source >= vertices) return 0;
        int count = 0;
        for (GraphNode<T>* current = adjList[source]; current != nullptr; current = current->next)
            ++count;
        return count;
    }

    bool adjacent_at(int source, int index, int& destination, int& distance) const {
        if (source < 0 || source >= vertices || index < 0) return false;
        GraphNode<T>* current = adjList[source];
        for (int i = 0; current != nullptr; ++i, current = current->next) {
            if (i == index) {
                destination = static_cast<int>(current->vertex);
                distance = current->distance;
                return true;
            }
        }
        return false;
    }

    void display() const {
        for (int i = 0; i < vertices; ++i) {
            std::cout << i << " -> ";
            for (GraphNode<T>* current = adjList[i]; current != nullptr; current = current->next)
                std::cout << current->vertex << " (" << current->distance << ") ";
            std::cout << '\n';
        }
    }

    // Brute-force search of every simple path. The caller provides vertex_count() path entries.
    bool brute_force_shortest_path(int source, int destination, int* path,
                                   int& pathLength, int& totalDistance) const {
        pathLength = 0;
        totalDistance = 0;
        if (path == nullptr || source < 0 || source >= vertices || destination < 0 || destination >= vertices)
            return false;

        bool* visited = new bool[vertices]();
        int* currentPath = new int[vertices];
        int* bestPath = new int[vertices];
        int bestLength = 0;
        int bestDistance = (std::numeric_limits<int>::max)();

        visited[source] = true;
        currentPath[0] = source;
        search_paths(source, destination, visited, currentPath, 1, 0,
                     bestPath, bestLength, bestDistance);

        bool found = bestLength > 0;
        if (found) {
            pathLength = bestLength;
            totalDistance = bestDistance;
            for (int i = 0; i < bestLength; ++i) path[i] = bestPath[i];
        }

        delete[] visited;
        delete[] currentPath;
        delete[] bestPath;
        return found;
    }

    ~Graph() {
        for (int i = 0; i < vertices; ++i) {
            GraphNode<T>* current = adjList[i];
            while (current != nullptr) {
                GraphNode<T>* next = current->next;
                delete current;
                current = next;
            }
        }
        delete[] adjList;
    }
};
