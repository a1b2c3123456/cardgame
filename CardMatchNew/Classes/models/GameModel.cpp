/**
 * @file GameModel.cpp
 * @brief 游戏数据模型实现
 * 负责管理所有游戏数据：桌面牌槽位、底牌、全局备用牌堆
 */

#include "GameModel.h"
#include "CardModel.h"

 // ============================================================================
 // 构造函数与析构函数
 // ============================================================================

GameModel::GameModel() : _bottomCard(nullptr)
{
}

GameModel::~GameModel()
{
    clear();
}

/**
 * 清空所有游戏数据，释放内存
 */
void GameModel::clear()
{
    // 删除所有桌面牌槽位及其卡牌
    for (auto slot : _slots)
    {
        if (slot->mainCard) delete slot->mainCard;
        for (auto card : slot->stack) delete card;
        delete slot;
    }
    _slots.clear();

    // 删除底牌
    if (_bottomCard) delete _bottomCard;

    // 删除全局备用牌堆
    for (auto card : _globalStackCards) delete card;
    _globalStackCards.clear();

    _bottomCard = nullptr;
}

// ============================================================================
// 桌面牌槽位管理
// ============================================================================

/**
 * 添加一个桌面牌槽位到末尾
 * @param slot 要添加的槽位指针
 */
void GameModel::addSlot(PlayfieldSlot* slot)
{
    if (slot) _slots.push_back(slot);
}

/**
 * 获取指定索引的槽位
 * @param index 槽位索引
 * @return 槽位指针，索引无效时返回nullptr
 */
PlayfieldSlot* GameModel::getSlot(int index)
{
    if (index >= 0 && index < (int)_slots.size())
        return _slots[index];
    return nullptr;
}

/**
 * 移除指定索引的槽位（同时释放内存）
 * @param index 要移除的槽位索引
 */
void GameModel::removeSlot(int index)
{
    if (index >= 0 && index < (int)_slots.size())
    {
        PlayfieldSlot* slot = _slots[index];
        // 释放主牌内存
        if (slot->mainCard) delete slot->mainCard;
        // 释放备用牌堆内存
        for (auto card : slot->stack) delete card;
        delete slot;
        _slots.erase(_slots.begin() + index);
    }
}

/**
 * 在指定位置插入槽位
 * @param index 插入位置
 * @param slot 要插入的槽位指针
 */
void GameModel::insertSlot(int index, PlayfieldSlot* slot)
{
    if (!slot) return;
    if (index >= 0 && index <= (int)_slots.size())
    {
        _slots.insert(_slots.begin() + index, slot);
    }
    else
    {
        _slots.push_back(slot);
    }
    CCLOG("Inserted slot at index %d, total slots: %d", index, (int)_slots.size());
}

/**
 * 从指定槽位的备用牌堆中抽一张牌替换主牌
 * @param slotIndex 槽位索引
 * @return 是否成功替换
 */
bool GameModel::replaceMainCardFromStack(int slotIndex)
{
    PlayfieldSlot* slot = getSlot(slotIndex);
    if (!slot) return false;
    if (slot->stack.empty()) return false;

    CardModel* newCard = slot->stack.back();
    slot->stack.pop_back();

    if (slot->mainCard) delete slot->mainCard;
    slot->mainCard = newCard;
    return true;
}

// ============================================================================
// 底牌管理
// ============================================================================

/**
 * 设置底牌（手牌区顶部牌）
 * @param card 新的底牌指针，会释放旧的底牌内存
 */
void GameModel::setBottomCard(CardModel* card)
{
    if (_bottomCard && _bottomCard != card) delete _bottomCard;
    _bottomCard = card;
}

// ============================================================================
// 全局备用牌堆管理（用于抽底牌）
// ============================================================================

/**
 * 添加卡牌到全局备用牌堆
 * @param card 要添加的卡牌指针
 */
void GameModel::addGlobalStackCard(CardModel* card)
{
    if (card) _globalStackCards.push_back(card);
}

/**
 * 从全局备用牌堆抽一张牌（从末尾取出）
 * @return 抽出的卡牌指针，堆为空时返回nullptr
 */
CardModel* GameModel::popGlobalStackCard()
{
    if (_globalStackCards.empty()) return nullptr;
    CardModel* card = _globalStackCards.back();
    _globalStackCards.pop_back();
    return card;
}

// ============================================================================
// 工具方法
// ============================================================================

/**
 * 根据卡牌ID查找卡牌
 * @param cardId 卡牌ID
 * @return 找到的卡牌指针，未找到返回nullptr
 */
CardModel* GameModel::findCardById(int cardId)
{
    // 在桌面牌槽位中查找
    for (auto slot : _slots)
    {
        if (slot->mainCard && slot->mainCard->getCardId() == cardId) return slot->mainCard;
        for (auto card : slot->stack)
            if (card && card->getCardId() == cardId) return card;
    }
    // 在全局备用牌堆中查找
    for (auto card : _globalStackCards)
        if (card && card->getCardId() == cardId) return card;
    // 检查底牌
    if (_bottomCard && _bottomCard->getCardId() == cardId) return _bottomCard;
    return nullptr;
}