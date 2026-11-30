#ifndef TYPES_H
#define TYPES_H

enum class GameState {
    Menu,
    Versus,
    Practice,
    PracticeResult,
    Result
};

enum class MenuAction {
    None,
    StartVersus,
    StartPractice,
    Exit
};

enum class ResultAction {
    None,
    PlayAgain,
    MainMenu
};

#endif
