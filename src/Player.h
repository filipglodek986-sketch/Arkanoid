#pragma once

class Player
{
public:
    explicit Player(int lives);

    void addPoints(int points);
    void loseLife();
    void addLife();

    int getScore() const;
    int getLives() const;
    bool isAlive() const;

private:
    int score;
    int lives;
};
