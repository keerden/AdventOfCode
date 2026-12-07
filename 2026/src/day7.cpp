#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
#include <utility>
#include <vector>
#include <regex>
#include <memory>

#include "solutions.h"

class Location {
  public:
    enum Type {
        ABSOLUTE,
        RELATIVE,
        BETWEEN
    };

    std::string id;
    enum Type type;
    bool resolved;
    Position2D pos;
    Position2D relative;
    std::string subA;
    std::string subB;

    Location(std::string id, enum Type type) : id{id}, type{type}, resolved{false} {}


    static std::shared_ptr<Location> fromAbsolute(std::string id, Position2D pos){
        std::shared_ptr<Location> result = std::make_shared<Location> (id, ABSOLUTE);
        result->pos = pos;
        result->resolved = true;
        return result;
    }

    static std::shared_ptr<Location> fromRelative(std::string id, Position2D relative, std::string subA){
        std::shared_ptr<Location> result = std::make_shared<Location> (id, RELATIVE);
        result->relative = relative;
        result->subA = subA;
        result->resolved = false;
        return result;
    }

    static std::shared_ptr<Location> fromBetween(std::string id,std::string subA, std::string subB){
        std::shared_ptr<Location> result = std::make_shared<Location> (id, BETWEEN);
        result->subA = subA;
        result->subB = subB;
        result->resolved = false;
        return result;
    }

    void resolve(Position2D pos){
        this->pos = pos;
        resolved = true;
    }

};


void parse(const std::string &line, std::unordered_map<std::string, std::shared_ptr<Location>> &locationMap){
    std::regex absolute{"^(\\S+) is at (\\d+),(\\d+)$"};
    std::regex relative{"^(\\S+) is ([\\+\\-]\\d+),([\\+\\-]\\d+) from (\\S+)$"};
    std::regex between{"^(\\S+) is between (\\S+) and (\\S+)$"};

    std::smatch m;

    if(std::regex_search (line,m,absolute)){
        locationMap[m[1]] = Location::fromAbsolute(m[1], Position2D(stoi(m[2]), stoi(m[3])));
        return;
    }

    if(std::regex_search (line,m,relative)){
        locationMap[m[1]] = Location::fromRelative(m[1], Position2D(stoi(m[2]), stoi(m[3])), m[4]);
        return;
    }

    if(std::regex_search (line,m,between)){
        locationMap[m[1]] = Location::fromBetween(m[1], m[2], m[3]);
        return;
    }


}

std::string solve(std::string point, const Stringlist &input){
    std::unordered_map<std::string, std::shared_ptr<Location>> locationMap;

    for(auto &line : input){
        parse(line, locationMap);
    }
    std::stack<std::shared_ptr<Location>> resolveStack;

    std::shared_ptr<Location> locationToFind = locationMap.at(point);

    resolveStack.push(locationToFind);

    while(!resolveStack.empty()){
        std::shared_ptr<Location> top = resolveStack.top();

        if(top->resolved){
            resolveStack.pop();
            continue;
        }

        std::shared_ptr<Location> locSubA;
        std::shared_ptr<Location> locSubB;

        switch(top->type){
            case Location::Type::RELATIVE:
                locSubA = locationMap.at(top->subA);
                if(locSubA->resolved){
                    top->resolve(locSubA->pos + top->relative);
                    resolveStack.pop();
                } else {
                    resolveStack.push(locSubA);
                }
                break;
            case Location::Type::BETWEEN:
                locSubA = locationMap.at(top->subA);
                locSubB = locationMap.at(top->subB);
                if(locSubA->resolved && locSubB->resolved){
                    Position2D diff = locSubB->pos - locSubA->pos;
                    diff.x /= 2;
                    diff.y /= 2;

                    Position2D between = locSubA->pos + diff;
                    top->resolve(between);
                    resolveStack.pop();
                } else {
                    if(!locSubA->resolved){
                        resolveStack.push(locSubA);
                    }
                    if(!locSubB->resolved){
                        resolveStack.push(locSubB);
                    }
                }
                break;

            case Location::Type::ABSOLUTE:  //should not happen since already resolved
                break;

        }


    }

    return std::to_string(locationToFind->pos.x) + "," + std::to_string(locationToFind->pos.y);
}

std::string day7_1(const Stringlist &input) {
    return solve("SHOVEL", input);
}
std::string day7_2(const Stringlist &input) {
    return solve("X", input);
}

void day7(int part, bool test, std::string filename) {
    Stringlist slist;
    if (test) {
        slist.fromString(
            "A is at 10606,13707\n"
            "B is +17,-161 from A\n"
            "C is -91,+60 from D\n"
            "E is at 10379,13888\n"
            "G is +0,-0 from H\n"
            "SHOVEL is between F and C\n"
            "F is at 9960,13817\n"
            "D is between E and B"
        );
        if (part == 1) {
            runTest(day7_1(slist), "10185,13797");
        } else {
            runTest(day7_2(slist), "");
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day7_1(slist) << "\n";
            } else {
                std::cout << "result: " << day7_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

