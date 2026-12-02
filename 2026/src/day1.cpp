#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "solutions.h"

bool cmpMostUsed(std::pair<int, int>& a, std::pair<int, int>& b)
{
    return a.second > b.second;
}

bool cmpLessUsed(std::pair<int, int>& a, std::pair<int, int>& b)
{
    return a.second < b.second;
}


int solution(const Stringlist &input, bool (cmp)(std::pair<int, int>& a, std::pair<int, int>& b)){
    std::map<int, int> items{};

    for(const std::string &line:input){
        int id = stoi(line);
        if(items.contains(id)){
            auto it = items.find(id);
            it->second++;
        } else {
            items.emplace(id, 1);
        }
    }

    std::vector<std::pair<int, int> > sorted;

    for (auto& it : items) {
        sorted.push_back(it);
    }

    // Sort using comparator function
    std::sort(sorted.begin(), sorted.end(), cmp);

    int result = 1;
    for(size_t i = 0; i < 3 && i < sorted.size(); i++) {
        result *= sorted[i].first;
    }

    return result;
}




int day1_1(const Stringlist &input) {
    return solution(input, cmpMostUsed);
}
int day1_2(const Stringlist &input) {
    return solution(input, cmpLessUsed);
}

void day1(int part, bool test, std::string filename) {
    Stringlist slist;
    slist.fromString(
        "57\n"
        "57\n"
        "55\n"
        "57\n"
        "76\n"
        "78\n"
        "57\n"
        "45\n"
        "43\n"
        "78\n"
        "43\n"
        "76\n"
        "43\n"
        "78\n"
        "57\n"
        "45\n"
        "57\n"
        "76\n"
        "43\n"
        "43\n"
        "76"
    );
    if (test) {
        if (part == 1) {
            runTest(day1_1(slist), 186276);
        } else {
            runTest(day1_2(slist), 193050);
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day1_1(slist) << "\n";
            } else {
                std::cout << "result: " << day1_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

