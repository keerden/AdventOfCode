#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <utility>
#include <vector>
#include <unordered_set>
#include <memory>

#include "solutions.h"

class Light {
  public:
    int id;
    Position2D pos;
    std::unordered_set<std::shared_ptr<Light>> adjacent;

    Light(int id) : id{id} {
        pos.x = -1;
        pos.y = -1;
    }
};


std::shared_ptr<Light> findOrAddLight(int id, std::unordered_map<int, std::shared_ptr<Light>> &lights){
    auto it = lights.find(id);

    std::shared_ptr<Light> result;
    if(it == lights.end()){
        result = std::make_shared<Light>(id);
        lights[id] = result;
    } else {
        result = it->second;
    }
    return result;
}

void parse(const std::string line, std::unordered_map<int, std::shared_ptr<Light>> &lights){
    std::stringstream buff{line};

    std::string token;
    getline(buff, token, '-');

    int currentId = std::stoi(token);

    std::shared_ptr<Light> currentLight = findOrAddLight(currentId, lights);

    while(getline(buff, token, ',')) {
        int adjacentId = std::stoi(token);
        auto adjLight = findOrAddLight(adjacentId, lights);

        currentLight->adjacent.insert(adjLight);
        adjLight->adjacent.insert(currentLight);
    }
}

std::shared_ptr<Light> findCorner(std::unordered_map<int, std::shared_ptr<Light>> &lights){
    for(auto &light : lights){
        if(light.second->adjacent.size() == 2){
            return light.second;
        }
    }
    return NULL;
}

void setPos(int x, int y, std::unordered_map<Position2D, std::shared_ptr<Light>> &posMap, const std::shared_ptr<Light> &light){
    light->pos.x = x;
    light->pos.y = y;
    posMap.emplace(light->pos, light);
}


Position2D fillPosMap (std::unordered_map<Position2D, std::shared_ptr<Light>> &posMap, std::unordered_map<int, std::shared_ptr<Light>> &lights) {
    std::shared_ptr<Light> start = findCorner(lights);

    setPos(0,0,posMap, start);

    auto it = start->adjacent.begin();
    setPos(0,1,posMap, *it);
    it++;
    std::shared_ptr<Light> current = *it;

    int x = 1;
    int y = 0;

    int width = 1;
    int height = 1;

    setPos(x,y,posMap, current);
    bool isCorner;
    //find first line
    do {
        std::shared_ptr<Light> next;
        isCorner = current->adjacent.size() == 2;

        for(auto adj : current->adjacent){

            if(adj->pos.x != -1)
                continue;
            if(adj->adjacent.size() == 4){
                setPos(x,y + 1,posMap, adj);
            } else {
                    if(isCorner){
                        setPos(x,y + 1,posMap, adj);
                    } else {
                        setPos(x + 1,y,posMap, adj);
                        next = adj;
                    }
            }
        }
        x++;
        width++;
        current = next;
    } while(!isCorner);

    //find other rows
    bool lastLine = false;

    x = 0;
    y = 1;

    do {
        for(x = 0; x < width; x++){
            std::shared_ptr<Light> current = posMap.at(Position2D(x,y));
            if(current->adjacent.size() == 2){
                lastLine = true;
                break;
            }


            for(auto &adj : current->adjacent){
                if(adj->pos.x != -1)
                    continue;
              
                setPos(x,y + 1,posMap, adj);
            }
        }
        y++;
    } while (!lastLine);

    height = y;
    return Position2D(width, height);
}




int day6_1(const Stringlist &input) {
    std::unordered_map<int, std::shared_ptr<Light>> lights;

    for(const std::string &line : input){
        parse(line, lights);
    }

    std::unordered_map<Position2D, std::shared_ptr<Light>> posMap;
    Position2D size = fillPosMap(posMap, lights);

    int middleX = (size.x + 1) / 2 - 1;
    int middleY = (size.y + 1) / 2 - 1;
   
    return posMap.at(Position2D(middleX, middleY))->id;
}
std::string day6_2(const Stringlist &input, Position2D pos1, Position2D pos2,Position2D pos3, int findId) {
    std::unordered_map<int, std::shared_ptr<Light>> lights;

    for(const std::string &line : input){
        parse(line, lights);
    }

    std::unordered_map<Position2D, std::shared_ptr<Light>> posMap;
    fillPosMap(posMap, lights);

    Position2D mapPos1 = lights.at(1)->pos;
    Position2D mapPos2 = lights.at(2)->pos;
    Position2D mapPos3 = lights.at(3)->pos;

    bool transpose = false;
    bool flipX = false;
    bool flipY = false;

std::cout << mapPos1 << mapPos2 << mapPos3 << "\n";


    Position2D delta = pos2 - pos1;
    Position2D deltaMap = mapPos2 - mapPos1;

std::cout << "delta: " << delta << " dm " << deltaMap << "\n";

    if(
        std::abs(delta.x) != std::abs(deltaMap.x)
        || std::abs(delta.y) != std::abs(deltaMap.y)
    ){
        transpose = true;
        deltaMap = deltaMap.transpose();
    }

    flipX = delta.x != deltaMap.x;
    flipY = delta.y != deltaMap.y;


std::cout << "t: " << transpose <<" flipX: " << flipX << " flipY " << flipY << "\n";

    Position2D offsetPos = transpose ? mapPos1.transpose() : mapPos1;
    Position2D offset;

    offset.x = pos1.x - (flipX ? -offsetPos.x : offsetPos.x);
    offset.y = pos1.y - (flipY ? -offsetPos.y : offsetPos.y);

    Position2D findPos = lights.at(findId)->pos; 
    if(transpose)
        findPos = findPos.transpose();

    if(flipX)
        findPos.x = -findPos.x;

    if(flipY)
        findPos.y = -findPos.y;

    Position2D resultPos = findPos + offset;


    return std::to_string(resultPos.x) + "," + std::to_string(resultPos.y);
}

void day6(int part, bool test, std::string filename) {
    Stringlist slist;
    if (test) {
        slist.fromString(
            "7-8\n"
            "6-9,8\n"
            "1-4,6\n"
            "5-7,6,2\n"
            "9-2,4\n"
            "3-1\n"
            "8-3"
        );
        if (part == 1) {
            runTest(day6_1(slist), 6);
        } else {
            runTest(day6_2(slist, Position2D(11,20), Position2D(10,22), Position2D(12,20), 7), "12,22");
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day6_1(slist) << "\n";
            } else {
                std::cout << "result: " << day6_2(slist, Position2D(47,30), Position2D(29,59), Position2D(56,35), 2026) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

