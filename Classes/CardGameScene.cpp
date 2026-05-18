#include "CardGameScene.h"
#include "CardGameController.h"
#include <new>

USING_NS_CC;

// ======== create ========
CardGameScene* CardGameScene::createScene(CardGameModel* model) {
    auto layer = new (std::nothrow) CardGameScene();
    if (layer && layer->init(model)) {
        layer->autorelease();
        return layer;
    }
    CC_SAFE_DELETE(layer);
    return nullptr;
}

bool CardGameScene::init(CardGameModel* model) {
    if (!Scene::init()) return false;
    _model = model;

    setupBackground();
    setupTouchListener();
    setupTableCards();
    setupHandPile();
    setupStockPile();
    setupUndoButton();

    return true;
}

// ======== background ========
void CardGameScene::setupBackground() {
    // bottom area (y: 0 .. 580, darker)
    _bottomBg = LayerColor::create(Color4B(20, 60, 20, 255),
                                    DESIGN_WIDTH, BOTTOM_AREA_HEIGHT);
    _bottomBg->setPosition(Vec2(0, 0));
    this->addChild(_bottomBg, -10);

    // table area (y: 580 .. 2080, dark green)
    _tableBg = LayerColor::create(Color4B(34, 100, 34, 255),
                                   DESIGN_WIDTH, TABLE_AREA_HEIGHT);
    _tableBg->setPosition(Vec2(0, BOTTOM_AREA_HEIGHT));
    this->addChild(_tableBg, -10);

    // zone labels
    auto tableLabel = Label::createWithSystemFont("TABLE", "Arial", 28);
    tableLabel->setPosition(Vec2(DESIGN_WIDTH / 2, DESIGN_HEIGHT - 25));
    tableLabel->setColor(Color3B(200, 200, 200));
    this->addChild(tableLabel, -5);

    auto handLabel = Label::createWithSystemFont("HAND", "Arial", 22);
    handLabel->setPosition(Vec2(HAND_PILE_X, HAND_PILE_Y - 130));
    handLabel->setColor(Color3B(180, 180, 180));
    this->addChild(handLabel, -5);

    auto stockLabel = Label::createWithSystemFont("STOCK", "Arial", 22);
    stockLabel->setPosition(Vec2(STOCK_PILE_X, STOCK_PILE_Y - 130));
    stockLabel->setColor(Color3B(180, 180, 180));
    this->addChild(stockLabel, -5);
}

// ======== table cards ========
void CardGameScene::setupTableCards() {
    for (auto& card : _model->tableCards) {
        Node* s = createCardSprite(card);
        this->addChild(s, card.id);   // z-order = id for stacking
        _cardSprites[card.id] = s;
    }
}

Node* CardGameScene::createCardSprite(const Card& card) {
    if (card.covered) {
        // ---- card back ----
        Sprite* back = Sprite::create(Card::backFilename());
        if (back) {
            back->setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
            back->setPosition(card.position);
            return back;
        }
        // fallback: blue rectangle
        auto node = Node::create();
        auto bg = LayerColor::create(Color4B(20, 40, 120, 255), CARD_WIDTH, CARD_HEIGHT);
        bg->setPosition(Vec2::ZERO);
        node->addChild(bg);
        node->setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
        node->setPosition(card.position);
        return node;
    }

    // ---- card front: composite ----
    auto node = Node::create();
    node->setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
    node->setPosition(card.position);

    // 1. white card background + border
    auto bg = LayerColor::create(Color4B(255, 255, 248, 255), CARD_WIDTH, CARD_HEIGHT);
    bg->setPosition(Vec2::ZERO);
    node->addChild(bg, -10);

    // border (thin dark rect via another layer or draw node)
    auto border = DrawNode::create();
    Vec2 verts[] = {
        Vec2(1, 1), Vec2(CARD_WIDTH - 1, 1),
        Vec2(CARD_WIDTH - 1, CARD_HEIGHT - 1), Vec2(1, CARD_HEIGHT - 1)
    };
    border->drawPolygon(verts, 4, Color4F(0, 0, 0, 0), 1.5f, Color4F(0.1f, 0.1f, 0.1f, 1));
    border->setPosition(Vec2::ZERO);
    node->addChild(border, 5);

    // 2. center big number
    Sprite* bigNum = Sprite::create(card.spriteFilename());
    if (bigNum) {
        bigNum->setPosition(Vec2(CARD_WIDTH / 2, CARD_HEIGHT / 2));
        float scaleW = (CARD_WIDTH * 0.7f) / bigNum->getContentSize().width;
        float scaleH = (CARD_HEIGHT * 0.5f) / bigNum->getContentSize().height;
        bigNum->setScale(MIN(scaleW, scaleH));
        node->addChild(bigNum, 1);
    }

    // 3. top-left corner: small number
    Sprite* smallNum = Sprite::create(card.smallSpriteFilename());
    if (smallNum) {
        smallNum->setPosition(Vec2(22, CARD_HEIGHT - 18));
        smallNum->setScale(0.55f);
        node->addChild(smallNum, 2);
    }

    // 4. top-left corner: suit symbol next to number
    Sprite* suitSym = Sprite::create(card.suitSymbolFilename());
    if (suitSym) {
        suitSym->setPosition(Vec2(22, CARD_HEIGHT - 38));
        suitSym->setScale(0.35f);
        node->addChild(suitSym, 2);
    }

    // 5. center suit symbol below the big number
    Sprite* centerSuit = Sprite::create(card.suitSymbolFilename());
    if (centerSuit) {
        centerSuit->setPosition(Vec2(CARD_WIDTH / 2, CARD_HEIGHT / 2 - 45));
        centerSuit->setScale(0.5f);
        node->addChild(centerSuit, 1);
    }

    return node;
}

// ======== hand pile ========
void CardGameScene::setupHandPile() {
    if (!_model->isHandEmpty()) {
        const Card& top = _model->handTop();
        _handTopSprite = createCardSprite(top);
        _handTopSprite->setPosition(_model->handTopPos());
        this->addChild(_handTopSprite, 100);
    }
}

// ======== stock pile ========
void CardGameScene::setupStockPile() {
    if (!_model->isStockEmpty()) {
        // show card back to represent stock pile
        _stockPileSprite = Sprite::create(Card::backFilename());
        if (!_stockPileSprite) {
            _stockPileSprite = Sprite::create();
            _stockPileSprite->setTextureRect(Rect(0, 0, CARD_WIDTH, CARD_HEIGHT));
            _stockPileSprite->setColor(Color3B(0, 0, 100));
        }
        _stockPileSprite->setPosition(_model->stockPilePos());
        this->addChild(_stockPileSprite, 50);

        // count label
        _stockCountLabel = Label::createWithSystemFont(
            std::to_string(_model->stockPile.size()), "Arial", 24);
        _stockCountLabel->setPosition(Vec2(STOCK_LABEL_X, STOCK_LABEL_Y));
        _stockCountLabel->setColor(Color3B::WHITE);
        this->addChild(_stockCountLabel, 51);
    }
}

// ======== undo button ========
void CardGameScene::setupUndoButton() {
    _undoBtn = ui::Button::create();
    _undoBtn->setTitleText("UNDO");
    _undoBtn->setTitleFontSize(28);
    _undoBtn->setPosition(Vec2(UNDO_BTN_X, UNDO_BTN_Y));
    _undoBtn->addClickEventListener([this](Ref*) {
        if (_controller) _controller->onUndoClicked();
    });
    this->addChild(_undoBtn, 200);
}

// ======== touch ========
void CardGameScene::setupTouchListener() {
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->onTouchBegan = CC_CALLBACK_2(CardGameScene::onTouchBegan, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}

void CardGameScene::setTouchEnabled(bool enabled) {
    if (_touchListener)
        _touchListener->setEnabled(enabled);
}

bool CardGameScene::onTouchBegan(Touch* touch, Event*) {
    if (!_controller) return false;
    if (_controller->isAnimating()) return false;

    Vec2 loc = touch->getLocation();

    // check stock pile
    if (_stockPileSprite) {
        Rect stockRect(_stockPileSprite->getPositionX() - CARD_WIDTH / 2,
                       _stockPileSprite->getPositionY() - CARD_HEIGHT / 2,
                       CARD_WIDTH, CARD_HEIGHT);
        if (stockRect.containsPoint(loc)) {
            _controller->onStockPileClicked();
            return true;
        }
    }

    // check table cards (iterate in reverse to hit topmost first)
    for (auto it = _cardSprites.rbegin(); it != _cardSprites.rend(); ++it) {
        Node* s = it->second;
        if (!s || !s->isVisible()) continue;
        Rect cardRect(s->getPositionX() - CARD_WIDTH / 2,
                      s->getPositionY() - CARD_HEIGHT / 2,
                      CARD_WIDTH, CARD_HEIGHT);
        if (cardRect.containsPoint(loc)) {
            int cardId = it->first;
            _controller->onTableCardClicked(cardId);
            return true;
        }
    }

    return false;
}

// ======== refresh ========
void CardGameScene::refreshAllSprites() {
    // remove old sprites
    for (auto& kv : _cardSprites) {
        if (kv.second) kv.second->removeFromParent();
    }
    _cardSprites.clear();

    if (_handTopSprite) { _handTopSprite->removeFromParent(); _handTopSprite = nullptr; }
    if (_stockPileSprite) { _stockPileSprite->removeFromParent(); _stockPileSprite = nullptr; }
    if (_stockCountLabel) { _stockCountLabel->removeFromParent(); _stockCountLabel = nullptr; }

    // rebuild
    setupTableCards();
    setupHandPile();
    setupStockPile();
}

// ======== animations ========
void CardGameScene::animateMatch(int cardId, Vec2 to, std::function<void()> onDone) {
    auto it = _cardSprites.find(cardId);
    if (it == _cardSprites.end()) {
        if (onDone) onDone();
        return;
    }

    Node* s = it->second;
    s->setLocalZOrder(300);  // bring to front during animation

    auto move  = MoveTo::create(MOVE_DURATION, to);
    auto cb    = CallFunc::create(onDone);
    auto seq   = Sequence::create(move, cb, nullptr);
    s->runAction(seq);
}

void CardGameScene::animateStockDraw(int cardId, Vec2 to, std::function<void()> onDone) {
    // create a temporary sprite from stock pile
    Sprite* s = Sprite::create(Card::backFilename());
    if (!s) {
        s = Sprite::create();
        s->setTextureRect(Rect(0, 0, CARD_WIDTH, CARD_HEIGHT));
        s->setColor(Color3B(0, 0, 100));
    }
    s->setPosition(_model->stockPilePos());
    this->addChild(s, 350);

    // also the drawn card's actual sprite will be needed
    // but for stock draw, we animate a card back moving to hand position
    auto move = MoveTo::create(MOVE_DURATION, to);
    auto cb   = CallFunc::create([this, s, onDone]() {
        s->removeFromParent();
        if (onDone) onDone();
    });
    auto seq  = Sequence::create(move, cb, nullptr);
    s->runAction(seq);
}

void CardGameScene::animateUndoReturn(int cardId, Vec2 from, Vec2 to,
                                       bool toStock, std::function<void()> onDone) {
    Node* s = nullptr;

    auto it = _cardSprites.find(cardId);
    if (it != _cardSprites.end()) {
        s = it->second;
    }

    if (!s) {
        const Card* c = _model->findCard(cardId);
        if (c) {
            s = createCardSprite(*c);
        } else {
            auto fallback = Sprite::create();
            fallback->setTextureRect(Rect(0, 0, CARD_WIDTH, CARD_HEIGHT));
            fallback->setColor(Color3B::YELLOW);
            s = fallback;
        }
        this->addChild(s, 300);
        _cardSprites[cardId] = s;
    }

    s->setPosition(from);
    s->setLocalZOrder(300);

    auto move = MoveTo::create(MOVE_DURATION, to);
    auto cb   = CallFunc::create([this, onDone]() {
        if (onDone) onDone();
    });
    auto seq  = Sequence::create(move, cb, nullptr);
    s->runAction(seq);
}

// ======== win popup ========
void CardGameScene::showWinPopup() {
    setInputBlocked(true);
    auto bg = LayerColor::create(Color4B(0, 0, 0, 180), DESIGN_WIDTH, DESIGN_HEIGHT);
    bg->setPosition(Vec2::ZERO);
    this->addChild(bg, 999);

    auto label = Label::createWithSystemFont("YOU WIN!", "Arial", 72);
    label->setPosition(Vec2(DESIGN_WIDTH / 2, DESIGN_HEIGHT / 2));
    label->setColor(Color3B(255, 215, 0));
    this->addChild(label, 1000);
}

void CardGameScene::showNoMovesPopup() {
    auto label = Label::createWithSystemFont("NO MOVES - GAME OVER", "Arial", 40);
    label->setPosition(Vec2(DESIGN_WIDTH / 2, DESIGN_HEIGHT / 2 + 200));
    label->setColor(Color3B(255, 80, 80));
    this->addChild(label, 1000);

    auto sub = Label::createWithSystemFont("Press UNDO to try again", "Arial", 24);
    sub->setPosition(Vec2(DESIGN_WIDTH / 2, DESIGN_HEIGHT / 2 + 150));
    sub->setColor(Color3B(200, 200, 200));
    this->addChild(sub, 1000);
}

void CardGameScene::shakeCard(int cardId) {
    auto it = _cardSprites.find(cardId);
    if (it == _cardSprites.end()) return;
    Node* s = it->second;
    auto orig = s->getPosition();
    float dur = 0.04f;
    float dist = 8.0f;
    auto m1 = MoveTo::create(dur, Vec2(orig.x - dist, orig.y));
    auto m2 = MoveTo::create(dur, Vec2(orig.x + dist, orig.y));
    auto m3 = MoveTo::create(dur, Vec2(orig.x - dist, orig.y));
    auto m4 = MoveTo::create(dur, orig);
    s->runAction(Sequence::create(m1, m2, m3, m4, nullptr));
}

void CardGameScene::setInputBlocked(bool blocked) {
    _touchListener->setEnabled(!blocked);
    _undoBtn->setEnabled(!blocked);
}
