#include "LevelConfigLoader.h"
#include "models/CardModel.h"
#include "models/GameModel.h"
#include <ctime>
#include <cstdlib>

USING_NS_CC;

bool LevelConfigLoader::loadLevel(int levelId, GameModel* outModel)
{
    if (!outModel) return false;
    outModel->clear();

    srand((unsigned int)time(nullptr));
    int cardId = 1;

    // ========== 根据关卡设置难度 ==========
    int playfieldCount;      // 桌面牌数量
    int stackPerCard;        // 每张桌面牌的备用牌数量
    int globalStackSize;     // 全局备用牌堆大小

    switch (levelId)
    {
    case 1:  // 简单
        playfieldCount = 4;
        stackPerCard = 0;
        globalStackSize = 10;
        break;
    case 2:  // 普通
        playfieldCount = 6;
        stackPerCard = 3;
        globalStackSize = 12;
        break;
    case 3:  // 困难
        playfieldCount = 8;
        stackPerCard = 4;
        globalStackSize = 15;
        break;
    case 4:  // 专家
        playfieldCount = 10;
        stackPerCard = 5;
        globalStackSize = 18;
        break;
    case 5:  // 大师
        playfieldCount = 12;
        stackPerCard = 6;
        globalStackSize = 20;
        break;
    default:
        playfieldCount = 6;
        stackPerCard = 3;
        globalStackSize = 12;
        break;
    }

    CCLOG("=== Level %d: playfield=%d, stackPerCard=%d, globalStack=%d ===",
        levelId, playfieldCount, stackPerCard, globalStackSize);

    // 桌面牌位置（自动排列，最多4列）
    float startX = 250;
    float startY = 1100;
    float colSpacing = 180;
    float rowSpacing = 150;
    int cols = 4;

    for (int i = 0; i < playfieldCount; i++)
    {
        int row = i / cols;
        int col = i % cols;
        float x = startX + col * colSpacing;
        float y = startY - row * rowSpacing;

        PlayfieldSlot* slot = new PlayfieldSlot();

        // 主牌（随机生成）
        int mainFace = 1 + rand() % 13;
        int mainSuit = rand() % 4;
        slot->mainCard = new CardModel();
        slot->mainCard->init(cardId++, mainFace, mainSuit, Vec2(x, y));

        // 该桌面牌的独立备用牌堆（数量随难度增加）
        for (int j = 0; j < stackPerCard; j++)
        {
            int stackFace = 1 + rand() % 13;
            int stackSuit = rand() % 4;
            CardModel* stackCard = new CardModel();
            stackCard->init(cardId++, stackFace, stackSuit, Vec2::ZERO);
            slot->stack.push_back(stackCard);
        }

        outModel->addSlot(slot);
        CCLOG("Slot %d: Main=%s, Stack size=%d",
            i, slot->mainCard->getCardName().c_str(), (int)slot->stack.size());
    }

    // 全局备用牌堆（用于抽底牌，数量随难度增加）
    for (int i = 0; i < globalStackSize; i++)
    {
        int face = 1 + rand() % 13;
        int suit = rand() % 4;
        CardModel* card = new CardModel();
        card->init(cardId++, face, suit, Vec2::ZERO);
        outModel->addGlobalStackCard(card);
    }

    // 设置初始底牌
    if (outModel->getGlobalStackCount() > 0)
    {
        outModel->setBottomCard(outModel->popGlobalStackCard());
    }

    CCLOG("=== Level %d Loaded ===", levelId);
    CCLOG("Playfield slots: %d", outModel->getSlotCount());
    CCLOG("Global stack cards: %d", outModel->getGlobalStackCount());
    CCLOG("Bottom card: %s", outModel->getBottomCard() ? outModel->getBottomCard()->getCardName().c_str() : "null");

    return true;
}