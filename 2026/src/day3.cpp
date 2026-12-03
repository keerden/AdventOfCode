#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "solutions.h"



int day3_1(const Stringlist &input) {
    size_t height = input.size();
    size_t width = input.get(0).size();

    int amount = 0;

    for(size_t y = 0; y < height; y++){
        for(size_t x = 0; x < width; x++){
            if(input.get(y).at(x) != '#')
                continue;
            //found a tree, check for every tree at the right

            for(size_t x2 = x + 1; x2 < width; x2++){
                if(input.get(y).at(x2) != '#')
                    continue;
                size_t d = x2 - x;
                //check if there are trees at (x, y + d) and (x2, y + d)
                size_t y2 = y + d;
                if(y2 >= height)
                    continue;

                if(input.get(y2).at(x) == '#' && input.get(y2).at(x2) == '#')
                    amount++;
            }
        }
    }

    return amount;
}
int day3_2(const Stringlist &input) {
    size_t height = input.size();
    size_t width = input.get(0).size();

    int amount = 0;

    for(size_t y = 0; y < height; y++){
        for(size_t x = 0; x < width; x++){
            if(input.get(y).at(x) != '#')
                continue;
            //found a tree, check for every tree at the right
            for(size_t y2 = y; y2 < height; y2++){
                for(size_t x2 = x + 1; x2 < width; x2++){
                    if(input.get(y).at(x2) != '#')
                        continue;
                    size_t dy = y2 - y;
                    size_t dx = x2 - x;
                    //check if there are trees at (x, y + d) and (x2, y + d)
                    size_t y2 = y + d;
                    if(y2 >= height)
                        continue;

                    if(input.get(y2).at(x) == '#' && input.get(y2).at(x2) == '#')
                        amount++;
                }
            }
        }
    }

    return amount;
}

void day3(int part, bool test, std::string filename) {
    Stringlist slist;

    if (test) {
        if (part == 1) {
            slist.fromString(
                "#...#\n"
                ".....\n"
                ".....\n"
                ".....\n"
                "#...#");
            runTest(day3_1(slist), 1);

            slist.fromString(
                ".#..#\n"
                ".....\n"
                ".....\n"
                ".#..#\n"
                ".....");
            runTest(day3_1(slist), 1);

            slist.fromString(
                "#...#\n"
                ".....\n"
                ".....\n"
                ".....\n"
                "#...#");
            runTest(day3_1(slist), 1);

            slist.fromString(
                "#.###\n"
                ".##.#\n"
                "##.##\n"
                ".#.#.\n"
                ".##.#");
            runTest(day3_1(slist), 1);

            slist.fromString(
                "#..#\n"
                ".##.\n"
                ".##.\n"
                "#..#");
            runTest(day3_1(slist), 2);

            slist.fromString(
                "#...#\n"
                ".....\n"
                "..#.#\n"
                ".....\n"
                "#.#.#");
            runTest(day3_1(slist), 2);

            slist.fromString(
                "#...#..\n"
                ".......\n"
                "..#...#\n"
                ".......\n"
                "#...#..\n"
                ".......\n"
                "..#...#");
            runTest(day3_1(slist), 2);

            slist.fromString(
                ".##..\n"
                ".##.#\n"
                ".....\n"
                "#.##.\n"
                "..##.");
            runTest(day3_1(slist), 2);

            slist.fromString(
                "#.#.#\n"
                ".....\n"
                "#.#.#\n"
                ".....\n"
                "#.#.#");
            runTest(day3_1(slist), 5);

            slist.fromString(
                "#####\n"
                "#####\n"
                "#####\n"
                "#####\n"
                "#####");
            runTest(day3_1(slist), 30);

        } else {
            slist.fromString(
                "#...#\n"
                ".....\n"
                ".....\n"
                ".....\n"
                "#...#");
            runTest(day3_2(slist), 1);

            slist.fromString(
                ".#...\n"
                "....#\n"
                ".....\n"
                "#....\n"
                "...#.");
            runTest(day3_2(slist), 1);

            slist.fromString(
                "..#..\n"
                ".....\n"
                "#...#\n"
                ".....\n"
                "..#..");
            runTest(day3_2(slist), 1);

            slist.fromString(
                "....#..\n"
                ".......\n"
                "#......\n"
                ".......\n"
                "......#\n"
                ".......\n"
                "..#....");
            runTest(day3_2(slist), 1);

            slist.fromString(
                "#..#..#\n"
                ".......\n"
                ".......\n"
                "#..#..#\n"
                ".......\n"
                ".......\n"
                "#..#..#");
            runTest(day3_2(slist), 6);

            slist.fromString(
                "..#....\n"
                "....#..\n"
                ".#....#\n"
                "...#...\n"
                "#....#.\n"
                "..#....\n"
                "....#..");
            runTest(day3_2(slist), 6);

            slist.fromString(
                "#.###\n"
                ".##.#\n"
                "##.##\n"
                ".#.#.\n"
                ".##.#");
            runTest(day3_2(slist), 5);

            slist.fromString(
                "#######\n"
                "#######\n"
                "#######\n"
                "#######\n"
                "#######\n"
                "#######\n"
                "#######");
            runTest(day3_2(slist), 196);
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day3_1(slist) << "\n";
            } else {
                std::cout << "result: " << day3_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

