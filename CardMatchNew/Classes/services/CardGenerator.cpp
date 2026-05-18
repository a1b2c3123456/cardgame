#include "CardGenerator.h"
#include "models/CardModel.h"
#include <ctime>
#include <cstdlib>

CardGenerator* CardGenerator::_instance = nullptr;

CardGenerator* CardGenerator::getInstance()
{
    if (!_instance)
    {
        _instance = new CardGenerator();
        srand((unsigned int)time(nullptr));
    }
    return _instance;
}

CardModel* CardGenerator::generateRandomCard(int& cardId)
{
    int allFaces[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };
    int allSuits[] = { 0, 1, 2, 3 };

    int face, suit;
    bool isDuplicate;

    do {
        isDuplicate = false;
        face = allFaces[rand() % 13];
        suit = allSuits[rand() % 4];

        for (auto& used : _usedCards)
        {
            if (used.first == face && used.second == suit)
            {
                isDuplicate = true;
                break;
            }
        }
    } while (isDuplicate);

    _usedCards.push_back({ face, suit });

    CardModel* card = new CardModel();
    card->init(cardId++, face, suit, cocos2d::Vec2::ZERO);
    return card;
}

void CardGenerator::generateStackCards(int count, std::vector<CardModel*>& outCards, int& cardId)
{
    for (int i = 0; i < count; i++)
    {
        outCards.push_back(generateRandomCard(cardId));
    }
}

bool CardGenerator::isCardUsed(int face, int suit) const
{
    for (auto& used : _usedCards)
    {
        if (used.first == face && used.second == suit) return true;
    }
    return false;
}

void CardGenerator::clearUsedCards()
{
    _usedCards.clear();
}