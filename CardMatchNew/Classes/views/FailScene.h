#ifndef __FAIL_SCENE_H__
#define __FAIL_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class FailScene : public cocos2d::Layer
{
public:
    static FailScene* create(int levelId);
    static cocos2d::Scene* createScene(int levelId);
    virtual bool init(int levelId);

private:
    void onRetry();
    void onBackToMenu();

    int _levelId;
};

#endif