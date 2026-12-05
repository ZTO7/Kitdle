#include "RevealAnimation.hpp"

void RevealAnimation::revealRow(int row, int columnCount)
{
    for (int column = 0; column < columnCount; ++column)
        queue_.enqueue({row, column});
}

void RevealAnimation::update(float seconds)
{
    if (queue_.empty())
        return;

    elapsed_ += seconds;

    // A slow frame might cover more than one flip, so finish as many as fit.
    while (!queue_.empty() && elapsed_ >= flipSeconds)
    {
        elapsed_ -= flipSeconds;
        queue_.dequeue();
    }

    if (queue_.empty())
        elapsed_ = 0.f;
}

void RevealAnimation::clear()
{
    queue_.clear();
    elapsed_ = 0.f;
}

CellView RevealAnimation::cellView(int row, int column) const
{
    if (queue_.empty())
        return {}; // nothing animating: everything is face-up

    const Cell& flipping = queue_.front();

    // Cells are queued in reading order (row by row, left to right), so any
    // cell after the front one is still waiting in the queue, face-down.
    const bool waiting = row > flipping.row || (row == flipping.row && column > flipping.column);
    if (waiting)
        return {false, 1.f};

    if (row == flipping.row && column == flipping.column)
    {
        // First half: shrink the face-down cell to a thin line.
        // Second half: grow it back showing the result colour.
        const float progress = elapsed_ / flipSeconds; // 0 -> 1
        if (progress < 0.5f)
            return {false, 1.f - 2.f * progress};
        return {true, 2.f * progress - 1.f};
    }

    return {}; // already flipped
}
