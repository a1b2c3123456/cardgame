#include "GameModelGenerator.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "configs/loaders/LevelConfigLoader.h"
#include <ctime>
#include <cstdlib>

GameModelGenerator* GameModelGenerator::_instance = nullptr;

GameModelGenerator::GameModelGenerator()
{
    srand((unsigned int)time(nullptr));
}

GameModelGenerator::~GameModelGenerator()
{
}

GameModelGenerator* GameModelGenerator::getInstance()
{
    if (!_instance)
    {
        _instance = new GameModelGenerator();
    }
    return _instance;
}

bool GameModelGenerator::generateGameModel(int levelId, GameModel* outModel)
{
    if (!outModel) return false;

    // 先加载基础配置
    if (!LevelConfigLoader::loadLevel(levelId, outModel))
    {
        return false;
    }

    // 可选：打乱顺序
    shufflePlayfieldCards(outModel);
    shuffleStackCards(outModel);

    return true;
}

void GameModelGenerator::shufflePlayfieldCards(GameModel* model)
{
    if (!model) return;

    // 使用新的 Slot 结构
    auto& slots = model->getSlots();
    int size = (int)slots.size();
    for (int i = 0; i < size - 1; i++)
    {
        int j = i + rand() % (size - i);
        PlayfieldSlot* temp = slots[i];
        slots[i] = slots[j];
        slots[j] = temp;
    }
}

void GameModelGenerator::shuffleStackCards(GameModel* model)
{
    if (!model) return;

    // 全局备用牌堆
    auto& cards = model->getGlobalStackCards();
    int size = (int)cards.size();
    for (int i = 0; i < size - 1; i++)
    {
        int j = i + rand() % (size - i);
        CardModel* temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}