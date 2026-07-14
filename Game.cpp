#include "Game.h"

void Game::roll(int pins) {
    rolls_.push_back(pins);
}

namespace {
bool isStrike(const std::vector<int>& rolls, int frameIndex) {
    return rolls[frameIndex] == 10;
}

bool isSpare(const std::vector<int>& rolls, int frameIndex) {
    return rolls[frameIndex] + rolls[frameIndex + 1] == 10;
}
}  // namespace

int Game::score() const {
    int total = 0;
    int frameIndex = 0;
    for (int frame = 0; frame < 10; ++frame) {
        if (isStrike(rolls_, frameIndex)) {
            total += 10 + rolls_[frameIndex + 1] + rolls_[frameIndex + 2];
            frameIndex += 1;
        } else if (isSpare(rolls_, frameIndex)) {
            total += 10 + rolls_[frameIndex + 2];
            frameIndex += 2;
        } else {
            total += rolls_[frameIndex] + rolls_[frameIndex + 1];
            frameIndex += 2;
        }
    }
    return total;
}
