#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "solutions.h"



int day2_1(const Stringlist &input) {
    std::string waypoints = "roygbv";
    int n = waypoints.length();
    std::unordered_map<char, int> colorCodes = {};
    for(int i = 0; i < n; i++) {
        colorCodes.emplace(waypoints.at(i), i);
    }

    std::string program = input.get(0);

    int prev = 0;
    int total = 0;
    for(char wp : program){
        auto code = colorCodes.find(wp);
        if(code == colorCodes.end()){
            return -1;
        }
        int current = code->second;

        int distance = ((current - prev + (n - 1)) % n) + 1;
        prev = current;
        total += distance;
    }
    return total;

}
int day2_2(const Stringlist &input) {
    return 0;
}

void day2(int part, bool test, std::string filename) {
    Stringlist slist;

    if (test) {
        if (part == 1) {
            slist.fromString("roygbv");
            runTest(day2_1(slist), 11);

            slist.fromString("vbgyor");
            runTest(day2_1(slist), 30);

            slist.fromString("vvvvvv");
            runTest(day2_1(slist), 35);
        } else {
            runTest(day2_2(slist), 193050);
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day2_1(slist) << "\n";
            } else {
                std::cout << "result: " << day2_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

