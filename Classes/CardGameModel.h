#pragma once
#include "Card.h"
#include "GameConstants.h"
#include <vector>
#include <algorithm>
#include <cstdlib>

class CardGameModel {
public:
    std::vector<Card> tableCards;
    std::vector<Card> handPile;   // top at back()
    std::vector<Card> stockPile;

    int nextCardId = 1;

    // ---- initialisation ----
    void initSamplePyramid();
    void generateFullDeck();
    void shuffleAndDeal(int tableCount, int stockCount);

    // ---- lookup ----
    Card*       findCard(int id);
    const Card* findCard(int id) const;

    // ---- position helpers ----
    Vec2 handTopPos()  const;
    Vec2 stockPilePos() const;

    // ---- rules ----
    bool canMatch(int rankA, int rankB) const;
    bool canMatchWithHandTop(const Card& c) const;

    // ---- cover logic ----
    bool isCovered(const Card& card) const;
    void uncoverCardsUnder(const Card& removed);
    void recalcAllCovered();

    // ---- queries ----
    bool isHandEmpty()  const { return handPile.empty(); }
    bool isStockEmpty() const { return stockPile.empty(); }
    const Card& handTop() const;
    Card&       handTop();

    // ---- core ops (called by commands) ----
    int  moveTableCardToHand(int cardId);       // returns uncovered card id, or -1
    int  drawStockToHand();                     // returns card id drawn
    void returnCardToTable(int cardId, Vec2 pos, bool recoverCard);
    void returnCardToStock(int cardId);
    void replaceHandTop(const Card& newTop);    // used during undo
    void removeCardFromHand(int cardId);
};
