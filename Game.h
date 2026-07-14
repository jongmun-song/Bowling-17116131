#pragma once

#include <vector>

class Game {
public:
    void roll(int pins);
    int score() const;

private:
    std::vector<int> rolls_;
};
