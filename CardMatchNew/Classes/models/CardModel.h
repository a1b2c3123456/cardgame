#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"

class CardModel
{
public:
    CardModel();
    ~CardModel();

    void init(int cardId, int face, int suit, const cocos2d::Vec2& position);

    int getCardId() const { return _cardId; }
    int getFace() const { return _face; }
    int getSuit() const { return _suit; }
    cocos2d::Vec2 getPosition() const { return _position; }

    void setPosition(const cocos2d::Vec2& pos) { _position = pos; }

    bool canMatchWith(const CardModel* other) const;
    std::string getCardName() const;  // 确认这个方法存在

private:
    int _cardId;
    int _face;
    int _suit;
    cocos2d::Vec2 _position;
};

#endif