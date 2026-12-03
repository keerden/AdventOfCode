#include <algorithm>
#include <iostream>
#include <unordered_set>
#include <string>
#include <utility>
#include <vector>

#include "solutions.h"


class TreeMap {
  private:
    size_t height;
    size_t width;
    std::unordered_set<Position2D> trees;

  public:
    TreeMap (const Stringlist &input) {
        height = input.size();

        if(height == 0)
            return;

        width = input.get(0).size();
        for(size_t y = 0; y < height; y++){
            for(size_t x = 0; x < width; x++){
                if(input.get(y).at(x) == '#'){
                    trees.emplace(x, y);
                }
            }
        }
    }
    size_t getHeight() {
        return height;
    }
    size_t getWidth() {
        return width;
    }

    bool isTree(int x, int y){
        Position2D pos {x, y};
        return trees.contains(pos);
    }
};





int day3_1(const Stringlist &input) {
    TreeMap trees{input};

    size_t height = trees.getHeight();
    size_t width = trees.getWidth();

    int amount = 0;

    for(size_t y = 0; y < height; y++){
        for(size_t x = 0; x < width; x++){
            if(!trees.isTree(x,y))
                continue;
            //found a tree, check for every tree at the right

            for(size_t x2 = x + 1; x2 < width; x2++){
                if(!trees.isTree(x2,y))
                    continue;
                size_t d = x2 - x;
                //check if there are trees at (x, y + d) and (x2, y + d)
                size_t y2 = y + d;

                if(trees.isTree(x,y2) && trees.isTree(x2, y2))
                    amount++;
            }
        }
    }

    return amount;
}
int day3_2(const Stringlist &input) {
     TreeMap trees{input};

    size_t height = trees.getHeight();
    size_t width = trees.getWidth();

    int amount = 0;

    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            if(!trees.isTree(x,y))
                continue;
            for(int y2 = y; y2 < height; y2++){
                for(int x2 = x + 1; x2 < width; x2++){
                    if(!trees.isTree(x2,y2))
                        continue;
                    int dx = x2 - x;
                    int dy = y2 - y;

                    if(trees.isTree(x - dy, y + dx) && trees.isTree(x2 - dy, y2 + dx))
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

