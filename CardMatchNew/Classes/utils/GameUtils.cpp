#include "GameUtils.h"

std::string GameUtils::cardName(int face, int suit)
{
    return suitSymbol(suit) + faceSymbol(face);
}

std::string GameUtils::suitSymbol(int suit)
{
    switch (suit)
    {
    case 0: return "♣";
    case 1: return "♦";
    case 2: return "♥";
    case 3: return "♠";
    default: return "";
    }
}

std::string GameUtils::faceSymbol(int face)
{
    switch (face)
    {
    case 1: return "A";
    case 11: return "J";
    case 12: return "Q";
    case 13: return "K";
    default: return std::to_string(face);
    }
}

int GameUtils::randomInt(int min, int max)
{
    return min + rand() % (max - min + 1);
}

bool GameUtils::isPointInRect(const cocos2d::Vec2& point, const cocos2d::Rect& rect)
{
    return rect.containsPoint(point);
}