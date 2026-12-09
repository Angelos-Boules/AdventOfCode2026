#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>

std::vector<int> getParts(const std::string&);
bool isEdge(const std::vector<int>&);

std::unordered_map<int, std::vector<int>> adjacencyList;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: ./Part1 [filename]" << std::endl;
        return -1;
    }

    std::string filename = argv[1];

    std::ifstream input(filename);
    if (!input) {
        std::cout << "Failed to open " << filename << std::endl;
        return -1;
    }
    
    std::string currLine;
    while (getline(input, currLine)) {
        std::vector<int> parts = getParts(currLine);
        for (int i = 1; i < parts.size(); i++) {
            adjacencyList[parts[0]].push_back(parts[i]);
            adjacencyList[parts[i]].push_back(parts[0]);
        }
    }

    for (auto& [node, neighbors] : adjacencyList) {
        std::sort(neighbors.begin(), neighbors.end());
        auto unique_iterator = std::unique(neighbors.begin(), neighbors.end());
        neighbors.erase(unique_iterator, neighbors.end());
    }

    for (auto iter = adjacencyList.begin(); iter != adjacencyList.end();) {
        if (iter->second.size() != 4) {
            iter = adjacencyList.erase(iter);
        } else {
            iter++;
        }
    }

    while (adjacencyList.size() > 1) {
        std::unordered_set<int> toDelete;
        for (auto& [node, neighbors] : adjacencyList) {
            // collect nodes to delete
            if (isEdge(neighbors)) {
                // add it to nodes for deletion
                toDelete.insert(node);
            }
        }

        if (toDelete.empty()) break;

        for (int node : toDelete) {
            adjacencyList.erase(node); 
        }
    }

    std::cout << "Middle node: " << adjacencyList.begin()->first << std::endl;

    return 0;
}

std::vector<int> getParts(const std::string& line) {
    std::vector<int> result{};
    std::string number;
    std::stringstream ss(line);
    while (std::getline(ss, number, '-')) {
        std::stringstream inner(number);
        std::string part;

        while (std::getline(inner, part, ',')) {
            result.push_back(std::stoi(part));
        }
    }

    return result;
}


bool isEdge(const std::vector<int>& adjacent) {
    for (int node : adjacent) {
        if (adjacencyList.find(node) == adjacencyList.end()) return true;
    }

    return false;
}