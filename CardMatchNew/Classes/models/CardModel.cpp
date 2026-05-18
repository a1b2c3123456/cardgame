#include "CardModel.h"
#include <cmath>
CardModel::CardModel()
    : _cardId(-1), _face(-1), _suit(-1), _position(cocos2d::Vec2::ZERO)
{
}

CardModel::~CardModel()
{
}

void CardModel::init(int cardId, int face, int suit, const cocos2d::Vec2& position)
{
    _cardId = cardId;
    _face = face;
    _suit = suit;
    _position = position;
}

bool CardModel::canMatchWith(const CardModel* other) const
{
    if (!other) return false;
    int diff = std::abs(_face - other->_face);
    return diff == 1;
}

std::string CardModel::getCardName() const
{
    std::string faceStr;
    switch (_face)
    {
    case 1: faceStr = "A"; break;
    case 11: faceStr = "J"; break;
    case 12: faceStr = "Q"; break;
    case 13: faceStr = "K"; break;
    default: faceStr = std::to_string(_face); break;
    }

    // 使用英文字母代替花色
    std::string suitStr;
    switch (_suit)
    {
    case 0: suitStr = "C"; break;  // Clubs 梅花
    case 1: suitStr = "D"; break;  // Diamonds 方块
    case 2: suitStr = "H"; break;  // Hearts 红桃
    case 3: suitStr = "S"; break;  // Spades 黑桃
    default: suitStr = ""; break;
    }

    return suitStr + faceStr;
}