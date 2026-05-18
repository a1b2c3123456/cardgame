#include "FailScene.h"
#include "controllers/GameController.h"
#include "views/LevelSelectScene.h"

USING_NS_CC;

FailScene* FailScene::create(int levelId)
{
    FailScene* ret = new FailScene();
    if (ret && ret->init(levelId))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

Scene* FailScene::createScene(int levelId)
{
    auto scene = Scene::create();
    auto layer = FailScene::create(levelId);
    scene->addChild(layer);
    return scene;
}

bool FailScene::init(int levelId)
{
    if (!Layer::init()) return false;

    _levelId = levelId;

    // 背景（暗红色）
    auto bg = LayerColor::create(Color4B(60, 30, 30, 255), 1080, 2080);
    this->addChild(bg);

    // 失败标题
    auto title = Label::createWithTTF("GAME OVER", "fonts/Marker Felt.ttf", 72);
    title->setPosition(Vec2(540, 1500));
    title->setColor(Color3B(200, 50, 50));
    this->addChild(title);

    // 关卡信息
    char levelText[50];
    sprintf(levelText, "Level %d Failed!", _levelId);
    auto levelLabel = Label::createWithTTF(levelText, "fonts/Marker Felt.ttf", 36);
    levelLabel->setPosition(Vec2(540, 1300));
    levelLabel->setColor(Color3B(255, 255, 255));
    this->addChild(levelLabel);

    // 失败信息
    auto message = Label::createWithTTF("No more moves available!", "fonts/Marker Felt.ttf", 28);
    message->setPosition(Vec2(540, 1100));
    message->setColor(Color3B(200, 200, 100));
    this->addChild(message);

    // 重试按钮
    auto retryBtn = ui::Button::create();
    retryBtn->setTouchEnabled(true);
    retryBtn->setContentSize(Size(250, 70));
    retryBtn->setPosition(Vec2(540, 800));
    retryBtn->setTitleText("RETRY");
    retryBtn->setTitleFontSize(28);
    retryBtn->setTitleColor(Color3B::WHITE);
    retryBtn->setColor(Color3B(0, 100, 0));
    retryBtn->addClickEventListener([this](Ref*) {
        onRetry();
        });
    this->addChild(retryBtn);

    // 返回菜单按钮
    auto menuBtn = ui::Button::create();
    menuBtn->setTouchEnabled(true);
    menuBtn->setContentSize(Size(250, 70));
    menuBtn->setPosition(Vec2(540, 680));
    menuBtn->setTitleText("BACK TO MENU");
    menuBtn->setTitleFontSize(28);
    menuBtn->setTitleColor(Color3B::WHITE);
    menuBtn->setColor(Color3B(100, 100, 100));
    menuBtn->addClickEventListener([this](Ref*) {
        onBackToMenu();
        });
    this->addChild(menuBtn);

    return true;
}

void FailScene::onRetry()
{
    GameController* controller = new GameController();
    if (controller->init(_levelId))
    {
        Director::getInstance()->replaceScene(controller->getScene());
    }
    else
    {
        CCLOG("Failed to retry level %d", _levelId);
        onBackToMenu();
    }
}

void FailScene::onBackToMenu()
{
    auto scene = LevelSelectScene::createScene();
    Director::getInstance()->replaceScene(scene);
}