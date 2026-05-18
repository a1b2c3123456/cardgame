#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "cocos2d.h"

class GameModel;

class LevelConfigLoader
{
public:
    static bool loadLevel(int levelId, GameModel* outModel);
};

#endif