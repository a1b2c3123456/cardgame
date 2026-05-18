#ifndef __GAME_UTILS_H__
#define __GAME_UTILS_H__

#include "cocos2d.h"
#include <string>

class GameUtils
{
public:
    // 将点数和花色转换为显示名称
    static std::string cardName(int face, int suit);

    // 获取花色符号
    static std::string suitSymbol(int suit);

    // 获取点数符号
    static std::string faceSymbol(int face);

    // 随机数工具
    static int randomInt(int min, int max);

    // 坐标是否在矩形内
    static bool isPointInRect(const cocos2d::Vec2& point, const cocos2d::Rect& rect);
};

#endif