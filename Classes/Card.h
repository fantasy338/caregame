#pragma once
#include <string>

#ifdef USE_COCOS
#include "cocos2d.h"
using Vec2 = cocos2d::Vec2;
#else
struct Vec2 { float x = 0, y = 0; };
#endif

enum class CardOwner { Table, HandPile, StockPile, Discard };

struct Card {
    int  id      = 0;
    int  rank    = 1;    // 1=A, 2..10, 11=J, 12=Q, 13=K
    char suit    = 'H';  // H=Heart, D=Diamond, C=Club, S=Spade
    bool covered = true; // face-down when true
    Vec2 position{0, 0};
    CardOwner owner = CardOwner::Table;

    // ---- sprite filenames ----
    std::string spriteFilename() const;       // number/big_red_A.png
    std::string smallSpriteFilename() const;  // number/small_red_A.png
    std::string suitSymbolFilename() const;   // suits/heart.png
    static std::string backFilename()  { return "card_general.png"; }

    // ---- suit / rank helpers ----
    static std::string suitName(char suit);
    static std::string rankStr(int rank);
    std::string        name() const;          // e.g. "A_heart"
    std::string        displayName() const;   // e.g. "A♥"
};
