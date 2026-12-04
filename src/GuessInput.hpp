#pragma once
// The text box under the board. The player types part of a team and/or kit
// name and picks a kit from the suggestion list (arrow keys + Enter, or mouse).

#include "Game.hpp"
#include "Theme.hpp"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class GuessInput
{
public:
    explicit GuessInput(const Game& game);

    // Returns the kit the player picked with this event, or nullptr.
    const Kit* handleEvent(const sf::Event& event);

    void draw(sf::RenderTarget& target, const theme::Fonts& fonts) const;

    void clear();

private:
    void updateSuggestions();
    const Kit* pickHighlighted() const;
    int suggestionAt(sf::Vector2f point) const; // -1 if none

    static sf::FloatRect inputRect();
    static sf::FloatRect suggestionRect(int index);

    const Game& game_;
    std::string text_;
    std::vector<const Kit*> suggestions_;
    int highlighted_ = 0;
};
