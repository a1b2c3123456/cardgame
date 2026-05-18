/**
 * @file GameController.h
 * @brief 游戏控制器头文件
 * 职责：协调 Model 和 View，处理游戏业务逻辑
 */

#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include <vector>
#include <functional>

 // 前向声明
class GameModel;
class GameView;
class CardView;
class CardModel;
struct PlayfieldSlot;  // 前向声明

class GameController
{
public:
    GameController();
    ~GameController();

    /**
     * 初始化游戏控制器
     * @param levelId 关卡ID（1-5）
     * @return 初始化是否成功
     */
    bool init(int levelId);

    /**
     * 获取游戏场景
     * @return 游戏场景指针
     */
    cocos2d::Scene* getScene();
    void addSlot(PlayfieldSlot* slot);
private:
    // UI 创建
    void createMenuButton();
    void createUndoButton();

    // 游戏逻辑
    void onPlayfieldCardClick(CardView* cardView);
    void onBottomCardClick();
    void onUndoClick();
    bool checkNoMovesLeft();
    void createDefaultBottomCard();
    void showVictory();
    void showGameOver();

    // 匹配相关
    void processMatch(CardView* cardView, PlayfieldSlot* slot,
        CardModel* clicked, CardModel* bottom);
    void executeMatch(CardView* cardView, PlayfieldSlot* slot,
        CardModel* clicked, CardModel* bottom,
        const cocos2d::Vec2& clickedPos);
    void replaceCardInSlot(CardView* cardView, PlayfieldSlot* slot,
        const cocos2d::Vec2& clickedPos);
    void removeSlot(CardView* cardView, PlayfieldSlot* slot);

    // Undo 相关
    void recordUndoStep(CardView* cardView, PlayfieldSlot* slot,
        CardModel* clicked, CardModel* bottom,
        const cocos2d::Vec2& clickedPos);
    void restoreMatch(int slotIndex, int clickedId, int clickedFace, int clickedSuit,
        const cocos2d::Vec2& clickedPos, int bottomFace, int bottomSuit,
        const std::vector<CardModel*>& savedStack);
    void restoreDraw(int oldFace, int oldSuit, int newFace, int newSuit);

    // 成员变量
    GameModel* _gameModel;                      ///< 游戏数据模型
    GameView* _gameView;                        ///< 游戏视图
    cocos2d::Scene* _scene;                    ///< 游戏场景
    int _currentLevel;                          ///< 当前关卡
    std::vector<std::function<void()>> _undoStack;  ///< 撤销步骤栈
};

#endif