#include "Ball.h"
#include "Paddle.h"
#include "TestRunner.h"
#include <string>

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
        ball.bounceFromWalls(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));
        return ball.getVelocity().x > 0.f && ball.getPosition().x == 0.f;
    });

    runner.add("Ball_BouncesFromRightWall", []
    {
        Ball ball({795.f, 300.f}, 8.f, 300.f);
        ball.setVelocity({100.f, 0.f});
        ball.bounceFromWalls(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));
        return ball.getVelocity().x < 0.f;
    });

    runner.add("Ball_BouncesFromTopWall", []
    {
        Ball ball({300.f, -5.f}, 8.f, 300.f);
        ball.setVelocity({0.f, -100.f});
        ball.bounceFromWalls(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));
        return ball.getVelocity().y > 0.f && ball.getPosition().y == 0.f;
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

    runner.add("Ball_IsLostBelowScreen", []
    {
        Ball ball({400.f, 610.f}, 8.f, 300.f);
        return ball.isBelow(600.f);
    });
}

int main(int argc, char* argv[])
{
    TestRunner runner;
    addPaddleTests(runner);
    addBallTests(runner);

    std::string filter = argc > 1 ? argv[1] : "";
    return runner.run(filter) == 0 ? 0 : 1;
}
