#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

int main(void) {
    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Unable to open input file" << std::endl;
        return -1;
    }

    std::string order = "rvbgyo";

    std::unordered_map<char, int> counter;
    char current;
    while (input.get(current)) {
        counter[current]++;
    }

    std::string farthest = "r";
    counter['r']--;
    for (char letter : order) {
        while (counter[letter]) {
            farthest.push_back(letter);
            counter[letter]--;
        }
    }

    std::cout << farthest << std::endl;

    return 0;
}