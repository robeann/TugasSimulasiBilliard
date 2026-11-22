#ifndef LAYOUT_H
#define LAYOUT_H

namespace GameLayout {
    static const unsigned int WINDOW_WIDTH = 1280;
    static const unsigned int WINDOW_HEIGHT = 650;
    static const float WINDOW_CENTER_X = WINDOW_WIDTH / 2.f;

    static const float TABLE_WIDTH = 760.f;
    static const float TABLE_HEIGHT = 380.f;
    static const float TABLE_BOUNDS_LEFT = (WINDOW_WIDTH - TABLE_WIDTH) / 2.f;
    // Bingkai meja memanjang 57 px di atas bounds kain; sisakan ruang untuk HUD di atasnya.
    static const float TABLE_BOUNDS_TOP = 167.f;

    static const float POWER_BAR_WIDTH = 46.f;
    static const float POWER_BAR_HEIGHT = 230.f;
    static const float POWER_BAR_SIDE_MARGIN = 105.f;
    static const float POWER_BAR_CENTER_Y = TABLE_BOUNDS_TOP + TABLE_HEIGHT / 2.f;
    static const float POWER_LEVEL_LABEL_GAP = 4.f;
    static const float POWER_LEVEL_LABEL_WIDTH = 42.f;
    static const float POWER_LEVEL_LABEL_HEIGHT = 16.f;
    static const float POWER_BAR_INSET = 4.f;
    static const int POWER_BAR_SEGMENTS = 36;
}

#endif
