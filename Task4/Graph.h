#pragma once
#include <vector>
#include <list>
#include <unordered_map>
#include <set>
#include <string>
#include <memory>

class Graph {
private:
    std::unordered_map<int, std::list<int>> adjacencyList;
    std::set<int> vertices;

public:
    Graph() = default;

    void addVertex(int vertex);
    void addEdge(int from, int to);
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    std::list<int> getNeighbors(int vertex) const;
    std::set<int> getVertices() const;
    std::unique_ptr<Graph> findSpanningTree() const;
    bool isConnected() const;
    size_t getVertexCount() const;
    size_t getEdgeCount() const;

private:
    size_t getEdgeCount(const Graph* graph) const;
};