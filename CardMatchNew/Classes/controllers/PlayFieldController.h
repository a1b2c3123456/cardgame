#ifndef __PLAY_FIELD_CONTROLLER_H__
#define __PLAY_FIELD_CONTROLLER_H__

#include "cocos2d.h"
#include <vector>

class GameModel;
class GameView;
class CardView;
class CardModel;

class PlayFieldController
{
public:
    PlayFieldController();
    ~PlayFieldController();

    bool init(GameModel* model, GameView* view);
    void initView();

    /** 处理桌面牌点击 */
    bool handleCardClick(CardView* cardView);

    /** 刷新视图 */
    void refreshView();

private:
    GameModel* _gameModel;
    GameView* _gameView;
};

#endif