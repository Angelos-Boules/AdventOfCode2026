#include <iostream>
#include <fstream>

enum Distance : char { o = 1, y, g, b, v, r };

int getDistance(char);

int main(void) {
    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Unable to open input file" << std::endl;
        return -1;
    }

    char current = 'r';

    int totalDistance = 0;
    char target;
    while (input.get(target)) {
        int increment = getDistance(target) - getDistance(current);
        if (increment < 0) {
            increment += 6;
        } else if (increment == 0) {
            increment = 6;
        }

        current = target;
        totalDistance += increment;
    }

    std::cout << totalDistance << std::endl;

    return 0;
}

int getDistance(char c) {
    switch (c) {
        case 'o': return o;
        case 'y': return y;
        case 'g': return g;
        case 'b': return b;
        case 'v': return v;
        case 'r': return r;
        default:  return 0;
    }
}