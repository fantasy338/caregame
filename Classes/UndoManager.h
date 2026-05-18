#pragma once
#include "Card.h"
#include <vector>
#include <string>

class CardGameModel;

// ---- abstract command ----
struct Command {
    virtual ~Command() {}
    virtual void execute(CardGameModel* model) = 0;
    virtual void undo(CardGameModel* model)    = 0;
    virtual std::string desc() const = 0;
};

// ---- match: table card → hand top ----
class MatchCommand : public Command {
public:
    explicit MatchCommand(int cardId) : _cardId(cardId) {}

    void execute(CardGameModel* model) override;
    void undo(CardGameModel* model)    override;
    std::string desc() const override;

    // accessors for view layer
    int  getCardId()      const { return _cardId; }
    Vec2 getFromPos()     const { return _fromPos; }
    bool didUncover()     const { return _didUncover; }
    int  uncoveredCardId() const { return _uncoveredCardId; }
    bool handWasEmpty()   const { return _handWasEmpty; }
    Card getOldHandTop()  const { return _oldHandTop; }

private:
    int  _cardId;
    Vec2 _fromPos;
    bool _didUncover      = false;
    int  _uncoveredCardId = -1;
    bool _handWasEmpty    = false;
    Card _oldHandTop;
};

// ---- draw stock: stock pile → hand top ----
class DrawStockCommand : public Command {
public:
    DrawStockCommand() = default;

    void execute(CardGameModel* model) override;
    void undo(CardGameModel* model)    override;
    std::string desc() const override;

    int  getCardId()     const { return _cardId; }
    bool handWasEmpty()  const { return _handWasEmpty; }
    Card getOldHandTop() const { return _oldHandTop; }

private:
    int  _cardId        = -1;
    bool _handWasEmpty  = false;
    Card _oldHandTop;
};

// ---- undo stack ----
class UndoManager {
public:
    ~UndoManager();

    void push(Command* cmd);
    Command* pop();
    bool canUndo()        const { return !_history.empty(); }
    const Command* peek() const;
    size_t count()        const { return _history.size(); }
    void clear();

private:
    std::vector<Command*> _history;
};
