#include "PlayFieldController.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "views/GameView.h"
#include "views/CardView.h"

USING_NS_CC;

PlayFieldController::PlayFieldController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
{
}

PlayFieldController::~PlayFieldController()
{
}

bool PlayFieldController::init(GameModel* model, GameView* view)
{
    _gameModel = model;
    _gameView = view;
    return true;
}

void PlayFieldController::initView()
{
    // 视图已在 GameView 中初始化，这里可以添加额外设置
}

bool PlayFieldController::handleCardClick(CardView* cardView)
{
    if (!cardView || !cardView->getModel()) return false;
    if (!_gameModel || !_gameView) return false;

    CardModel* clickedCard = cardView->getModel();
    CardModel* bottomCard = _gameModel->getBottomCard();

    if (!bottomCard) return false;

    if (clickedCard->canMatchWith(bottomCard))
    {
        // 执行匹配
        _gameModel->setBottomCard(clickedCard);
        cardView->setVisible(false);
        _gameView->updateBottomDisplay();
        _gameView->showMessage("Match success!");
        return true;
    }

    _gameView->showMessage("Need +/-1 to match");
    return false;
}

void PlayFieldController::refreshView()
{
    _gameView->updateBottomDisplay();
    _gameView->updateStackDisplay();
}