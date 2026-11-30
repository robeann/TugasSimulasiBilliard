#ifndef TYPES_H
#define TYPES_H

// Status layar yang sedang tampil (atribut state pada class Game).
// Nanti dikembangkan menjadi: Menu, PilihMode, Bermain, Hasil.
enum class GameState {
    Menu,
    Versus,
    Practice,
    PracticeResult,
    Result
};

// Aksi yang dihasilkan saat pemain mengklik tombol di menu utama.
enum class MenuAction {
    None,
    StartVersus,
    StartPractice,
    Exit
};

// Aksi tombol pada layar hasil yang diproses oleh Game.
enum class ResultAction {
    None,
    PlayAgain,
    MainMenu
};

#endif
