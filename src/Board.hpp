#pragma once
// Draws the title, the grid of guesses, and the end-of-round panel.

#include "Game.hpp"
#include "RevealAnimation.hpp"
#include "Theme.hpp"

#include <SFML/Graphics.hpp>

void drawBoard(sf::RenderTarget& target, const theme::Fonts& fonts, const Game& game,
               const RevealAnimation& reveal);

// Shown in place of the input box once the round is won or lost.
void drawEndPanel(sf::RenderTarget& target, const theme::Fonts& fonts, const Game& game);
