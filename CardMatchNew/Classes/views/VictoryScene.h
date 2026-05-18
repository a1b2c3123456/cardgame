#ifndef __VICTORY_SCENE_H__
#define __VICTORY_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class VictoryScene : public cocos2d::Layer
{
public:
    static VictoryScene* create(int levelId);
    static cocos2d::Scene* createScene(int levelId);
    virtual bool init(int levelId);

private:
    void onNextLevel();
    void onBackToMenu();

    int _levelId;
};

#endif