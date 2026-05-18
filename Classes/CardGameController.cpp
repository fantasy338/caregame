#include "CardGameController.h"
#include "CardGameScene.h"

CardGameController::CardGameController()  = default;
CardGameController::~CardGameController() { delete _undoManager; }

void CardGameController::init(CardGameModel* model, CardGameScene* view) {
    _model       = model;
    _view        = view;
    _undoManager = new UndoManager();
    view->setController(this);
}

bool CardGameController::hasAnyValidMove() {
    if (_model->isHandEmpty()) return !_model->isStockEmpty(); // can draw
    for (auto& c : _model->tableCards) {
        if (!c.covered && _model->canMatchWithHandTop(c)) return true;
    }
    return false;
}

void CardGameController::checkDeadlock() {
    if (_gameOver) return;
    if (_model->tableCards.empty()) return; // handled by win check
    if (!hasAnyValidMove()) {
        if (_model->isStockEmpty()) {
            _gameOver = true;
            _view->showNoMovesPopup();
        }
    }
}

// ======== table card clicked ========
void CardGameController::onTableCardClicked(int cardId) {
    if (_animating || _gameOver) return;

    Card* c = _model->findCard(cardId);
    if (!c)               return;
    if (c->covered)       return;
    if (c->owner != CardOwner::Table) return;

    if (!_model->canMatchWithHandTop(*c)) {
        _view->shakeCard(cardId);
        return;
    }

    _animating = true;

    auto* cmd = new MatchCommand(cardId);
    cmd->execute(_model);
    _undoManager->push(cmd);

    _view->animateMatch(cardId, _model->handTopPos(), [this, cardId]() {
        onMatchAnimationDone(cardId);
    });
}

void CardGameController::onMatchAnimationDone(int /*cardId*/) {
    _animating = false;
    _view->refreshAllSprites();
    if (_model->tableCards.empty()) {
        _gameOver = true;
        _view->showWinPopup();
    } else {
        checkDeadlock();
    }
}

// ======== stock pile clicked ========
void CardGameController::onStockPileClicked() {
    if (_animating || _gameOver) return;
    if (_model->isStockEmpty()) return;

    _animating = true;

    auto* cmd = new DrawStockCommand();
    cmd->execute(_model);
    _undoManager->push(cmd);

    _view->animateStockDraw(cmd->getCardId(), _model->handTopPos(), [this]() {
        onStockDrawAnimationDone();
    });
}

void CardGameController::onStockDrawAnimationDone() {
    _animating = false;
    _view->refreshAllSprites();
    checkDeadlock();
}

// ======== undo ========
void CardGameController::onUndoClicked() {
    if (_animating) return;
    if (!_undoManager->canUndo()) return;

    // allow undo to recover from deadlock
    if (_gameOver && _model->tableCards.empty()) return; // can't undo a win
    _gameOver = false;

    _animating = true;

    Command* cmd = _undoManager->pop();
    cmd->undo(_model);
    _pendingCmd = cmd;

    auto* matchCmd = dynamic_cast<MatchCommand*>(cmd);
    auto* stockCmd = dynamic_cast<DrawStockCommand*>(cmd);

    if (matchCmd) {
        _view->animateUndoReturn(
            matchCmd->getCardId(),
            _model->handTopPos(),
            matchCmd->getFromPos(),
            false,
            [this]() { onUndoAnimationDone(); });
    } else if (stockCmd) {
        _view->animateUndoReturn(
            stockCmd->getCardId(),
            _model->handTopPos(),
            _model->stockPilePos(),
            true,
            [this]() { onUndoAnimationDone(); });
    }
}

void CardGameController::onUndoAnimationDone() {
    _animating = false;
    delete _pendingCmd;
    _pendingCmd = nullptr;
    _view->refreshAllSprites();
}
