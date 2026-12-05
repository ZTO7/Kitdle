#pragma once
// Flips a guess's five boxes over one at a time, left to right.
//
// When a guess is made, each of its cells is put in a Queue. The cell at the
// front of the queue is the one currently flipping; when its flip finishes it
// is dequeued and the next cell starts. When the queue is empty, every cell
// has been revealed.

#include "Queue.hpp"

// How the board should draw one cell at this moment.
struct CellView
{
    bool showResult = true; // false = still face-down (neutral colour)
    float scaleY = 1.f;     // vertical squash during the flip: 1 = full height, 0 = edge-on
};

class RevealAnimation
{
public:
    static constexpr float flipSeconds = 0.35f; // time to flip one cell

    // Queues every cell in this row to be flipped, left to right.
    void revealRow(int row, int columnCount);

    // Advances the animation by the time since the last frame.
    void update(float seconds);

    // True while any cell is still waiting to flip or flipping.
    bool busy() const { return !queue_.empty(); }

    // Skips the rest of the animation (e.g. when starting a new round).
    void clear();

    CellView cellView(int row, int column) const;

private:
    struct Cell
    {
        int row;
        int column;
    };

    Queue<Cell> queue_;
    float elapsed_ = 0.f; // how far into the front cell's flip we are
};
