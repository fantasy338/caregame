#include "AppDelegate.h"
#include "CardGameScene.h"
#include "CardGameController.h"
#include "CardGameModel.h"
#include <ctime>

USING_NS_CC;

static cocos2d::Size designResolutionSize = cocos2d::Size(1080, 2080);

AppDelegate::AppDelegate()  {}
AppDelegate::~AppDelegate() {}

void AppDelegate::initGLContextAttrs() {
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    GLView::setGLContextAttrs(glContextAttrs);
}

static int register_all_packages() { return 0; }

bool AppDelegate::applicationDidFinishLaunching() {
    auto director = Director::getInstance();
    auto glview   = director->getOpenGLView();

    if (!glview) {
        glview = GLViewImpl::createWithRect("CardGame",
                    cocos2d::Rect(0, 0, 1080, 2080), 0.5f);
        director->setOpenGLView(glview);
    }

    glview->setDesignResolutionSize(1080, 2080, ResolutionPolicy::FIXED_WIDTH);

    director->setDisplayStats(true);
    director->setAnimationInterval(1.0f / 60);

    register_all_packages();

    // ---- build MVC ----
    auto* model      = new CardGameModel();
    auto* controller = new CardGameController();

    srand((unsigned)time(nullptr));
    model->generateFullDeck();
    model->shuffleAndDeal(10, 42);       // 10 table, 42 stock after deal

    // draw first hand card from stock
    if (model->isHandEmpty() && !model->isStockEmpty()) {
        Card c = model->stockPile.back();
        model->stockPile.pop_back();
        c.owner    = CardOwner::HandPile;
        c.position = model->handTopPos();
        c.covered  = false;
        model->handPile.push_back(c);
    }

    auto* gameScene = CardGameScene::createScene(model);
    controller->init(model, gameScene);

    director->runWithScene(gameScene);
    return true;
}

void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();
}
