#include "UndoManager.h"
#include "CardGameModel.h"

// ==================== MatchCommand ====================
void MatchCommand::execute(CardGameModel* model) {
    Card* c = model->findCard(_cardId);
    if (!c) return;

    _fromPos       = c->position;
    _handWasEmpty  = model->isHandEmpty();
    if (!_handWasEmpty) _oldHandTop = model->handTop();

    // record which cards are covered BEFORE the move
    std::vector<int> coveredBefore;
    for (auto& t : model->tableCards) {
        if (t.covered) coveredBefore.push_back(t.id);
    }

    model->moveTableCardToHand(_cardId);

    // find a card that was covered before but is now uncovered
    _didUncover = false;
    _uncoveredCardId = -1;
    for (auto& t : model->tableCards) {
        if (!t.covered) {
            bool wasCovered = std::find(coveredBefore.begin(),
                coveredBefore.end(), t.id) != coveredBefore.end();
            if (wasCovered) {
                _didUncover = true;
                _uncoveredCardId = t.id;
                break;
            }
        }
    }
}

void MatchCommand::undo(CardGameModel* model) {
    model->removeCardFromHand(_cardId);
    model->returnCardToTable(_cardId, _fromPos, false);

    // restore previous hand top if there was one
    if (!_handWasEmpty) {
        model->replaceHandTop(_oldHandTop);
    }

    // recalc all cover states (returned card may cover cards underneath)
    model->recalcAllCovered();
}

std::string MatchCommand::desc() const {
    return "Match card #" + std::to_string(_cardId);
}

// ==================== DrawStockCommand ====================
void DrawStockCommand::execute(CardGameModel* model) {
    _handWasEmpty = model->isHandEmpty();
    if (!_handWasEmpty) _oldHandTop = model->handTop();

    _cardId = model->drawStockToHand();
}

void DrawStockCommand::undo(CardGameModel* model) {
    if (_cardId < 0) return;

    // return card from hand to stock
    model->removeCardFromHand(_cardId);
    model->returnCardToStock(_cardId);

    // restore previous hand top
    if (!_handWasEmpty) {
        model->replaceHandTop(_oldHandTop);
    }
}

std::string DrawStockCommand::desc() const {
    return "Draw stock card #" + std::to_string(_cardId);
}

// ==================== UndoManager ====================
UndoManager::~UndoManager() { clear(); }

void UndoManager::push(Command* cmd) {
    _history.push_back(cmd);
}

Command* UndoManager::pop() {
    if (_history.empty()) return nullptr;
    Command* cmd = _history.back();
    _history.pop_back();
    return cmd;
}

const Command* UndoManager::peek() const {
    if (_history.empty()) return nullptr;
    return _history.back();
}

void UndoManager::clear() {
    for (auto* cmd : _history) delete cmd;
    _history.clear();
}
