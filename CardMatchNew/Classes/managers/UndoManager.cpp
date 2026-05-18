#include "UndoManager.h"

UndoManager::UndoManager() {}
UndoManager::~UndoManager() { clear(); }

void UndoManager::pushUndo(std::function<void()> undoFunc)
{
    _undoStack.push_back(undoFunc);
}

bool UndoManager::canUndo() const
{
    return !_undoStack.empty();
}

void UndoManager::undo()
{
    if (_undoStack.empty()) return;
    auto func = _undoStack.back();
    _undoStack.pop_back();
    func();
}

void UndoManager::clear()
{
    _undoStack.clear();
}