#ifndef TURN_MANAGER_H
#define TURN_MANAGER_H

// Mengelola pemain aktif dan sisa waktu gilirannya pada mode 1v1.
class TurnManager {
public:
    static const float TURN_DURATION_SECONDS;

    TurnManager();
    void reset();
    void switchTurn();
    void update(float dt);
    void resetTimer();
    bool isTimeUp() const { return timeLeft_ <= 0.f; }
    int getCurrentPlayer() const { return currentPlayer_; }
    float getTimeLeft() const { return timeLeft_; }

private:
    int currentPlayer_;
    float timeLeft_;
};

#endif
