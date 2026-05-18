#ifndef __STACK_CONTROLLER_H__
#define __STACK_CONTROLLER_H__

#include "cocos2d.h"

class GameModel;
class GameView;

class StackController
{
public:
    StackController();
    ~StackController();

    bool init(GameModel* model, GameView* view);
    void initView();

    /** 处理抽牌 */
    bool drawCard();

    /** 刷新视图 */
    void refreshView();

private:
    GameModel* _gameModel;
    GameView* _gameView;
};

#endif