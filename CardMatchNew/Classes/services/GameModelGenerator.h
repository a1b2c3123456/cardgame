#ifndef __GAME_MODEL_GENERATOR_H__
#define __GAME_MODEL_GENERATOR_H__

#include "cocos2d.h"
#include <vector>

class GameModel;

class GameModelGenerator
{
public:
    static GameModelGenerator* getInstance();

    /** 从关卡配置生成 GameModel（只打乱，不创建新卡牌） */
    bool generateGameModel(int levelId, GameModel* outModel);

    /** 打乱桌面牌顺序 */
    void shufflePlayfieldCards(GameModel* model);

    /** 打乱备用牌顺序 */
    void shuffleStackCards(GameModel* model);

private:
    GameModelGenerator();
    ~GameModelGenerator();

    static GameModelGenerator* _instance;
};

#endif