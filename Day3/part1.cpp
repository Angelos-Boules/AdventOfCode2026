#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    std::string filename = argv[1];
    if (argc != 2) {
        std::cerr << "Incorrect num of args. Format: ./Part1 [filename]" << std::endl;
        return -1;
    }
    
    std::ifstream input(filename);
    if (!input) {
        std::cerr << "Failed to open " << filename << std::endl;
        return -1;
    }

    std::vector<std::string> map;
    std::string line;
    while(std::getline(input, line)) {
        map.push_back(line);
    }

    int numSquares = 0;

    const int SIDE_LENGTH = map.size(); 
    
    for (int vt = 0; vt < SIDE_LENGTH - 1; vt++) {
        line = map[vt];
        for (int hz = 0; hz < SIDE_LENGTH - 1; hz++) {
            if (line[hz] == '#') {
                int treeSide = 1;
                int hz2 = hz + 1;
                
                while (hz2 < SIDE_LENGTH) {
                    treeSide++;
                    if (line[hz2] == '#') {
                        if (vt + treeSide - 1 >= SIDE_LENGTH || hz2 - (treeSide - 1) < 0) break;
                        char bottomRightCorner = map[vt + treeSide - 1][hz2];
                        char bottomLeftCorner = map[vt + treeSide - 1][hz2 - treeSide + 1];

                        if (bottomRightCorner == '#' && bottomLeftCorner == '#') {
                            numSquares++;
                        }
                    }
                    hz2++;
                }

            }
        }
    }

    std::cout << numSquares << std::endl;

    return 0;
}