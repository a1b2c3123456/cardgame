#ifndef __CARD_GENERATOR_H__
#define __CARD_GENERATOR_H__

#include "cocos2d.h"
#include <vector>

class CardModel;

class CardGenerator
{
public:
    static CardGenerator* getInstance();

    // 生成随机卡牌
    CardModel* generateRandomCard(int& cardId);

    // 生成指定数量的随机备用牌
    void generateStackCards(int count, std::vector<CardModel*>& outCards, int& cardId);

    // 检查卡牌是否重复
    bool isCardUsed(int face, int suit) const;
    void clearUsedCards();

private:
    CardGenerator() {}
    static CardGenerator* _instance;
    std::vector<std::pair<int, int>> _usedCards;
};

#endif