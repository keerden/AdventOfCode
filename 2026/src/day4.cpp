#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "solutions.h"


std::string generate(int len){
    std::string result;
    for(int i = 0; i < len; i++){
        result.push_back('?');
    }
    return result;
}


bool check(const std::string &barcode, int size){
    std::string instruction = generate(size);

    for(size_t i = 0; i < barcode.length(); i++){
        char bar = barcode[i];
        if(bar == '?')
            continue;

        size_t offset = i % size;
        if(instruction[offset] == '?')
            instruction[offset] = bar;

        if(instruction[offset] != bar)
            return false;
    }
    return true;
}

int solve(const std::string &barcode){
    for(size_t i = 1; i <= barcode.length(); i++){
        if(check(barcode, i))
            return i;

    }

    return -1;
}






int day4_1(const Stringlist &input) {
    int result = 0;

    for(auto barcode : input){
        result += solve(barcode);
    }

    return result;
}
int day4_2(const Stringlist &input) {
    return 0;
}

void day4(int part, bool test, std::string filename) {
    Stringlist slist;
    slist.fromString(
        "rgbrgbrgbr\n"
        "?rv\n"
        "o??v???y\n"
        "??bg?v??\n"
        "??b?????\n"
        "???"
    );
    if (test) {
        if (part == 1) {
            runTest(day4_1(slist), 16);
        } else {
            runTest(day4_2(slist), 0);
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day4_1(slist) << "\n";
            } else {
                std::cout << "result: " << day4_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

