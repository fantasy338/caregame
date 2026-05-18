#pragma once
#include "CardGameModel.h"
#include "UndoManager.h"

class CardGameScene;

class CardGameController {
public:
    CardGameController();
    ~CardGameController();

    void init(CardGameModel* model, CardGameScene* view);

    // ---- input from view ----
    void onTableCardClicked(int cardId);
    void onStockPileClicked();
    void onUndoClicked();

    // ---- animation-done callbacks ----
    void onMatchAnimationDone(int cardId);
    void onStockDrawAnimationDone();
    void onUndoAnimationDone();

    bool isAnimating() const { return _animating; }

    // ---- accessors ----
    CardGameModel* getModel()         { return _model; }
    UndoManager*   getUndoManager()   { return _undoManager; }

private:
    CardGameModel*   _model        = nullptr;
    UndoManager*     _undoManager  = nullptr;
    CardGameScene*   _view         = nullptr;
    bool             _animating    = false;
    bool             _gameOver     = false;
    Command*         _pendingCmd   = nullptr;

    bool hasAnyValidMove();
    void checkDeadlock();
};
