#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"

class CardModel;

class CardView : public cocos2d::Node
{
public:
    static CardView* create(CardModel* model);
    virtual bool init(CardModel* model);

    void setSelected(bool selected);
    void moveTo(const cocos2d::Vec2& position, float duration);

    CardModel* getModel() const { return _model; }

private:
    CardModel* _model;
    cocos2d::LayerColor* _background;
    cocos2d::Label* _label;
};

#endif