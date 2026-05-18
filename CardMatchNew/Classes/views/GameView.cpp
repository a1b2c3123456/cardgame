#include "GameView.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "views/CardView.h"

USING_NS_CC;

GameView* GameView::create(GameModel* model)
{
    GameView* ret = new GameView();
    if (ret && ret->init(model))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool GameView::init(GameModel* model)
{
    if (!Layer::init()) return false;

    _gameModel = model;
    _cardViews.clear();
    _undoStack.clear();

    // 背景
    auto bg = LayerColor::create(Color4B(0, 60, 40, 255), 1080, 2080);
    this->addChild(bg);

    // 标题
    auto title = Label::createWithTTF("CARD MATCH GAME", "fonts/Marker Felt.ttf", 42);
    title->setPosition(Vec2(540, 1950));
    title->setColor(Color3B(255, 215, 0));
    this->addChild(title);

    // 消息标签
    _msgLabel = Label::createWithTTF("", "fonts/Marker Felt.ttf", 24);
    _msgLabel->setPosition(Vec2(540, 1825));
    _msgLabel->setColor(Color3B(255, 255, 200));
    this->addChild(_msgLabel);

    // 底牌区域
    auto bottomTitle = Label::createWithTTF("BOTTOM CARD", "fonts/Marker Felt.ttf", 22);
    bottomTitle->setPosition(Vec2(540, 1580));
    bottomTitle->setColor(Color3B(200, 200, 100));
    this->addChild(bottomTitle);

    updateBottomDisplay();

    // 桌面牌区域
    auto playTitle = Label::createWithTTF("PLAYFIELD CARDS", "fonts/Marker Felt.ttf", 24);
    playTitle->setPosition(Vec2(540, 1180));
    playTitle->setColor(Color3B(200, 200, 100));
    this->addChild(playTitle);

    initPlayfieldCards();

    // 备用牌堆区域
    auto stackTitle = Label::createWithTTF("STACK CARDS", "fonts/Marker Felt.ttf", 20);
    stackTitle->setPosition(Vec2(540, 230));
    stackTitle->setColor(Color3B(200, 200, 100));
    this->addChild(stackTitle);

    _stackLabel = Label::createWithTTF("", "fonts/Marker Felt.ttf", 28);
    _stackLabel->setPosition(Vec2(540, 180));
    _stackLabel->setColor(Color3B(255, 255, 255));
    this->addChild(_stackLabel);
    updateStackDisplay();

  

    return true;
}

void GameView::initPlayfieldCards()
{
    float startX = 250;
    float startY = 1050;
    float colSpacing = 180;
    float rowSpacing = 160;
    int cols = 4;
    int idx = 0;

    for (auto slot : _gameModel->getSlots())
    {
        if (!slot->mainCard) continue;

        int row = idx / cols;
        int col = idx % cols;
        float x = startX + col * colSpacing;
        float y = startY - row * rowSpacing;

        slot->mainCard->setPosition(Vec2(x, y));

        CardView* cv = CardView::create(slot->mainCard);
        cv->setPosition(Vec2(x, y));
        cv->setTag(idx);
        this->addChild(cv);
        _cardViews.push_back(cv);

        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [this, cv](Touch* t, Event* e) -> bool {
            Vec2 pos = cv->getParent()->convertToNodeSpace(t->getLocation());
            if (cv->getBoundingBox().containsPoint(pos))
            {
                onCardClick(cv);
                return true;
            }
            return false;
            };
        Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, cv);
        idx++;
    }
}

void GameView::setPlayfieldCallback(std::function<void(CardView*)> cb)
{
    _playfieldCallback = cb;
}

void GameView::setBottomCallback(std::function<void()> cb)
{
    _bottomCallback = cb;
}

void GameView::setUndoCallback(std::function<void()> cb)
{
    _undoCallback = cb;
}

void GameView::onCardClick(CardView* cv)
{
    if (_playfieldCallback) _playfieldCallback(cv);
}

void GameView::onBottomClick()
{
    if (_bottomCallback) _bottomCallback();
}

void GameView::onUndoClick()
{
    if (_undoCallback) _undoCallback();
}

void GameView::updateBottomDisplay()
{
    if (_bottomView)
    {
        _bottomView->removeFromParent();
        _bottomView = nullptr;
    }

    CardModel* bc = _gameModel->getBottomCard();
    if (!bc) return;

    _bottomView = CardView::create(bc);
    _bottomView->setPosition(Vec2(540, 1450));
    this->addChild(_bottomView);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* t, Event* e) -> bool {
        if (!_bottomView) return false;
        Vec2 pos = _bottomView->getParent()->convertToNodeSpace(t->getLocation());
        if (_bottomView->getBoundingBox().containsPoint(pos))
        {
            onBottomClick();
            return true;
        }
        return false;
        };
    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, _bottomView);
}

void GameView::updateStackDisplay()
{
    _stackLabel->setString(std::to_string(_gameModel->getGlobalStackCount()) + " cards left");
}

void GameView::showMessage(const std::string& msg)
{
    _msgLabel->setString(msg);
    auto seq = Sequence::create(DelayTime::create(1.5f), CallFunc::create([this]() { _msgLabel->setString(""); }), nullptr);
    _msgLabel->runAction(seq);
}

void GameView::recordUndo(std::function<void()> undoFunc)
{
    _undoStack.push_back(undoFunc);
}

void GameView::refreshPlayfieldCards()
{
    // 清除所有现有桌面牌视图
    for (auto cv : _cardViews)
    {
        if (cv && cv->getParent())
        {
            cv->removeFromParent();
        }
    }
    _cardViews.clear();

    // 根据数据模型重新创建所有桌面牌视图
    float startX = 250;
    float startY = 1050;
    float colSpacing = 180;
    float rowSpacing = 160;
    int cols = 4;
    int idx = 0;

    for (auto slot : _gameModel->getSlots())
    {
        if (!slot->mainCard) continue;

        int row = idx / cols;
        int col = idx % cols;
        float x = startX + col * colSpacing;
        float y = startY - row * rowSpacing;
        slot->mainCard->setPosition(Vec2(x, y));

        CardView* cv = CardView::create(slot->mainCard);
        cv->setPosition(Vec2(x, y));
        cv->setTag(idx);
        this->addChild(cv);
        _cardViews.push_back(cv);

        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        listener->onTouchBegan = [this, cv](Touch* t, Event* e) -> bool {
            Vec2 pos = cv->getParent()->convertToNodeSpace(t->getLocation());
            if (cv->getBoundingBox().containsPoint(pos))
            {
                onCardClick(cv);
                return true;
            }
            return false;
            };
        Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, cv);
        idx++;
    }
}

void GameView::replacePlayfieldCard(CardView* oldCardView, CardModel* newCardModel)
{
    auto it = std::find(_cardViews.begin(), _cardViews.end(), oldCardView);
    if (it == _cardViews.end()) return;

    int index = std::distance(_cardViews.begin(), it);
    Vec2 oldPos = oldCardView->getPosition();

    oldCardView->removeFromParent();

    CardView* newCardView = CardView::create(newCardModel);
    newCardView->setPosition(oldPos);
    this->addChild(newCardView);

    _cardViews[index] = newCardView;

    // ========== 设置正确的 tag ==========
    newCardView->setTag(index);

    // 为新牌绑定触摸事件
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this, newCardView](Touch* t, Event* e) -> bool {
        Vec2 pos = newCardView->getParent()->convertToNodeSpace(t->getLocation());
        if (newCardView->getBoundingBox().containsPoint(pos))
        {
            onCardClick(newCardView);
            return true;
        }
        return false;
        };
    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, newCardView);

    // ========== 重新设置所有剩余卡牌的 tag ==========
    for (int i = 0; i < (int)_cardViews.size(); i++)
    {
        _cardViews[i]->setTag(i);
    }
}

void GameView::removeCardView(CardView* cardView)
{
    auto it = std::find(_cardViews.begin(), _cardViews.end(), cardView);
    if (it != _cardViews.end())
    {
        _cardViews.erase(it);
    }
    cardView->removeFromParent();

    // ========== 重新设置所有剩余卡牌的 tag ==========
    for (int i = 0; i < (int)_cardViews.size(); i++)
    {
        _cardViews[i]->setTag(i);
    }
}