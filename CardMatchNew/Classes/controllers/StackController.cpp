#include "StackController.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "views/GameView.h"

USING_NS_CC;

StackController::StackController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
{
}

StackController::~StackController()
{
}

bool StackController::init(GameModel* model, GameView* view)
{
    _gameModel = model;
    _gameView = view;
    return true;
}

void StackController::initView()
{
    _gameView->updateStackDisplay();
}

bool StackController::drawCard()
{
    if (!_gameModel || !_gameView) return false;

    // 修改：使用 popGlobalStackCard 而不是 popStackCard
    CardModel* newCard = _gameModel->popGlobalStackCard();
    if (!newCard)
    {
        _gameView->showMessage("No cards left!");
        return false;
    }

    CardModel* oldBottom = _gameModel->getBottomCard();
    if (oldBottom)
    {
        // 修改：使用 addGlobalStackCard 而不是 addStackCard
        _gameModel->addGlobalStackCard(oldBottom);
    }

    _gameModel->setBottomCard(newCard);
    refreshView();
    _gameView->showMessage("Drew: " + newCard->getCardName());

    return true;
}

void StackController::refreshView()
{
    _gameView->updateBottomDisplay();
    _gameView->updateStackDisplay();
}