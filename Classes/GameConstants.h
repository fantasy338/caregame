#pragma once

// Design resolution
const float DESIGN_WIDTH  = 1080.0f;
const float DESIGN_HEIGHT = 2080.0f;

// Game area layout  (cocos2d-x: (0,0) = bottom-left)
const float BOTTOM_AREA_HEIGHT = 580.0f;      // y: 0 .. 580
const float TABLE_AREA_HEIGHT  = 1500.0f;     // y: 580 .. 2080

// Card display size
const float CARD_WIDTH  = 120.0f;
const float CARD_HEIGHT = 180.0f;

// Pile anchor positions (center of each pile, in bottom area)
const float HAND_PILE_X  = 270.0f;
const float HAND_PILE_Y  = 290.0f;            // center of bottom area
const float STOCK_PILE_X = 810.0f;
const float STOCK_PILE_Y = 290.0f;

// Undo button (top-right corner area)
const float UNDO_BTN_X = 100.0f;
const float UNDO_BTN_Y = 2040.0f;

// Stock count label
const float STOCK_LABEL_X = 810.0f;
const float STOCK_LABEL_Y = 360.0f;

// Animation
const float MOVE_DURATION = 0.25f;

// Card ranks
const int RANK_MIN = 1;   // A
const int RANK_MAX = 13;  // K

// Table layout (pyramid: 4 rows, tip at top, staggered)
const int   TABLE_ROWS        = 4;
const int   TABLE_COLS_MAX    = 7;
const float TABLE_START_X     = 180.0f;
const float TABLE_START_Y     = 1850.0f;       // top row, near top of table area
const float TABLE_COL_SPACING = 130.0f;
const float TABLE_ROW_SPACING = 160.0f;        // each row goes downward
