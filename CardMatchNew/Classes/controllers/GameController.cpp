#include "GameController.h"
#include "models/GameModel.h"
#include "models/CardModel.h"
#include "views/GameView.h"
#include "views/CardView.h"
#include "services/GameModelGenerator.h"
#include "ui/CocosGUI.h"
#include "views/VictoryScene.h"
#include "views/LevelSelectScene.h"
#include "views/FailScene.h"

USING_NS_CC;

GameController::GameController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
    , _scene(nullptr)
    , _currentLevel(1)
{
}

GameController::~GameController()
{
    if (_gameModel) delete _gameModel;
}

bool GameController::init(int levelId)
{
    _currentLevel = levelId;
    _scene = Scene::create();
    _gameModel = new GameModel();
    _undoStack.clear();

    if (!GameModelGenerator::getInstance()->generateGameModel(levelId, _gameModel))
    {
        CCLOG("Failed to load level");
        return false;
    }

    _gameView = GameView::create(_gameModel);
    if (!_gameView) return false;

    _gameView->setPlayfieldCallback([this](CardView* cv) { onPlayfieldCardClick(cv); });
    _gameView->setBottomCallback([this]() { onBottomCardClick(); });
    _gameView->setUndoCallback([this]() { onUndoClick(); });

    // MENU 按钮
    auto menuBtn = ui::Button::create();
    menuBtn->setTouchEnabled(true);
    menuBtn->setContentSize(Size(120, 50));
    menuBtn->setPosition(Vec2(80, 80));
    menuBtn->setTitleText("MENU");
    menuBtn->setTitleFontSize(24);
    menuBtn->setTitleColor(Color3B::WHITE);
    menuBtn->setColor(Color3B(100, 70, 70));
    menuBtn->addClickEventListener([](Ref*) {
        auto scene = LevelSelectScene::createScene();
        Director::getInstance()->replaceScene(scene);
        });
    _gameView->addChild(menuBtn);

    // UNDO 按钮
    auto undoBtn = ui::Button::create();
    undoBtn->setTouchEnabled(true);
    undoBtn->setContentSize(Size(120, 50));
    undoBtn->setPosition(Vec2(220, 80));
    undoBtn->setTitleText("UNDO");
    undoBtn->setTitleFontSize(24);
    undoBtn->setTitleColor(Color3B::WHITE);
    undoBtn->setColor(Color3B(70, 100, 70));
    undoBtn->addClickEventListener([this](Ref*) { onUndoClick(); });
    _gameView->addChild(undoBtn);

    _scene->addChild(_gameView);
    return true;
}

Scene* GameController::getScene()
{
    return _scene;
}

bool GameController::checkNoMovesLeft()
{
    CardModel* bottom = _gameModel->getBottomCard();
    if (!bottom)
    {
        CCLOG("checkNoMovesLeft: bottom card is null -> GAME OVER");
        return true;
    }

    CCLOG("=== checkNoMovesLeft ===");
    CCLOG("Bottom card: %s (face=%d)", bottom->getCardName().c_str(), bottom->getFace());
    CCLOG("Total slots: %d", _gameModel->getSlotCount());

    // 1. 检查当前所有桌面牌是否可与底牌匹配
    for (auto slot : _gameModel->getSlots())
    {
        if (slot && slot->mainCard && slot->mainCard->canMatchWith(bottom))
        {
            CCLOG("  Slot %s can match with bottom", slot->mainCard->getCardName().c_str());
            return false;
        }
    }

    // 2. 检查如果从全局牌堆抽一张，是否能与桌面牌匹配
    if (_gameModel->getGlobalStackCount() > 0)
    {
        for (auto globalCard : _gameModel->getGlobalStackCards())
        {
            if (!globalCard) continue;
            for (auto slot : _gameModel->getSlots())
            {
                if (slot && slot->mainCard && slot->mainCard->canMatchWith(globalCard))
                {
                    CCLOG("Global card %s can match with slot %s",
                        globalCard->getCardName().c_str(),
                        slot->mainCard->getCardName().c_str());
                    return false;
                }
            }
        }
    }

    // 3. 检查每个桌面牌的备用牌堆
    //    但备用牌需要先被抽出来，这需要当前桌面牌能匹配底牌
    //    或者底牌能被备用牌匹配？实际上备用牌不能直接使用
    for (auto slot : _gameModel->getSlots())
    {
        if (slot && !slot->stack.empty())
        {
            // 检查桌面牌本身能否匹配底牌（如果能，就可以抽备用牌）
            if (slot->mainCard && slot->mainCard->canMatchWith(bottom))
            {
                return false;
            }

            // 检查备用牌是否能匹配底牌
            for (auto stackCard : slot->stack)
            {
                if (stackCard && stackCard->canMatchWith(bottom))
                {
                    CCLOG("Stack card %s can match with bottom, but need to draw it first",
                        stackCard->getCardName().c_str());
                    // 如果桌面牌本身不能匹配底牌，备用牌无法被抽出来
                    // 所以不能返回 false
                }
            }
        }
    }

    CCLOG("=== NO MOVES LEFT! GAME OVER ===");
    return true;
}

void GameController::onPlayfieldCardClick(CardView* cardView)
{
    if (!cardView || !cardView->getModel() || !_gameModel) return;

    int slotIndex = cardView->getTag();
    PlayfieldSlot* slot = _gameModel->getSlot(slotIndex);
    if (!slot) return;

    CardModel* clicked = slot->mainCard;
    CardModel* bottom = _gameModel->getBottomCard();

    if (!bottom) return;

    if (clicked->canMatchWith(bottom))
    {
        // ========== 保存所有槽位的完整状态 ==========
        std::vector<std::pair<CardModel*, std::vector<CardModel*>>> allSlotsState;
        for (auto s : _gameModel->getSlots())
        {
            if (!s || !s->mainCard) continue;

            CardModel* mainCopy = new CardModel();
            mainCopy->init(s->mainCard->getCardId(), s->mainCard->getFace(),
                s->mainCard->getSuit(), s->mainCard->getPosition());

            std::vector<CardModel*> stackCopy;
            for (auto card : s->stack)
            {
                CardModel* copy = new CardModel();
                copy->init(card->getCardId(), card->getFace(), card->getSuit(), card->getPosition());
                stackCopy.push_back(copy);
            }
            allSlotsState.push_back({ mainCopy, stackCopy });
        }

        // 保存底牌状态
        int bottomFace = bottom->getFace();
        int bottomSuit = bottom->getSuit();
        int clickedId = clicked->getCardId();
        int clickedFace = clicked->getFace();
        int clickedSuit = clicked->getSuit();
        Vec2 clickedPos = clicked->getPosition();

        // 记录撤销步骤
        _undoStack.push_back([this, allSlotsState, bottomFace, bottomSuit,
            clickedId, clickedFace, clickedSuit, clickedPos, slotIndex]() {
                CCLOG("=== UNDO: Restoring full state ===");

                // 清空所有槽位
                while (_gameModel->getSlotCount() > 0)
                {
                    _gameModel->removeSlot(0);
                }

                // 恢复所有槽位
                for (auto& state : allSlotsState)
                {
                    PlayfieldSlot* newSlot = new PlayfieldSlot();
                    newSlot->mainCard = state.first;
                    newSlot->stack = state.second;
                    _gameModel->addSlot(newSlot);
                }

                // 恢复底牌
                CardModel* restoredBottom = new CardModel();
                restoredBottom->init(1000, bottomFace, bottomSuit, Vec2(540, 1450));
                _gameModel->setBottomCard(restoredBottom);

                // 刷新视图
                _gameView->refreshPlayfieldCards();
                _gameView->updateBottomDisplay();
                _gameView->updateStackDisplay();
                _gameView->showMessage("Undo match");
            });

        // 执行匹配：底牌变为点击的牌
        CardModel* newBottom = new CardModel();
        newBottom->init(clicked->getCardId(), clicked->getFace(), clicked->getSuit(), Vec2(540, 1450));
        _gameModel->setBottomCard(newBottom);

        // 处理槽位
        if (!slot->stack.empty())
        {
            CardModel* newMainCard = slot->stack.back();
            slot->stack.pop_back();
            delete slot->mainCard;
            slot->mainCard = newMainCard;
            newMainCard->setPosition(clickedPos);
            _gameView->replacePlayfieldCard(cardView, newMainCard);
            _gameView->showMessage("Match! New card from stack!");
        }
        else
        {
            CCLOG("No more cards in stack, removing slot %d", slotIndex);
            _gameModel->removeSlot(slotIndex);
            _gameView->removeCardView(cardView);
            _gameView->showMessage("Match! No more cards in this stack!");
        }

        _gameView->updateBottomDisplay();
        _gameView->updateStackDisplay();

        // 胜利检测
        if (_gameModel->getSlotCount() == 0)
        {
            CCLOG("=== VICTORY! All cards cleared ===");
            auto delay = DelayTime::create(0.5f);
            auto callFunc = CallFunc::create([this]() {
                auto victoryScene = VictoryScene::createScene(_currentLevel);
                Director::getInstance()->replaceScene(victoryScene);
                });
            _gameView->runAction(Sequence::create(delay, callFunc, nullptr));
        }
    }
  else
  {
      CCLOG("=== No match for card: %s (face=%d)",
          clicked->getCardName().c_str(), clicked->getFace());

      bool noMoves = checkNoMovesLeft();
      CCLOG("checkNoMovesLeft returned: %s", noMoves ? "TRUE" : "FALSE");

      if (noMoves)
      {
          CCLOG("=== GAME OVER: Showing fail scene for level %d ===", _currentLevel);
          auto delay = DelayTime::create(0.5f);
          auto callFunc = CallFunc::create([this]() {
              auto failScene = FailScene::createScene(_currentLevel);
              Director::getInstance()->replaceScene(failScene);
              });
          _gameView->runAction(Sequence::create(delay, callFunc, nullptr));
          return;
      }
      _gameView->showMessage("Need +/-1");
      }
}

void GameController::onBottomCardClick()
{
    CCLOG("=== Bottom card clicked ===");
    if (!_gameModel) return;

    CCLOG("Global stack count: %d", _gameModel->getGlobalStackCount());

    CardModel* newCard = _gameModel->popGlobalStackCard();
    if (!newCard)
    {
        if (checkNoMovesLeft())
        {
            CCLOG("=== GAME OVER: No cards in stack and no moves ===");
            auto delay = DelayTime::create(0.5f);
            auto callFunc = CallFunc::create([this]() {
                auto failScene = FailScene::createScene(_currentLevel);
                Director::getInstance()->replaceScene(failScene);
                });
            _gameView->runAction(Sequence::create(delay, callFunc, nullptr));
            return;
        }
        _gameView->showMessage("No cards in global stack!");
        return;
    }

    // 保存完整状态用于撤销
    std::vector<std::pair<CardModel*, std::vector<CardModel*>>> allSlotsState;
    for (auto s : _gameModel->getSlots())
    {
        if (!s || !s->mainCard) continue;

        CardModel* mainCopy = new CardModel();
        mainCopy->init(s->mainCard->getCardId(), s->mainCard->getFace(),
            s->mainCard->getSuit(), s->mainCard->getPosition());

        std::vector<CardModel*> stackCopy;
        for (auto card : s->stack)
        {
            CardModel* copy = new CardModel();
            copy->init(card->getCardId(), card->getFace(), card->getSuit(), card->getPosition());
            stackCopy.push_back(copy);
        }
        allSlotsState.push_back({ mainCopy, stackCopy });
    }

    CardModel* oldBottom = _gameModel->getBottomCard();
    int oldBottomFace = oldBottom ? oldBottom->getFace() : 0;
    int oldBottomSuit = oldBottom ? oldBottom->getSuit() : 0;

    _undoStack.push_back([this, allSlotsState, oldBottomFace, oldBottomSuit]() {
        while (_gameModel->getSlotCount() > 0)
            _gameModel->removeSlot(0);
        for (auto& state : allSlotsState)
        {
            PlayfieldSlot* newSlot = new PlayfieldSlot();
            newSlot->mainCard = state.first;
            newSlot->stack = state.second;
            _gameModel->addSlot(newSlot);
        }
        CardModel* restoredBottom = new CardModel();
        restoredBottom->init(1001, oldBottomFace, oldBottomSuit, Vec2(540, 1450));
        _gameModel->setBottomCard(restoredBottom);
        _gameView->refreshPlayfieldCards();
        _gameView->updateBottomDisplay();
        _gameView->updateStackDisplay();
        _gameView->showMessage("Undo draw");
        });

    int newFace = newCard->getFace();
    int newSuit = newCard->getSuit();

    CardModel* newBottom = new CardModel();
    newBottom->init(newCard->getCardId(), newFace, newSuit, Vec2(540, 1450));
    _gameModel->setBottomCard(newBottom);
    delete newCard;

    _gameView->updateBottomDisplay();
    _gameView->updateStackDisplay();
    _gameView->showMessage("Drew: " + newBottom->getCardName());

    // ========== 胜利检测 ==========
    if (_gameModel->getSlotCount() == 0)
    {
        CCLOG("=== VICTORY! Level %d completed via draw ===", _currentLevel);
        auto delay = DelayTime::create(0.5f);
        auto callFunc = CallFunc::create([this]() {
            auto victoryScene = VictoryScene::createScene(_currentLevel);
            Director::getInstance()->replaceScene(victoryScene);
            });
        _gameView->runAction(Sequence::create(delay, callFunc, nullptr));
    }
}
void GameController::onUndoClick()
{
    CCLOG("=== Undo button clicked ===");
    if (_undoStack.empty())
    {
        _gameView->showMessage("Nothing to undo!");
        return;
    }

    auto func = _undoStack.back();
    _undoStack.pop_back();
    func();

    // ========== 胜利检测 ==========
    if (_gameModel->getSlotCount() == 0)
    {
        CCLOG("=== VICTORY! Level %d completed via undo ===", _currentLevel);
        auto delay = DelayTime::create(0.5f);
        auto callFunc = CallFunc::create([this]() {
            auto victoryScene = VictoryScene::createScene(_currentLevel);
            Director::getInstance()->replaceScene(victoryScene);
            });
        _gameView->runAction(Sequence::create(delay, callFunc, nullptr));
    }
}
