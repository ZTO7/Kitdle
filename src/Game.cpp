#include "Game.hpp"

#include <algorithm>

Game::Game(std::vector<Kit> kits) : kits_(std::move(kits))
{
    newRound();
}

void Game::newRound()
{
    std::uniform_int_distribution<std::size_t> pickIndex(0, kits_.size() - 1);
    answerIndex_ = pickIndex(rng_);
    guesses_.clear();
    state_ = GameState::Playing;
}

void Game::makeGuess(const Kit& kit)
{
    if (state_ != GameState::Playing)
        return;

    const Feedback feedback = compare(kit, answer());
    guesses_.push_back({&kit, feedback});

    const bool allCorrect =
        std::ranges::all_of(feedback, [](Result r) { return r == Result::Correct; });

    if (allCorrect)
        state_ = GameState::Won;
    else if (static_cast<int>(guesses_.size()) >= maxGuesses)
        state_ = GameState::Lost;
}

bool Game::alreadyGuessed(const Kit& kit) const
{
    return std::ranges::any_of(guesses_, [&](const Guess& g) { return g.kit == &kit; });
}
