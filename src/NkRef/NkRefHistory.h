#pragma once
#include "NKContainers/Sequential/NkVector.h"
#include "NkRef/NkRefBoard.h"

namespace nkref {

struct NkRefBoardSnapshot {
    nkentseu::NkVector<NkRefItem> items;
    nkentseu::NkVector<NkRefStroke> strokes;
};

class NkRefHistory {
public:
    void Reset(const NkRefBoard &board) {
        undoStack_.Clear();
        redoStack_.Clear();
        undoStack_.PushBack(Capture(board));
    }

    void RecordGesture(const NkRefBoard &board) {
        if (undoStack_.Empty()) {
            undoStack_.PushBack(Capture(board));
            return;
        }
        undoStack_.PushBack(Capture(board));
        redoStack_.Clear();
    }

    bool CanUndo() const { return undoStack_.Size() > 1; }
    bool CanRedo() const { return !redoStack_.Empty(); }

    bool Undo(NkRefBoard &board, bool &boardDirty) {
        if (!CanUndo()) return false;
        redoStack_.PushBack(Capture(board));
        undoStack_.PopBack();
        Apply(undoStack_.Back(), board);
        boardDirty = true;
        return true;
    }

    bool Redo(NkRefBoard &board, bool &boardDirty) {
        if (!CanRedo()) return false;
        undoStack_.PushBack(Capture(board));
        const NkRefBoardSnapshot next = redoStack_.Back();
        redoStack_.PopBack();
        Apply(next, board);
        boardDirty = true;
        return true;
    }

private:
    static NkRefBoardSnapshot Capture(const NkRefBoard &board) {
        NkRefBoardSnapshot snap;
        snap.items = board.items;
        snap.strokes = board.strokes;
        return snap;
    }

    static void Apply(const NkRefBoardSnapshot &snap, NkRefBoard &board) {
        board.items = snap.items;
        board.strokes = snap.strokes;
    }

    nkentseu::NkVector<NkRefBoardSnapshot> undoStack_;
    nkentseu::NkVector<NkRefBoardSnapshot> redoStack_;
};

} 