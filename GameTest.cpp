#include "gtest/gtest.h"
#include "Game.h"

TEST(GameTest, AllGuttersScoreZero) {
    Game game;
    for (int i = 0; i < 20; ++i) {
        game.roll(0);
    }
    EXPECT_EQ(game.score(), 0);
}

TEST(GameTest, AllOnesScoreTwenty) {
    Game game;
    for (int i = 0; i < 20; ++i) {
        game.roll(1);
    }
    EXPECT_EQ(game.score(), 20);
}

TEST(GameTest, OneSpare) {
    Game game;
    game.roll(5);
    game.roll(5);  // spare
    game.roll(3);
    for (int i = 0; i < 17; ++i) {
        game.roll(0);
    }
    EXPECT_EQ(game.score(), 16);
}

TEST(GameTest, OneStrike) {
    Game game;
    game.roll(10);  // strike
    game.roll(3);
    game.roll(4);
    for (int i = 0; i < 16; ++i) {
        game.roll(0);
    }
    EXPECT_EQ(game.score(), 24);
}

TEST(GameTest, PerfectGame) {
    Game game;
    for (int i = 0; i < 12; ++i) {
        game.roll(10);
    }
    EXPECT_EQ(game.score(), 300);
}

TEST(GameTest, TwoStrikesInARowNotAtEnd) {
    Game game;
    game.roll(10);  // frame 1: strike
    game.roll(10);  // frame 2: strike
    game.roll(3);
    game.roll(4);   // frame 3: open, 7
    for (int i = 0; i < 14; ++i) {
        game.roll(0);  // frames 4-10, all gutters
    }
    // frame1 = 10+10+3 = 23, frame2 = 10+3+4 = 17, frame3 = 3+4 = 7
    EXPECT_EQ(game.score(), 47);
}

TEST(GameTest, AllSpearsScoreOneFifty) {
    Game game;
    for (int i = 0; i < 10; ++i) {
        game.roll(5);
        game.roll(5);  // spare every frame
    }
    game.roll(5);  // 10th-frame bonus roll
    EXPECT_EQ(game.score(), 150);
}

TEST(GameTest, SpareInTenthFrame) {
    Game game;
    for (int i = 0; i < 18; ++i) {
        game.roll(0);  // frames 1-9, all gutters
    }
    game.roll(5);
    game.roll(5);  // 10th frame: spare
    game.roll(3);  // bonus roll
    EXPECT_EQ(game.score(), 13);
}

TEST(GameTest, StrikeInTenthFrame) {
    Game game;
    for (int i = 0; i < 18; ++i) {
        game.roll(0);  // frames 1-9, all gutters
    }
    game.roll(10);  // 10th frame: strike
    game.roll(3);
    game.roll(4);    // two bonus rolls
    EXPECT_EQ(game.score(), 17);
}
