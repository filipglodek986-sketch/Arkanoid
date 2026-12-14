#include "Ball.h"
#include "Bonus.h"
#include "BonusFactory.h"
#include "Brick.h"
#include "Level.h"
#include "LevelLibrary.h"
#include "Paddle.h"
#include "Player.h"
#include "TestRunner.h"
#include <string>
#include <vector>

void addPaddleTests(TestRunner& runner)
{
    runner.add("Paddle_MovesRight", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        paddle.setDirection(1);
        paddle.update(0.1f);
        return paddle.getPosition().x > 100.f;
    });

    runner.add("Paddle_StaysInsideRightWall", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        paddle.setDirection(1);
        paddle.update(10.f);
        return paddle.getPosition().x + paddle.getSize().x <= 800.f;
    });

    runner.add("Paddle_StaysInsideLeftWall", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        paddle.setDirection(-1);
        paddle.update(10.f);
        return paddle.getPosition().x >= 0.f;
    });

    runner.add("Paddle_WidenHasLimit", []
    {
        Paddle paddle({300.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        for (int i = 0; i < 10; ++i)
            paddle.widen();
        return paddle.getSize().x <= 180.f && paddle.getSize().x > 100.f;
    });

    runner.add("Paddle_ResetWidth", []
    {
        Paddle paddle({300.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        paddle.widen();
        paddle.resetWidth();
        return paddle.getSize().x == 100.f;
    });
}

void addBallTests(TestRunner& runner)
{
    runner.add("Ball_StaysOnPaddleBeforeLaunch", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({0.f, 0.f}, 8.f, 300.f);
        ball.followPaddle(paddle);
        sf::Vector2f before = ball.getPosition();
        ball.update(1.f);
        return ball.getPosition() == before && ball.getCenter().x == paddle.getCenter().x;
    });

    runner.add("Ball_MovesUpAfterLaunch", []
    {
        Ball ball({400.f, 400.f}, 8.f, 300.f);
        ball.launch();
        ball.update(0.1f);
        return ball.isLaunched() && ball.getPosition().y < 400.f;
    });

    runner.add("Ball_BouncesFromLeftWall", []
    {
        Ball ball({-5.f, 300.f}, 8.f, 300.f);
        ball.setVelocity({-100.f, 0.f});
        ball.bounceFromWalls(sf::FloatRect({0.f, 40.f}, {800.f, 560.f}));
        return ball.getVelocity().x > 0.f && ball.getPosition().x == 0.f;
    });

    runner.add("Ball_BouncesFromRightWall", []
    {
        Ball ball({795.f, 300.f}, 8.f, 300.f);
        ball.setVelocity({100.f, 0.f});
        ball.bounceFromWalls(sf::FloatRect({0.f, 40.f}, {800.f, 560.f}));
        return ball.getVelocity().x < 0.f;
    });

    runner.add("Ball_BouncesFromTopWall", []
    {
        Ball ball({300.f, 30.f}, 8.f, 300.f);
        ball.setVelocity({0.f, -100.f});
        ball.bounceFromWalls(sf::FloatRect({0.f, 40.f}, {800.f, 560.f}));
        return ball.getVelocity().y > 0.f && ball.getPosition().y == 40.f;
    });

    runner.add("Ball_BouncesFromPaddle", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({142.f, 490.f}, 8.f, 300.f);
        ball.launch();
        ball.setVelocity({0.f, 300.f});
        return ball.bounceFromPaddle(paddle) && ball.getVelocity().y < 0.f;
    });

    runner.add("Ball_PaddleEdgeChangesDirection", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({185.f, 490.f}, 8.f, 300.f);
        ball.launch();
        ball.setVelocity({-100.f, 280.f});
        ball.bounceFromPaddle(paddle);
        return ball.getVelocity().x > 0.f;
    });

    runner.add("Ball_IgnoresPaddleWhenMovingUp", []
    {
        Paddle paddle({100.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({142.f, 490.f}, 8.f, 300.f);
        ball.launch();
        ball.setVelocity({0.f, -300.f});
        return !ball.bounceFromPaddle(paddle);
    });

    runner.add("Ball_BouncesFromBrickBottom", []
    {
        Ball ball({120.f, 120.f}, 8.f, 300.f);
        ball.setVelocity({0.f, -200.f});
        bool hit = ball.bounceFromRect(sf::FloatRect({100.f, 100.f}, {60.f, 24.f}));
        return hit && ball.getVelocity().y > 0.f;
    });

    runner.add("Ball_BouncesFromBrickSide", []
    {
        Ball ball({86.f, 104.f}, 8.f, 300.f);
        ball.setVelocity({200.f, 0.f});
        bool hit = ball.bounceFromRect(sf::FloatRect({100.f, 100.f}, {60.f, 24.f}));
        return hit && ball.getVelocity().x < 0.f;
    });

    runner.add("Ball_NoCollisionWhenFar", []
    {
        Ball ball({400.f, 400.f}, 8.f, 300.f);
        return !ball.bounceFromRect(sf::FloatRect({100.f, 100.f}, {60.f, 24.f}));
    });

    runner.add("Ball_IsLostBelowScreen", []
    {
        Ball ball({400.f, 610.f}, 8.f, 300.f);
        return ball.isBelow(600.f);
    });

    runner.add("Ball_SpeedHasLimits", []
    {
        Ball ball({400.f, 400.f}, 8.f, 300.f);
        ball.launch();
        for (int i = 0; i < 100; ++i)
            ball.changeSpeed(1.5f);
        return ball.getSpeed() <= 600.f;
    });
}

void addBrickTests(TestRunner& runner)
{
    runner.add("Brick_DestroyedAfterHits", []
    {
        Brick brick({0.f, 0.f}, {50.f, 20.f}, 2);
        brick.hit();
        bool afterFirst = brick.isDestroyed();
        brick.hit();
        return !afterFirst && brick.isDestroyed();
    });

    runner.add("Brick_PointsDependOnStrength", []
    {
        Brick weak({0.f, 0.f}, {50.f, 20.f}, 1);
        Brick strong({0.f, 0.f}, {50.f, 20.f}, 3);
        return strong.getPoints() > weak.getPoints();
    });

    runner.add("UnbreakableBrick_NeverDestroyed", []
    {
        UnbreakableBrick brick({0.f, 0.f}, {50.f, 20.f});
        for (int i = 0; i < 10; ++i)
            brick.hit();
        return !brick.isDestroyed() && !brick.isBreakable();
    });
}

void addLevelTests(TestRunner& runner)
{
    runner.add("Level_CreatesBricksFromLayout", []
    {
        Level level(std::vector<std::string>{"11", ".#"}, sf::FloatRect({0.f, 0.f}, {100.f, 40.f}), 20.f);
        return level.getBrickCount() == 3 && !level.isCleared();
    });

    runner.add("Level_ClearedIgnoresUnbreakable", []
    {
        Level level(std::vector<std::string>{"#.#"}, sf::FloatRect({0.f, 0.f}, {90.f, 20.f}), 20.f);
        return level.getBrickCount() == 2 && level.isCleared();
    });

    runner.add("Level_BallDestroysBrick", []
    {
        Level level(std::vector<std::string>{"1"}, sf::FloatRect({0.f, 0.f}, {100.f, 20.f}), 20.f);
        Ball ball({40.f, 15.f}, 8.f, 300.f);
        ball.setVelocity({0.f, -300.f});
        bool hit = level.collide(ball) != nullptr;
        level.removeDestroyed();
        return hit && level.getBrickCount() == 0 && level.isCleared() && ball.getVelocity().y > 0.f;
    });

    runner.add("LevelLibrary_LayoutsAreValid", []
    {
        if (LevelLibrary::getCount() == 0)
            return false;

        for (int i = 0; i < LevelLibrary::getCount(); ++i)
        {
            const std::vector<std::string>& layout = LevelLibrary::getLayout(i);
            for (const std::string& row : layout)
            {
                if (row.size() != layout[0].size())
                    return false;
            }
        }
        return true;
    });
}

void addPlayerTests(TestRunner& runner)
{
    runner.add("Player_AddsPoints", []
    {
        Player player(3);
        player.addPoints(50);
        player.addPoints(-20);
        return player.getScore() == 50;
    });

    runner.add("Player_DiesWithoutLives", []
    {
        Player player(2);
        player.loseLife();
        bool aliveAfterOne = player.isAlive();
        player.loseLife();
        player.loseLife();
        return aliveAfterOne && !player.isAlive() && player.getLives() == 0;
    });
}

void addBonusTests(TestRunner& runner)
{
    runner.add("Bonus_FallsDown", []
    {
        std::unique_ptr<Bonus> bonus = BonusFactory::create(BonusType::Widen, {100.f, 100.f});
        bonus->update(1.f);
        return bonus->getPosition().y > 100.f;
    });

    runner.add("Bonus_WidenPaddle", []
    {
        Paddle paddle({300.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({0.f, 0.f}, 8.f, 300.f);
        Player player(3);
        std::unique_ptr<Bonus> bonus = BonusFactory::create(BonusType::Widen, {0.f, 0.f});
        bonus->collect(paddle, ball, player);
        return paddle.getSize().x > 100.f && bonus->isCollected();
    });

    runner.add("Bonus_ExtraLife", []
    {
        Paddle paddle({300.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({0.f, 0.f}, 8.f, 300.f);
        Player player(3);
        std::unique_ptr<Bonus> bonus = BonusFactory::create(BonusType::ExtraLife, {0.f, 0.f});
        bonus->collect(paddle, ball, player);
        bonus->collect(paddle, ball, player);
        return player.getLives() == 4;
    });

    runner.add("Bonus_SlowBall", []
    {
        Paddle paddle({300.f, 500.f}, {100.f, 16.f}, 400.f, 800.f);
        Ball ball({0.f, 0.f}, 8.f, 300.f);
        Player player(3);
        ball.launch();
        std::unique_ptr<Bonus> bonus = BonusFactory::create(BonusType::SlowBall, {0.f, 0.f});
        bonus->collect(paddle, ball, player);
        return ball.getSpeed() < 300.f;
    });

    runner.add("BonusFactory_RespectsChance", []
    {
        BonusFactory never(1, 0.f);
        BonusFactory always(1, 1.f);
        return never.tryCreate({100.f, 100.f}) == nullptr && always.tryCreate({100.f, 100.f}) != nullptr;
    });
}

int main(int argc, char* argv[])
{
    TestRunner runner;
    addPaddleTests(runner);
    addBallTests(runner);
    addBrickTests(runner);
    addLevelTests(runner);
    addPlayerTests(runner);
    addBonusTests(runner);

    std::string filter = argc > 1 ? argv[1] : "";
    return runner.run(filter) == 0 ? 0 : 1;
}
