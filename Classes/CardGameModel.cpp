#include "CardGameModel.h"
#include <ctime>

// ======== lookup ========
Card* CardGameModel::findCard(int id) {
    for (auto& c : tableCards) if (c.id == id) return &c;
    for (auto& c : handPile)   if (c.id == id) return &c;
    for (auto& c : stockPile)  if (c.id == id) return &c;
    return nullptr;
}
const Card* CardGameModel::findCard(int id) const {
    return const_cast<CardGameModel*>(this)->findCard(id);
}

// ======== positions ========
Vec2 CardGameModel::handTopPos() const {
    return Vec2(HAND_PILE_X, HAND_PILE_Y);
}
Vec2 CardGameModel::stockPilePos() const {
    return Vec2(STOCK_PILE_X, STOCK_PILE_Y);
}

// ======== rules ========
bool CardGameModel::canMatch(int rankA, int rankB) const {
    int diff = std::abs(rankA - rankB);
    return diff == 1 || diff == 12;   // adjacent, or A(1) ↔ K(13)
}
bool CardGameModel::canMatchWithHandTop(const Card& c) const {
    if (handPile.empty()) return true;  // no hand top → any card works
    return canMatch(c.rank, handPile.back().rank);
}

// ======== cover ========
bool CardGameModel::isCovered(const Card& card) const {
    if (card.owner != CardOwner::Table) return false;
    cocos2d::Rect cardRect(
        card.position.x - CARD_WIDTH  * 0.45f,
        card.position.y - CARD_HEIGHT * 0.40f,
        CARD_WIDTH  * 0.9f,
        CARD_HEIGHT * 0.8f);
    for (auto& other : tableCards) {
        if (other.id == card.id) continue;
        cocos2d::Rect otherRect(
            other.position.x - CARD_WIDTH  * 0.45f,
            other.position.y - CARD_HEIGHT * 0.40f,
            CARD_WIDTH  * 0.9f,
            CARD_HEIGHT * 0.8f);
        if (cardRect.intersectsRect(otherRect)) {
            // the card placed later (higher index) is visually on top
            auto selfIt  = std::find_if(tableCards.begin(), tableCards.end(),
                            [&](const Card& x){ return x.id == card.id; });
            auto otherIt = std::find_if(tableCards.begin(), tableCards.end(),
                            [&](const Card& x){ return x.id == other.id; });
            if (otherIt > selfIt) return true;
        }
    }
    return false;
}

void CardGameModel::uncoverCardsUnder(const Card& removed) {
    for (auto& c : tableCards) {
        if (!c.covered || c.id == removed.id) continue;
        if (!isCovered(c))
            c.covered = false;
    }
}

void CardGameModel::recalcAllCovered() {
    for (auto& c : tableCards)
        c.covered = isCovered(c);
}

// ======== queries ========
const Card& CardGameModel::handTop() const {
    return handPile.back();
}
Card& CardGameModel::handTop() {
    return handPile.back();
}

// ======== core operations ========
int CardGameModel::moveTableCardToHand(int cardId) {
    Card* c = findCard(cardId);
    if (!c || c->owner != CardOwner::Table) return -1;

    Card copy = *c;  // MUST copy before erase (pointer dies after erase)

    // remove from table
    tableCards.erase(std::remove_if(tableCards.begin(), tableCards.end(),
                     [&](const Card& x){ return x.id == cardId; }),
                     tableCards.end());

    // push old hand-top out (discard) if any
    if (!handPile.empty()) {
        handPile.back().owner = CardOwner::Discard;
        handPile.pop_back();
    }

    // move card to hand
    copy.owner    = CardOwner::HandPile;
    copy.position = handTopPos();
    copy.covered  = false;
    handPile.push_back(copy);

    // uncover any cards that this card was covering
    uncoverCardsUnder(copy);

    return 0;
}

int CardGameModel::drawStockToHand() {
    if (stockPile.empty()) return -1;
    Card drawn = stockPile.back();
    stockPile.pop_back();

    // push old hand top to discard
    if (!handPile.empty()) {
        Card oldTop = handPile.back();
        oldTop.owner = CardOwner::Discard;
        handPile.pop_back();
    }

    drawn.owner    = CardOwner::HandPile;
    drawn.position = handTopPos();
    drawn.covered  = false;
    handPile.push_back(drawn);

    return drawn.id;
}

void CardGameModel::returnCardToTable(int cardId, Vec2 pos, bool recoverCard) {
    auto it = std::find_if(handPile.begin(), handPile.end(),
               [&](const Card& x){ return x.id == cardId; });
    if (it == handPile.end()) return;

    Card c = *it;
    handPile.erase(it);
    c.owner    = CardOwner::Table;
    c.position = pos;
    c.covered  = recoverCard;
    tableCards.push_back(c);
}

void CardGameModel::returnCardToStock(int cardId) {
    auto it = std::find_if(handPile.begin(), handPile.end(),
               [&](const Card& x){ return x.id == cardId; });
    if (it == handPile.end()) return;
    Card c = *it;
    handPile.erase(it);
    c.owner    = CardOwner::StockPile;
    c.position = stockPilePos();
    c.covered  = true;
    stockPile.push_back(c);
}

void CardGameModel::replaceHandTop(const Card& newTop) {
    if (!handPile.empty()) handPile.pop_back();
    handPile.push_back(newTop);
}

void CardGameModel::removeCardFromHand(int cardId) {
    handPile.erase(std::remove_if(handPile.begin(), handPile.end(),
                   [&](const Card& x){ return x.id == cardId; }),
                   handPile.end());
}

// ======== init ========
void CardGameModel::generateFullDeck() {
    tableCards.clear();
    handPile.clear();
    stockPile.clear();
    nextCardId = 1;
    const char suits[] = {'H', 'D', 'C', 'S'};
    for (char s : suits) {
        for (int r = RANK_MIN; r <= RANK_MAX; ++r) {
            Card card;
            card.id       = nextCardId++;
            card.rank     = r;
            card.suit     = s;
            card.covered  = true;
            card.owner    = CardOwner::Table;
            tableCards.push_back(card);
        }
    }
}

void CardGameModel::shuffleAndDeal(int tableCount, int stockCount) {
    // Fisher-Yates shuffle on the full deck (tableCards after generateFullDeck)
    int n = (int)tableCards.size();
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        std::swap(tableCards[i], tableCards[j]);
    }
    // take tableCount cards for table, rest go to stock
    stockPile.clear();
    while ((int)tableCards.size() > tableCount) {
        Card c = tableCards.back();
        tableCards.pop_back();
        c.owner = CardOwner::StockPile;
        c.position = stockPilePos();
        stockPile.push_back(c);
    }
    // assign positions for table cards in pyramid layout
    int idx = 0;
    for (int row = 0; row < TABLE_ROWS && idx < (int)tableCards.size(); ++row) {
        int cols = row + 1;           // row 0 = 1 card, row 1 = 2 cards ...
        if (cols > TABLE_COLS_MAX) cols = TABLE_COLS_MAX;
        float startX = DESIGN_WIDTH / 2.0f - (cols - 1) * TABLE_COL_SPACING / 2.0f;
        for (int col = 0; col < cols && idx < (int)tableCards.size(); ++col, ++idx) {
            tableCards[idx].position = Vec2(
                startX + col * TABLE_COL_SPACING,
                TABLE_START_Y - row * TABLE_ROW_SPACING);
            tableCards[idx].covered = false;
        }
    }
    // Mark overlapping cards as covered
    for (auto& c : tableCards) {
        c.covered = isCovered(c);
    }
}

void CardGameModel::initSamplePyramid() {
    tableCards.clear();
    handPile.clear();
    stockPile.clear();
    nextCardId = 1;

    const char suits[] = {'H', 'D', 'C', 'S'};
    // Build a pyramid: 4 rows (1+2+3+4 = 10 cards) + 3 extra = 13 table cards
    // Row 0 (top):    1 card  at center
    // Row 1:          2 cards
    // Row 2:          3 cards
    // Row 3:          4 cards
    struct { int rank; char suit; } preset[] = {
        {4, 'C'},                                     // row 0
        {3, 'D'}, {1, 'H'},                           // row 1
        {5, 'S'}, {7, 'H'}, {2, 'S'},                 // row 2
        {10,'C'}, {6, 'D'}, {9, 'H'}, {8, 'D'},       // row 3
    };
    int presetCount = sizeof(preset) / sizeof(preset[0]);

    for (int i = 0; i < presetCount; ++i) {
        Card c;
        c.id   = nextCardId++;
        c.rank = preset[i].rank;
        c.suit = preset[i].suit;
        c.owner = CardOwner::Table;
        tableCards.push_back(c);
    }

    // auto-layout pyramid
    int idx = 0;
    for (int row = 0; row < TABLE_ROWS && idx < (int)tableCards.size(); ++row) {
        int cols = row + 1;
        float startX = DESIGN_WIDTH / 2.0f - (cols - 1) * TABLE_COL_SPACING / 2.0f;
        for (int col = 0; col < cols && idx < (int)tableCards.size(); ++col, ++idx) {
            tableCards[idx].position = Vec2(
                startX + col * TABLE_COL_SPACING,
                TABLE_START_Y - row * TABLE_ROW_SPACING);
            tableCards[idx].covered = false;
        }
    }
    // determine covered state
    for (auto& c : tableCards) c.covered = isCovered(c);

    // stock pile: remaining cards
    int stockSuits[] = {0, 1, 2, 3}; // H, D, C, S
    int stockRanks[] = {11,12,13, 1,2,3,4,5,6,7,8,9,10};
    int sr = 0;
    for (int si = 0; si < 4 && sr < 39; ++si) {
        for (int ri = 0; ri < 13 && sr < 39; ++ri) {
            int rank = stockRanks[ri];
            char suit = suits[si];
            // skip cards already in table
            bool inTable = false;
            for (auto& t : tableCards) {
                if (t.rank == rank && t.suit == suit) { inTable = true; break; }
            }
            if (inTable) continue;
            Card c;
            c.id   = nextCardId++;
            c.rank = rank;
            c.suit = suit;
            c.owner    = CardOwner::StockPile;
            c.covered  = true;
            c.position = stockPilePos();
            stockPile.push_back(c);
            ++sr;
        }
    }

    // initial hand top: one card from stock
    if (!stockPile.empty()) {
        Card top = stockPile.back();
        stockPile.pop_back();
        top.owner    = CardOwner::HandPile;
        top.position = handTopPos();
        top.covered  = false;
        handPile.push_back(top);
    }
}
