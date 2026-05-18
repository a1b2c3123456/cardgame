#ifndef __LEVEL_SELECT_SCENE_H__
#define __LEVEL_SELECT_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"

class LevelSelectScene : public cocos2d::Layer
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init();
    CREATE_FUNC(LevelSelectScene);

private:
    void onLevelSelected(int levelId);
    void createLevelButtons();

    cocos2d::ui::Button* _buttons[5];  // 支持5个关卡
};

#endif