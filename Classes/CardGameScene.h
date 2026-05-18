#pragma once
#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "CardGameModel.h"
#include "GameConstants.h"
#include <functional>
#include <map>

class CardGameController;

class CardGameScene : public cocos2d::Scene {
public:
    static CardGameScene* createScene(CardGameModel* model);
    virtual bool init(CardGameModel* model);

    void setController(CardGameController* ctrl) { _controller = ctrl; }

    // ---- called by controller ----
    void refreshAllSprites();
    void animateMatch(int cardId, cocos2d::Vec2 to,
                      std::function<void()> onDone);
    void animateStockDraw(int cardId, cocos2d::Vec2 to,
                          std::function<void()> onDone);
    void animateUndoReturn(int cardId, cocos2d::Vec2 from, cocos2d::Vec2 to,
                           bool toStock, std::function<void()> onDone);
    void showWinPopup();
    void showNoMovesPopup();
    void shakeCard(int cardId);
    void setInputBlocked(bool blocked);

private:
    CardGameModel*     _model      = nullptr;
    CardGameController* _controller = nullptr;

    // sprites
    std::map<int, cocos2d::Node*> _cardSprites;
    cocos2d::Node*    _handTopSprite    = nullptr;
    cocos2d::Sprite*  _stockPileSprite  = nullptr;
    cocos2d::ui::Button* _undoBtn      = nullptr;
    cocos2d::Label*    _stockCountLabel = nullptr;

    // layout
    cocos2d::LayerColor* _tableBg  = nullptr;
    cocos2d::LayerColor* _bottomBg = nullptr;

    // touch
    cocos2d::EventListenerTouchOneByOne* _touchListener = nullptr;

    // ---- setup ----
    void setupBackground();
    void setupTableCards();
    void setupHandPile();
    void setupStockPile();
    void setupUndoButton();
    void setupTouchListener();
    void setTouchEnabled(bool enabled);

    // ---- helpers ----
    cocos2d::Node* createCardSprite(const Card& card);
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
};
