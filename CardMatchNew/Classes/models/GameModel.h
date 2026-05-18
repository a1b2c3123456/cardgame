#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "cocos2d.h"
#include <vector>

class CardModel;

// 桌面牌及其备用牌堆
struct PlayfieldSlot
{
    CardModel* mainCard;           // 当前桌面牌
    std::vector<CardModel*> stack; // 该牌自己的备用牌堆
};

class GameModel
{
public:
    GameModel();
    ~GameModel();

    void clear();

    // 桌面牌槽位
    void addSlot(PlayfieldSlot* slot);
    std::vector<PlayfieldSlot*>& getSlots() { return _slots; }
    PlayfieldSlot* getSlot(int index);
    void removeSlot(int index);
    void insertSlot(int index, PlayfieldSlot* slot);  // 只保留这一个
    int getSlotCount() const { return (int)_slots.size(); }

    // 从指定槽位的备用牌堆抽一张替换主牌
    bool replaceMainCardFromStack(int slotIndex);

    // 底牌（独立的手牌区）
    void setBottomCard(CardModel* card);
    CardModel* getBottomCard() const { return _bottomCard; }

    // 全局备用牌堆（可选，用于抽底牌）
    void addGlobalStackCard(CardModel* card);
    std::vector<CardModel*>& getGlobalStackCards() { return _globalStackCards; }
    CardModel* popGlobalStackCard();
    int getGlobalStackCount() const { return (int)_globalStackCards.size(); }

    // 工具
    CardModel* findCardById(int cardId);

private:
    std::vector<PlayfieldSlot*> _slots;   // 桌面牌槽位
    CardModel* _bottomCard;                // 底牌
    std::vector<CardModel*> _globalStackCards;  // 全局备用牌堆（抽底牌用）
};

#endif