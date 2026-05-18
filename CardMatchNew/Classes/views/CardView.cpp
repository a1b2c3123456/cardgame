#include "CardView.h"
#include "models/CardModel.h"

USING_NS_CC;

CardView* CardView::create(CardModel* model)
{
    CardView* ret = new CardView();
    if (ret && ret->init(model))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool CardView::init(CardModel* model)
{
    if (!Node::init()) return false;

    _model = model;

    // 卡牌背景（白色带阴影效果）
    _background = LayerColor::create(Color4B(250, 250, 255, 255), 85, 115);
    _background->setPosition(0, 0);
    this->addChild(_background);

    // 卡牌边框（根据花色不同颜色）
    Color4B borderColor;
    switch (_model->getSuit())
    {
    case 0: borderColor = Color4B(0, 0, 0, 255); break;      // 梅花 - 黑色
    case 1: borderColor = Color4B(200, 50, 50, 255); break;  // 方块 - 红色
    case 2: borderColor = Color4B(200, 50, 50, 255); break;  // 红桃 - 红色
    case 3: borderColor = Color4B(0, 0, 0, 255); break;      // 黑桃 - 黑色
    default: borderColor = Color4B(100, 100, 100, 255); break;
    }

    auto border = LayerColor::create(borderColor, 85, 115);
    border->setPosition(0, 0);
    this->addChild(border, -1);

    // 卡牌内边框（白色）
    auto innerBorder = LayerColor::create(Color4B(240, 240, 250, 255), 75, 105);
    innerBorder->setPosition(5, 5);
    this->addChild(innerBorder, -1);

    // 卡牌文字（根据花色设置颜色）
    _label = Label::createWithTTF(_model->getCardName(), "arial.ttf", 30);
    if (_label)
    {
        _label->setPosition(42, 57);

        // 红桃和方块用红色，梅花和黑桃用黑色
        if (_model->getSuit() == 1 || _model->getSuit() == 2)
            _label->setColor(Color3B(200, 50, 50));  // 红色
        else
            _label->setColor(Color3B(0, 0, 0));       // 黑色

        _background->addChild(_label);
    }

    this->setContentSize(Size(85, 115));
    this->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->setPosition(_model->getPosition());

    return true;
}

void CardView::setSelected(bool selected)
{
    if (selected)
        _background->setColor(Color3B(255, 255, 150));
    else
        _background->setColor(Color3B(250, 250, 255));
}

void CardView::moveTo(const Vec2& position, float duration)
{
    auto move = MoveTo::create(duration, position);
    auto scale = ScaleTo::create(duration, 1.05f);
    auto spawn = Spawn::create(move, scale, nullptr);
    auto callback = CallFunc::create([this]() {
        this->setScale(1.0f);
        });
    this->runAction(Sequence::create(spawn, callback, nullptr));
    _model->setPosition(position);
}