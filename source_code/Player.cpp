#include "Player.h"
#include <algorithm>

Player::Player(const std::string& name)
    : name_(name), group_(BallGroup::Unassigned)
{
}

void Player::addPocketed(const Ball& ball)
{
    const int number = ball.getNumber();
    // Abaikan bola di luar kelompok pemain, bola 8, dan bola sebelum kelompok ditetapkan.
    if ((group_ == BallGroup::Solid && (number < 1 || number > 7)) ||
        (group_ == BallGroup::Stripe && (number < 9 || number > 15)) ||
        group_ == BallGroup::Unassigned || number == 8)
        return;

    // Daftar ini juga menjadi sumber progres HUD, jadi nomor yang sama tidak boleh berulang.
    if (std::find(pocketedBalls_.begin(), pocketedBalls_.end(), number) == pocketedBalls_.end())
        pocketedBalls_.push_back(number);
}
