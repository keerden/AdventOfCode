#include <algorithm>
#include <iostream>
#include <unordered_set>
#include <string>
#include <sstream>
#include <utility>
#include <vector>
#include <regex>
#include <memory>

#include "solutions.h"

class Button {
  public:
    virtual int press(int input) = 0;
};


class DigitButton : public Button {
  private:
    int digit;
  public:


    DigitButton(int digit): digit{digit} {};

    int press(int input){
        return input * 10 + digit;
    }
};

class MultiplyButton : public Button {
  private:
    int mul;
  public:


    MultiplyButton(int mul): mul{mul} {};

    int press(int input){
        return input * mul;
    }
};

class DivideButton : public Button {
  private:
    int div;
  public:


    DivideButton(int div): div{div} {};

    int press(int input){
        return input / div;
    }
};

class ReplaceButton : public Button {
  private:
    char a;
    char b;
  public:


    ReplaceButton(char a, char b): a{a}, b{b} {};

    int press(int input){
        std::string buff = std::to_string(input);

        std::replace(buff.begin(), buff.end(), a, b);

        return stoi(buff);
    }
};

class OctButton : public Button {
  public:
    int press(int input){
        std::stringstream buff;
        buff << std::oct << input;

        int out;

        buff >> std::dec >> out;

        return out;
    }
};

class BackspaceButton : public Button {
  public:
    int press(int input){
        return input / 10;
    }
};

std::vector<std::unique_ptr<Button>> getButtons (std::string input) {
    std::vector<std::unique_ptr<Button>> result{};
    std::stringstream stream(input);
    std::string token;

    std::regex digitBtn("^\\[(\\d)\\]$");
    std::regex mulBtn("^\\[\\*(\\d+)\\]$");
    std::regex divBtn("^\\[\\/(\\d+)\\]$");
    std::regex replaceBtn("^\\[(\\d)->(\\d)\\]$");

    std::smatch m;

    while(stream >> token){

        if(token.compare("[oct]") == 0){
            result.push_back(std::make_unique<OctButton>());
            continue;
        }
        if(token.compare("[bksp]") == 0){
            result.push_back(std::make_unique<BackspaceButton>());
            continue;
        }

        if(token.compare("[bksp]") == 0){
            result.push_back(std::make_unique<BackspaceButton>());
            continue;
        }

        if(std::regex_search (token,m,digitBtn)){
            int digit = stoi(m[1].str());
            result.push_back(std::make_unique<DigitButton>(digit));
            continue;
        }

        if(std::regex_search (token,m,mulBtn)){
            int num = stoi(m[1].str());
            result.push_back(std::make_unique<MultiplyButton>(num));
            continue;
        }

        if(std::regex_search (token,m,divBtn)){
            int num = stoi(m[1].str());
            result.push_back(std::make_unique<DivideButton>(num));
            continue;
        }

        if(std::regex_search (token,m,replaceBtn)){
            std::string a = m[1];
            std::string b = m[2];
            result.push_back(std::make_unique<ReplaceButton>(a[0], b[0]));
            continue;
        }
    }
    return result;
}



int day5_1(const Stringlist &input) {
    std::vector<std::unique_ptr<Button>> buttons = getButtons(input.get(0));

    std::unordered_set<int> results;

    for(auto &btn : buttons){
        int press1 = 0;

        press1 = btn->press(press1);
        results.emplace(press1);



        for(auto &btn : buttons){
            int press2 = btn->press(press1);
            results.emplace(press2);
            for(auto &btn : buttons){
                int press3 = btn->press(press2);
                results.emplace(press3);
            }
        }
    }

    int sum = 0;
    for(int result : results){
        sum += result;
    }

    return sum;
}
int day5_2(const Stringlist &input) {
    std::vector<std::unique_ptr<Button>> buttons = getButtons(input.get(0));
    std::unordered_set<int> results{0};
    std::stack<int> presses;

    presses.push(0);



    while (!presses.empty()) {
        int current = presses.top();
        presses.pop();
        for(auto &btn : buttons){
            int newDisplay = btn->press(current);
            if(newDisplay < 10000 && !results.contains(newDisplay)){
                results.emplace(newDisplay);
                presses.push(newDisplay);
            }
        }
    }

    int sum = 0;
    for(int result : results){
        sum += result;
    }

    return sum;
}

void day5(int part, bool test, std::string filename) {
    Stringlist slist;
    if (test) {
        if (part == 1) {
            slist.fromString("[9] [*9] [/2] [1->9] [oct] [bksp]");
            runTest(day5_1(slist), 4268);
        } else {
            slist.fromString("[9] [*9] [/2] [1->9] [oct] [bksp]");
            runTest(day5_2(slist), 35332647);
        }
    } else {
        if (slist.fromFile(filename)) {
            if (part == 1) {
                std::cout << "result: " << day5_1(slist) << "\n";
            } else {
                std::cout << "result: " << day5_2(slist) << "\n";
            }

        } else {
            std::cout << "file not found!\n";
        }
    }
}

