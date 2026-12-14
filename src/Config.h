#pragma once

struct Config
{
    static constexpr float Width = 800.f;
    static constexpr float Height = 600.f;
    static constexpr float HudHeight = 40.f;

    static constexpr float PaddleWidth = 100.f;
    static constexpr float PaddleHeight = 16.f;
    static constexpr float PaddleSpeed = 500.f;

    static constexpr float BallRadius = 8.f;
    static constexpr float BallSpeed = 350.f;

    static constexpr float BrickHeight = 24.f;

    static constexpr float BonusSize = 20.f;
    static constexpr float BonusSpeed = 150.f;
    static constexpr float BonusChance = 0.2f;

    static constexpr int StartLives = 3;

    static constexpr const char* FontPath = "C:/Windows/Fonts/arial.ttf";
};
