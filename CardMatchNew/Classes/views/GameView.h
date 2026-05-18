#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include <vector>
#include <functional>
#include "ui/CocosGUI.h"
class GameModel;
class CardModel;
class CardView;
class GameController;  // 前向声明

class GameView : public cocos2d::Layer
{
    friend class GameController;  // 允许 GameController 访问私有成员

public:
    static GameView* create(GameModel* model);
    virtual bool init(GameModel* model);

    void setPlayfieldCallback(std::function<void(CardView*)> callback);
    void setBottomCallback(std::function<void()> callback);
    void setUndoCallback(std::function<void()> callback);
    void refreshPlayfieldCards();
    void updateBottomDisplay();
    void updateStackDisplay();
    void showMessage(const std::string& msg);
    void recordUndo(std::function<void()> undoFunc);
    void replacePlayfieldCard(CardView* oldCardView, CardModel* newCardModel);
    void removeCardView(CardView* cardView);           // 只保留这一个
    void initPlayfieldCards();

private:
    void onCardClick(CardView* cardView);
    void onBottomClick();
    void onUndoClick();

    GameModel* _gameModel;
    std::vector<CardView*> _cardViews;   // 现在 GameController 可以访问
    CardView* _bottomView;
    cocos2d::Label* _msgLabel;
    cocos2d::Label* _stackLabel;
    cocos2d::ui::Button* _undoBtn;
    std::vector<std::function<void()>> _undoStack;

    std::function<void(CardView*)> _playfieldCallback;
    std::function<void()> _bottomCallback;
    std::function<void()> _undoCallback;
};

#endif