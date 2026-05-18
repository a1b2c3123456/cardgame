#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include <vector>
#include <functional>

class UndoManager
{
public:
    UndoManager();
    ~UndoManager();

    void pushUndo(std::function<void()> undoFunc);
    bool canUndo() const;
    void undo();
    void clear();

private:
    std::vector<std::function<void()>> _undoStack;
};

#endif