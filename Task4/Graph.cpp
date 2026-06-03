#include "Graph.h"
#include "LogManager.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <queue>

void Graph::addVertex(int vertex) {
    vertices.insert(vertex);
    if (adjacencyList.find(vertex) == adjacencyList.end()) {
        adjacencyList[vertex] = std::list<int>();
    }
}

void Graph::addEdge(int from, int to) {
    if (from == to) {
        LOG_WARNING("Self-loop ignored: " + std::to_string(from));
        return;
    }
    addVertex(from);
    addVertex(to);
    adjacencyList[from].push_back(to);
    adjacencyList[to].push_back(from);
}

bool Graph::loadFromFile(const std::string& filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        adjacencyList.clear();
        vertices.clear();

        std::string line;
        int lineNum = 0;
        while (std::getline(file, line)) {
            lineNum++;
            if (line.empty()) continue;

            std::istringstream iss(line);
            int vertex;
            iss >> vertex;
            
            if (iss.fail()) {
                throw std::runtime_error("Invalid vertex at line " + std::to_string(lineNum));
            }

            if (vertex < 0) {
                throw std::runtime_error("Negative vertex at line " + std::to_string(lineNum));
            }

            addVertex(vertex);
            
            int adjacent;
            while (iss >> adjacent) {
                if (adjacent < 0) {
                    throw std::runtime_error("Negative neighbor at line " + std::to_string(lineNum));
                }
                if (vertex != adjacent) {
                    addEdge(vertex, adjacent);
                }
            }
        }

        file.close();
        LOG_INFO("Graph loaded: " + filename + " | Vertices: " + std::to_string(vertices.size()));
        return true;
    }
    catch (const std::exception& e) {
        LOG_ERROR(std::string(e.what()));
        return false;
    }
}

bool Graph::saveToFile(const std::string& filename) const {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot create file: " + filename);
        }

        for (int vertex : vertices) {
            file << vertex;
            for (int neighbor : getNeighbors(vertex)) {
                if (neighbor > vertex) {
                    file << " " << neighbor;
                }
            }
            file << std::endl;
        }

        file.close();
        LOG_INFO("Graph saved: " + filename);
        return true;
    }
    catch (const std::exception& e) {
        LOG_ERROR(std::string(e.what()));
        return false;
    }
}

std::list<int> Graph::getNeighbors(int vertex) const {
    auto it = adjacencyList.find(vertex);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return std::list<int>();
}

std::set<int> Graph::getVertices() const {
    return vertices;
}

std::unique_ptr<Graph> Graph::findSpanningTree() const {
    try {
        if (vertices.empty()) {
            throw std::runtime_error("Graph is empty");
        }

        auto spanningTree = std::make_unique<Graph>();
        std::set<int> visited;
        std::queue<int> queue;

        int startVertex = *vertices.begin();
        visited.insert(startVertex);
        queue.push(startVertex);

        LOG_INFO("Building spanning tree from vertex: " + std::to_string(startVertex));

        while (!queue.empty()) {
            int current = queue.front();
            queue.pop();

            for (int neighbor : getNeighbors(current)) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    spanningTree->addEdge(current, neighbor);
                    queue.push(neighbor);
                    LOG_DEBUG("Added edge: " + std::to_string(current) + "-" + std::to_string(neighbor));
                }
            }
        }

        if (visited.size() != vertices.size()) {
            LOG_WARNING("Graph not connected! Spanning tree on " + 
                       std::to_string(visited.size()) + "/" + std::to_string(vertices.size()) + " vertices");
        } else {
            LOG_INFO("Spanning tree built. Vertices: " + std::to_string(visited.size()));
        }

        return spanningTree;
    }
    catch (const std::exception& e) {
        LOG_ERROR(std::string(e.what()));
        return nullptr;
    }
}

bool Graph::isConnected() const {
    if (vertices.empty()) return true;
    
    std::set<int> visited;
    std::queue<int> queue;
    int start = *vertices.begin();
    
    visited.insert(start);
    queue.push(start);
    
    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();
        
        for (int neighbor : getNeighbors(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                queue.push(neighbor);
            }
        }
    }
    
    return visited.size() == vertices.size();
}

size_t Graph::getVertexCount() const {
    return vertices.size();
}

size_t Graph::getEdgeCount() const {
    size_t count = 0;
    for (int vertex : vertices) {
        for (int neighbor : getNeighbors(vertex)) {
            if (vertex < neighbor) {
                count++;
            }
        }
    }
    return count;
}

size_t Graph::getEdgeCount(const Graph* graph) const {
    size_t count = 0;
    for (int vertex : graph->getVertices()) {
        for (int neighbor : graph->getNeighbors(vertex)) {
            if (vertex < neighbor) {
                count++;
            }
        }
    }
    return count;
}