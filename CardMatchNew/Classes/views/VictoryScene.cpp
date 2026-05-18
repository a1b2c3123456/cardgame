#include "VictoryScene.h"
#include "controllers/GameController.h"
#include "views/LevelSelectScene.h"

USING_NS_CC;

VictoryScene* VictoryScene::create(int levelId)
{
    VictoryScene* ret = new VictoryScene();
    if (ret && ret->init(levelId))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

Scene* VictoryScene::createScene(int levelId)
{
    auto scene = Scene::create();
    auto layer = VictoryScene::create(levelId);
    scene->addChild(layer);
    return scene;
}

bool VictoryScene::init(int levelId)
{
    if (!Layer::init()) return false;

    _levelId = levelId;

    // 背景
    auto bg = LayerColor::create(Color4B(50, 40, 20, 255), 1080, 2080);
    this->addChild(bg);

    // 胜利标题
    auto title = Label::createWithTTF("VICTORY!", "fonts/Marker Felt.ttf", 72);
    title->setPosition(Vec2(540, 1500));
    title->setColor(Color3B(255, 215, 0));
    this->addChild(title);

    // 关卡完成信息
    char levelText[50];
    sprintf(levelText, "Level %d Completed!", _levelId);
    auto levelLabel = Label::createWithTTF(levelText, "fonts/Marker Felt.ttf", 36);
    levelLabel->setPosition(Vec2(540, 1300));
    levelLabel->setColor(Color3B(255, 255, 255));
    this->addChild(levelLabel);

    // 祝贺文字
    auto congrats = Label::createWithTTF("Congratulations!", "fonts/Marker Felt.ttf", 28);
    congrats->setPosition(Vec2(540, 1100));
    congrats->setColor(Color3B(200, 200, 100));
    this->addChild(congrats);

    // 星星装饰
    for (int i = 0; i < 5; i++)
    {
        auto star = Label::createWithTTF("★", "fonts/Marker Felt.ttf", 40);
        star->setPosition(Vec2(300 + i * 120, 900));
        star->setColor(Color3B(255, 215, 0));
        this->addChild(star);
    }

    // 下一关按钮
    auto nextBtn = ui::Button::create();
    nextBtn->setTouchEnabled(true);
    nextBtn->setContentSize(Size(250, 70));
    nextBtn->setPosition(Vec2(540, 700));
    nextBtn->setTitleText("NEXT LEVEL");
    nextBtn->setTitleFontSize(28);
    nextBtn->setTitleColor(Color3B::WHITE);
    nextBtn->setColor(Color3B(0, 100, 0));
    nextBtn->addClickEventListener([this](Ref*) {
        onNextLevel();
        });
    this->addChild(nextBtn);

    // 返回菜单按钮
    auto menuBtn = ui::Button::create();
    menuBtn->setTouchEnabled(true);
    menuBtn->setContentSize(Size(250, 70));
    menuBtn->setPosition(Vec2(540, 580));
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

void VictoryScene::onNextLevel()
{
    int nextLevel = _levelId + 1;
    if (nextLevel > 5) nextLevel = 1;

    GameController* controller = new GameController();
    if (controller->init(nextLevel))
    {
        Director::getInstance()->replaceScene(controller->getScene());
    }
    else
    {
        CCLOG("Failed to load level %d", nextLevel);
        onBackToMenu();
    }
}

void VictoryScene::onBackToMenu()
{
    auto scene = LevelSelectScene::createScene();
    Director::getInstance()->replaceScene(scene);
}