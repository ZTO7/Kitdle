#pragma once
// The rules of one round of Kitdle. No drawing or input in here.

#include "Kit.hpp"

#include <random>
#include <vector>

enum class GameState
{
    Playing,
    Won,
    Lost
};

struct Guess
{
    const Kit* kit;
    Feedback feedback;
};

class Game
{
public:
    static constexpr int maxGuesses = 6;

    explicit Game(std::vector<Kit> kits);

    // Picks a new secret kit and clears the board.
    void newRound();

    // Scores a guess and updates the state. Ignored if the round is over.
    void makeGuess(const Kit& kit);

    bool alreadyGuessed(const Kit& kit) const;

    const std::vector<Kit>& kits() const { return kits_; }
    const std::vector<Guess>& guesses() const { return guesses_; }
    const Kit& answer() const { return kits_[answerIndex_]; }
    GameState state() const { return state_; }

private:
    std::vector<Kit> kits_; // never changes after construction, so pointers into it stay valid
    std::vector<Guess> guesses_;
    std::size_t answerIndex_ = 0;
    GameState state_ = GameState::Playing;
    std::mt19937 rng_{std::random_device{}()};
};
