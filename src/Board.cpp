#include "Board.hpp"

#include <array>
#include <string>

namespace
{
sf::FloatRect cellRect(int row, int column)
{
    const float x = theme::margin + column * (theme::columnWidth + theme::columnGap);
    const float y = theme::boardTop + row * (theme::rowHeight + theme::rowGap);
    return {{x, y}, {theme::columnWidth, theme::rowHeight}};
}

sf::Color fillFor(Result result)
{
    switch (result)
    {
    case Result::Correct: return theme::correct;
    case Result::Close:   return theme::close;
    case Result::Wrong:   return theme::wrong;
    }
    return theme::wrong;
}

void drawCell(sf::RenderTarget& target, const sf::FloatRect& area, sf::Color fill, bool outlined,
              const sf::RenderStates& states = sf::RenderStates::Default)
{
    sf::RectangleShape box(area.size);
    box.setPosition(area.position);
    box.setFillColor(fill);
    if (outlined)
    {
        box.setOutlineThickness(-2.f); // negative = drawn inside the box
        box.setOutlineColor(theme::outline);
    }
    target.draw(box, states);
}

void drawTitle(sf::RenderTarget& target, const theme::Fonts& fonts)
{
    sf::Text title(fonts.heading, "KITDLE", 60);
    title.setFillColor(theme::textColor);
    theme::centerIn(title, {{0.f, theme::titleY}, {static_cast<float>(theme::windowWidth), 70.f}});
    target.draw(title);
}

void drawHeaders(sf::RenderTarget& target, const theme::Fonts& fonts)
{
    for (int column = 0; column < categoryCount; ++column)
    {
        sf::Text header(fonts.heading, theme::toUpper(categoryNames[column]), 18);
        header.setFillColor(theme::mutedText);
        const sf::FloatRect cell = cellRect(0, column);
        theme::centerIn(header, {{cell.position.x, theme::headerY}, {cell.size.x, 24.f}});
        target.draw(header);
    }
}

void drawGuessRow(sf::RenderTarget& target, const theme::Fonts& fonts, int row, const Guess& guess,
                  const RevealAnimation& reveal)
{
    const Kit& kit = *guess.kit;
    const std::array<std::string, categoryCount> values = {
        kit.team, kit.type, kit.sponsorType, kit.manufacturer, kit.primaryColor};

    for (int column = 0; column < categoryCount; ++column)
    {
        const sf::FloatRect area = cellRect(row, column);
        const CellView view = reveal.cellView(row, column);

        // Squash everything in this cell vertically around its centre - this is
        // what makes it look like it's flipping over.
        sf::Transform squash;
        squash.scale({1.f, view.scaleY}, area.position + area.size / 2.f);
        const sf::RenderStates states(squash);

        if (view.showResult)
            drawCell(target, area, fillFor(guess.feedback[column]), false, states);
        else
            drawCell(target, area, theme::panel, true, states); // face-down

        sf::Text label(fonts.body, values[column], 24);
        label.setFillColor(theme::textColor);

        const bool isColourColumn = column == categoryCount - 1;
        if (isColourColumn)
        {
            // Swatch circle on the left, colour name to its right.
            constexpr float radius = 11.f;
            sf::CircleShape swatch(radius);
            swatch.setFillColor(theme::swatchFor(kit.primaryColor));
            swatch.setOutlineThickness(2.f);
            swatch.setOutlineColor(theme::textColor);
            swatch.setPosition({area.position.x + 14.f,
                                area.position.y + area.size.y / 2.f - radius});
            target.draw(swatch, states);

            const float textLeft = area.position.x + 14.f + 2 * radius + 10.f;
            theme::shrinkToFit(label, area.position.x + area.size.x - textLeft - 8.f);
            theme::leftAlignIn(label, area, textLeft);
        }
        else
        {
            theme::shrinkToFit(label, area.size.x - 16.f);
            theme::centerIn(label, area);
        }
        target.draw(label, states);
    }
}
} // namespace

void drawBoard(sf::RenderTarget& target, const theme::Fonts& fonts, const Game& game,
               const RevealAnimation& reveal)
{
    drawTitle(target, fonts);
    drawHeaders(target, fonts);

    const std::vector<Guess>& guesses = game.guesses();
    for (int row = 0; row < Game::maxGuesses; ++row)
    {
        if (row < static_cast<int>(guesses.size()))
        {
            drawGuessRow(target, fonts, row, guesses[row], reveal);
        }
        else
        {
            for (int column = 0; column < categoryCount; ++column)
                drawCell(target, cellRect(row, column), theme::panel, true);
        }
    }
}

void drawEndPanel(sf::RenderTarget& target, const theme::Fonts& fonts, const Game& game)
{
    const float width = static_cast<float>(theme::windowWidth);
    const bool won = game.state() == GameState::Won;
    const int guessCount = static_cast<int>(game.guesses().size());

    std::string headline = won ? "YOU GOT IT IN " + std::to_string(guessCount) + "!"
                               : "OUT OF GUESSES";
    sf::Text title(fonts.heading, headline, 44);
    title.setFillColor(won ? theme::correct : theme::textColor);
    theme::centerIn(title, {{0.f, theme::inputTop}, {width, 60.f}});
    target.draw(title);

    const Kit& answer = game.answer();
    sf::Text answerText(fonts.body,
                        "It was " + answer.team + " " + answer.type + "  (" + answer.manufacturer +
                            ", " + answer.primaryColor + "/" + answer.secondaryColor + ")",
                        28);
    answerText.setFillColor(theme::textColor);
    theme::shrinkToFit(answerText, width - 2 * theme::margin);
    theme::centerIn(answerText, {{0.f, theme::inputTop + 70.f}, {width, 40.f}});
    target.draw(answerText);

    sf::Text prompt(fonts.body, "Press Enter to play again", 22);
    prompt.setFillColor(theme::mutedText);
    theme::centerIn(prompt, {{0.f, theme::inputTop + 130.f}, {width, 30.f}});
    target.draw(prompt);
}
