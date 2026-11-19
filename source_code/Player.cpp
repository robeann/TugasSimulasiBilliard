#include "Player.h"
#include <algorithm>

Player::Player(const std::string& name)
    : name_(name), group_(BallGroup::Unassigned)
{
}

void Player::addPocketed(const Ball& ball)
{
    const int number = ball.getNumber();
    if ((group_ == BallGroup::Solid && (number < 1 || number > 7)) ||
        (group_ == BallGroup::Stripe && (number < 9 || number > 15)) ||
        group_ == BallGroup::Unassigned || number == 8)
        return;

    if (std::find(pocketedBalls_.begin(), pocketedBalls_.end(), number) == pocketedBalls_.end())
        pocketedBalls_.push_back(number);
}
