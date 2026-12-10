#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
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
    
    // populate
    std::string currLine;
    while (getline(input, currLine)) {
        std::vector<int> parts = getParts(currLine);
        for (int i = 1; i < parts.size(); i++) {
            adjacencyList[parts[0]].push_back(parts[i]);
            adjacencyList[parts[i]].push_back(parts[0]);
        }
    }

    // remove duplicates
    for (auto& [node, neighbors] : adjacencyList) {
        std::sort(neighbors.begin(), neighbors.end());
        auto unique_iterator = std::unique(neighbors.begin(), neighbors.end());
        neighbors.erase(unique_iterator, neighbors.end());
    }

    std::queue<int> notVisited;
    std::unordered_map<int, int> distances;
    
    // all boundary nodes
    for (const auto& [node, neighbors] : adjacencyList) {
        if (neighbors.size() < 4) {
            notVisited.push(node);
            distances[node] = 0;
        }
    }

    // visit nodes
    while (notVisited.size()) {
        int currNode = notVisited.front();
        notVisited.pop();

        std::vector<int> neighbors = adjacencyList.find(currNode)->second;
        for (int neighbor : neighbors) {
            if (distances.find(neighbor) == distances.end()) {
                distances[neighbor] = distances[currNode]+1;
                notVisited.push(neighbor);
            }
        }
    }

    // find farthest from edge
    int max = -1;
    int node = -1;
    for (const auto& pair : distances) {
        if (pair.second > max) {
            max = pair.second;
            node = pair.first;
        }
    }


    std::cout << "Middle node: " << node << std::endl;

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