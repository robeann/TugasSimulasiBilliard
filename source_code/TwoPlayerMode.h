#ifndef TWO_PLAYER_MODE_H
#define TWO_PLAYER_MODE_H

#include <vector>
#include "GameMode.h"
#include "Player.h"
#include "TurnManager.h"

enum class WinReason {
    None,
    EightBallLegal,
    EightBallTooEarly,
    EightBallWithFoul
};

enum class FoulType {
    None,
    CueBallPocketed,
    NoBallHit,
    WrongBallHit,
    TimeUp
};

struct TurnResult {
    FoulType foul;
    int nextPlayer;
    bool ballInHand;
    bool gameOver;
};

// Aturan khusus pertandingan dua pemain; Game memanggilnya lewat antarmuka GameMode.
class TwoPlayerMode : public GameMode {
public:
    TwoPlayerMode();

    void resetMatch();
    void beginShot();
    void recordFirstCueBallContact(int ballNumber);
    bool hasShotInProgress() const { return shotInProgress_; }
    bool hasBallInHand() const { return ballInHand_; }
    void confirmBallInHand() { ballInHand_ = false; }
    bool updateTurnTimer(float dt);

    void onBallPocketed(const Ball& ball);
    void onTurnEnd(const std::vector<Ball>& balls);
    TurnResult onTurnEndWithResult(const std::vector<Ball>& balls);
    bool checkFoul() const;
    bool isValidTargetBall(int ballNumber) const;
    bool isGameOver() const { return gameOver_; }

    int getCurrentPlayerIndex() const { return turnManager_.getCurrentPlayer(); }
    const Player& getPlayer(int index) const { return players_[index]; }
    const Player* getWinner() const;
    int getWinnerIndex() const { return winnerIndex_; }
    WinReason getWinReason() const { return winReason_; }
    bool wasLastShotFoul() const { return lastShotWasFoul_; }
    float getTimeLeft() const { return turnManager_.getTimeLeft(); }
    const std::vector<int>& getPocketedTargetNumbers() const { return pocketedTargets_; }
    size_t getBreakPocketedCount() const { return breakPocketedCount_; }

    TurnResult onTimeUp();

private:
    FoulType determineFoulType() const;
    bool isGroupBall(int ballNumber) const;
    bool isBallInGroup(int ballNumber, BallGroup group) const;
    bool isGroupCleared(BallGroup group) const;
    bool isGroupClearedBeforeShot(BallGroup group) const;
    bool hasPocketed(int ballNumber) const;
    bool isValidFirstContact(int ballNumber) const;
    void assignGroups(BallGroup activePlayerGroup);
    void finishShot();

    Player players_[2];
    TurnManager turnManager_;
    bool breakShot_;
    bool shotInProgress_;
    bool foul_;
    bool cueBallPocketed_;
    bool ballInHand_;
    bool lastShotWasFoul_;
    int firstContactBallNumber_;
    int winnerIndex_;
    WinReason winReason_;
    std::vector<int> pocketedThisShot_;
    std::vector<int> pocketedTargets_;
    size_t breakPocketedCount_;
};

#endif
