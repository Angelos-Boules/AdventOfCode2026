#include <iostream>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <string>

int main(void) {
    std::ifstream input("input.txt");
    std::unordered_map<int, int> dictionary;
    std::priority_queue<
        std::pair<int, int>, 
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>> //part 2 change needs greater and default vector parameter
    > heap;

    int number;
    if (input.is_open()) {
        std::string line;
        while (getline(input, line)) {
            number = stoi(line);
            dictionary[number]++;
        }
    }

    for (const auto& pair : dictionary) {
        heap.emplace(pair.second, pair.first);
    }

    int product = 1;
    for (int i = 0; i < 3; i++) {
        product *= heap.top().second;
        heap.pop();
    }

    std::cout << product << std::endl;

    return 0;
}