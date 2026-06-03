#include "Graph.h"
#include "LogManager.h"
#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <iomanip>

void printMenu() {
    std::cout << "\n";
    std::cout << "+======================================+\n";
    std::cout << "|     GRAPH SPANNING TREE BUILDER       |\n";
    std::cout << "+======================================+\n";
    std::cout << "| 1. Load graph from file               |\n";
    std::cout << "| 2. Display graph information          |\n";
    std::cout << "| 3. Find spanning tree (BFS)           |\n";
    std::cout << "| 4. Save spanning tree to file         |\n";
    std::cout << "| 5. Save original graph to file        |\n";
    std::cout << "| 6. Show application logs              |\n";
    std::cout << "| 0. Exit                               |\n";
    std::cout << "+======================================+\n";
    std::cout << "Choice: ";
}

void displayGraphInfo(const Graph& graph) {
    std::cout << "\n+========== GRAPH INFORMATION ==========+\n";
    std::cout << "| Vertices: " << std::setw(35) << graph.getVertexCount() << " |\n";
    std::cout << "| Edges: " << std::setw(38) << graph.getEdgeCount() << " |\n";
    std::cout << "| Connected: " << std::setw(34) << (graph.isConnected() ? "Yes" : "No") << " |\n";
    std::cout << "+=======================================+\n";
    
    std::cout << "\nAdjacency List:\n";
    for (int vertex : graph.getVertices()) {
        std::cout << "  " << vertex << " -> ";
        bool first = true;
        for (int neighbor : graph.getNeighbors(vertex)) {
            if (vertex < neighbor || first) {
                std::cout << neighbor << " ";
                first = false;
            }
        }
        std::cout << std::endl;
    }
}

void displaySpanningTreeInfo(const Graph& tree) {
    std::cout << "\n+========== SPANNING TREE ==========+\n";
    std::cout << "| Vertices: " << std::setw(35) << tree.getVertexCount() << " |\n";
    std::cout << "| Edges: " << std::setw(38) << tree.getEdgeCount() << " |\n";
    std::cout << "+====================================+\n";
    
    std::cout << "\nSpanning Tree Edges:\n";
    for (int vertex : tree.getVertices()) {
        for (int neighbor : tree.getNeighbors(vertex)) {
            if (vertex < neighbor) {
                std::cout << "  " << vertex << " --- " << neighbor << std::endl;
            }
        }
    }
}

void showLogs() {
    std::ifstream logFile("application.log");
    if (!logFile.is_open()) {
        std::cout << "\n[!] No log file found.\n";
        return;
    }
    
    std::cout << "\n+========== APPLICATION LOGS ==========+\n";
    std::string line;
    int lineCount = 0;
    while (std::getline(logFile, line) && lineCount < 50) {
        std::cout << line << std::endl;
        lineCount++;
    }
    logFile.close();
    
    if (lineCount == 0) {
        std::cout << "  No logs yet\n";
    } else if (lineCount >= 50) {
        std::cout << "\n  ... (only last 50 lines shown) ...\n";
    }
    std::cout << "+======================================+\n";
}

int main() {
    try {
        LogManager::getInstance();
        LOG_INFO("=== Application Started ===");
        
        Graph graph;
        std::unique_ptr<Graph> spanningTree;
        std::string filename;
        int choice;
        
        std::cout << "\n";
        std::cout << "  +======================================+\n";
        std::cout << "  |     WELCOME TO GRAPH SPANNING TREE   |\n";
        std::cout << "  |               BUILDER                |\n";
        std::cout << "  +======================================+\n";
        
        do {
            printMenu();
            std::cin >> choice;
            
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "\n[!] Invalid input. Please enter a number.\n";
                continue;
            }
            
            switch (choice) {
                case 1: {
                    std::cout << "\nEnter filename (e.g., graph.txt): ";
                    std::cin >> filename;
                    
                    if (graph.loadFromFile(filename)) {
                        std::cout << "\n[OK] Graph loaded successfully!\n";
                        LOG_INFO("User loaded graph: " + filename);
                        displayGraphInfo(graph);
                    } else {
                        std::cout << "\n[FAIL] Failed to load graph. Check file format.\n";
                        LOG_ERROR("Failed to load graph: " + filename);
                    }
                    break;
                }
                
                case 2: {
                    if (graph.getVertexCount() > 0) {
                        displayGraphInfo(graph);
                    } else {
                        std::cout << "\n[!] No graph loaded. Please load a graph first (option 1).\n";
                    }
                    break;
                }
                
                case 3: {
                    if (graph.getVertexCount() > 0) {
                        std::cout << "\n[*] Building spanning tree using BFS algorithm...\n";
                        spanningTree = graph.findSpanningTree();
                        
                        if (spanningTree) {
                            std::cout << "[OK] Spanning tree found!\n";
                            LOG_INFO("Spanning tree constructed");
                            displaySpanningTreeInfo(*spanningTree);
                            
                            if (!graph.isConnected()) {
                                std::cout << "\n[!] Warning: Graph is not connected!\n";
                                std::cout << "    Spanning tree built only on the connected component.\n";
                                LOG_WARNING("Graph is not connected - partial spanning tree");
                            }
                        } else {
                            std::cout << "\n[FAIL] Failed to find spanning tree.\n";
                            LOG_ERROR("Failed to construct spanning tree");
                        }
                    } else {
                        std::cout << "\n[!] No graph loaded. Please load a graph first (option 1).\n";
                    }
                    break;
                }
                
                case 4: {
                    if (spanningTree) {
                        std::cout << "\nEnter filename to save spanning tree: ";
                        std::cin >> filename;
                        
                        if (spanningTree->saveToFile(filename)) {
                            std::cout << "[OK] Spanning tree saved to '" << filename << "'\n";
                            LOG_INFO("Spanning tree saved to: " + filename);
                        } else {
                            std::cout << "\n[FAIL] Failed to save spanning tree.\n";
                            LOG_ERROR("Failed to save spanning tree");
                        }
                    } else {
                        std::cout << "\n[!] No spanning tree found. Please find spanning tree first (option 3).\n";
                    }
                    break;
                }
                
                case 5: {
                    if (graph.getVertexCount() > 0) {
                        std::cout << "\nEnter filename to save graph: ";
                        std::cin >> filename;
                        
                        if (graph.saveToFile(filename)) {
                            std::cout << "[OK] Graph saved to '" << filename << "'\n";
                            LOG_INFO("Graph saved to: " + filename);
                        } else {
                            std::cout << "\n[FAIL] Failed to save graph.\n";
                            LOG_ERROR("Failed to save graph");
                        }
                    } else {
                        std::cout << "\n[!] No graph loaded.\n";
                    }
                    break;
                }
                
                case 6: {
                    showLogs();
                    break;
                }
                
                case 0: {
                    std::cout << "\n[OK] Thank you for using Graph Spanning Tree Builder!\n";
                    LOG_INFO("=== Application Closed ===");
                    break;
                }
                
                default: {
                    std::cout << "\n[!] Invalid choice. Please enter 0-6.\n";
                    break;
                }
            }
            
        } while (choice != 0);
        
    } catch (const std::exception& e) {
        std::cerr << "\n[FATAL] Error: " << e.what() << std::endl;
        LOG_ERROR(std::string("Fatal error: ") + e.what());
        return 1;
    }
    
    return 0;
}
