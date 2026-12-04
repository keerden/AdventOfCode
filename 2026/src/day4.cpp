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

int solve(const std::string &barcode, int minlen = 1){
    for(size_t i = minlen; i <= barcode.length(); i++){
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
    int max = 0;
    std::string total{};

    for(auto barcode : input){
        max = std::max(max, solve(barcode));
        total.append(barcode);
    }

    return solve(total, max);
}

void day4(int part, bool test, std::string filename) {
    Stringlist slist;
    if (test) {
        if (part == 1) {
            slist.fromString(
                "rgbrgbrgbr\n"
                "?rv\n"
                "o??v???y\n"
                "??bg?v??\n"
                "??b?????\n"
                "???"
            );
            runTest(day4_1(slist), 16);
        } else {
            slist.fromString(
                "rro??\n"
                "?g\n"
                "?g???\n"
                "??r?????\n"
                "??g?\n"
                "??\n"
                "yy?v?o\n"
                "???v\n"
                "b?g??\n"
                "?y??v?or\n"
                "????r?o\n"
                "??\n"
                "?????\n"
                "?r??v?r"
            );
            runTest(day4_2(slist), 16);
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

