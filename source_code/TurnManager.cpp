#include "TurnManager.h"

// Batas waktu yang diberikan kepada setiap pemain untuk satu giliran.
const float TurnManager::TURN_DURATION_SECONDS = 60.f;

TurnManager::TurnManager() : currentPlayer_(0), timeLeft_(TURN_DURATION_SECONDS)
{
}

void TurnManager::reset()
{
    currentPlayer_ = 0;
    resetTimer();
}

void TurnManager::switchTurn()
{
    // Pergantian pemain juga memulai ulang hitung mundur.
    currentPlayer_ = (currentPlayer_ + 1) % 2;
    resetTimer();
}

void TurnManager::update(float dt)
{
    if (dt <= 0.f || isTimeUp()) return;
    timeLeft_ -= dt;
    if (timeLeft_ < 0.f) timeLeft_ = 0.f;
}

void TurnManager::resetTimer()
{
    timeLeft_ = TURN_DURATION_SECONDS;
}
