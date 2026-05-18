#include "LevelSelectScene.h"
#include "controllers/GameController.h"

USING_NS_CC;

Scene* LevelSelectScene::createScene()
{
    auto scene = Scene::create();
    auto layer = LevelSelectScene::create();
    scene->addChild(layer);
    return scene;
}

bool LevelSelectScene::init()
{
    if (!Layer::init()) return false;

    // 背景
    auto bg = LayerColor::create(Color4B(0, 50, 100, 255), 1080, 2080);
    this->addChild(bg);

    // 标题
    auto title = Label::createWithTTF("Card Match Game", "fonts/Marker Felt.ttf", 48);
    title->setPosition(Vec2(540, 1800));
    title->setColor(Color3B::WHITE);
    this->addChild(title);

    // 副标题
    auto subtitle = Label::createWithTTF("Select Level", "fonts/Marker Felt.ttf", 32);
    subtitle->setPosition(Vec2(540, 1650));
    subtitle->setColor(Color3B::YELLOW);
    this->addChild(subtitle);

    createLevelButtons();

    return true;
}

void LevelSelectScene::createLevelButtons()
{
    // 关卡按钮位置
    Vec2 positions[] = {
        Vec2(540, 1400),
        Vec2(540, 1200),
        Vec2(540, 1000),
        Vec2(540, 800),
        Vec2(540, 600)
    };

    for (int i = 0; i < 5; i++)
    {
        char title[20];
        sprintf(title, "Level %d", i + 1);

        auto btn = ui::Button::create();
        btn->setTouchEnabled(true);
        btn->setContentSize(Size(300, 80));
        btn->setPosition(positions[i]);
        btn->setTitleText(title);
        btn->setTitleFontSize(32);
        btn->setTitleColor(Color3B::WHITE);
        btn->setColor(Color3B(0, 100, 0));
        btn->addClickEventListener([this, i](Ref*) {
            CCLOG("Button %d clicked!", i + 1);  // 添加日志
            onLevelSelected(i + 1);
            });
        this->addChild(btn);
        _buttons[i] = btn;

        // 添加关卡描述
        auto desc = Label::createWithTTF("Click to start", "fonts/Marker Felt.ttf", 20);
        desc->setPosition(Vec2(540, positions[i].y - 50));
        desc->setColor(Color3B(200, 200, 200));
        this->addChild(desc);
    }
}

void LevelSelectScene::onLevelSelected(int levelId)
{
    CCLOG("=== Level %d selected, starting game ===", levelId);

    // 创建游戏控制器
    GameController* controller = new GameController();
    if (!controller->init(levelId))
    {
        CCLOG("Failed to start level %d", levelId);
        delete controller;
        return;
    }

    // 切换场景
    auto scene = controller->getScene();
    Director::getInstance()->replaceScene(scene);
}