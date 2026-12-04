#include "GuessInput.hpp"

#include <algorithm>
#include <sstream>

namespace
{
std::vector<std::string> splitWords(const std::string& text)
{
    std::istringstream stream(text);
    std::vector<std::string> words;
    for (std::string word; stream >> word;)
        words.push_back(word);
    return words;
}

// True if every word the player typed is the start of some word in the kit's
// name. So "man aw" matches "Manchester City Away" and "Manchester United Away".
bool matches(const Kit& kit, const std::vector<std::string>& typedWords)
{
    const std::vector<std::string> kitWords = splitWords(toLower(kit.team + " " + kit.type));
    return std::ranges::all_of(typedWords, [&](const std::string& typed) {
        return std::ranges::any_of(kitWords, [&](const std::string& word) {
            return word.starts_with(typed);
        });
    });
}
} // namespace

GuessInput::GuessInput(const Game& game) : game_(game)
{
}

void GuessInput::clear()
{
    text_.clear();
    updateSuggestions();
}

void GuessInput::updateSuggestions()
{
    suggestions_.clear();
    highlighted_ = 0;

    const std::vector<std::string> typedWords = splitWords(toLower(text_));
    if (typedWords.empty())
        return;

    for (const Kit& kit : game_.kits())
    {
        if (static_cast<int>(suggestions_.size()) == theme::maxSuggestions)
            break;
        if (!game_.alreadyGuessed(kit) && matches(kit, typedWords))
            suggestions_.push_back(&kit);
    }
}

const Kit* GuessInput::pickHighlighted() const
{
    if (suggestions_.empty())
        return nullptr;
    return suggestions_[highlighted_];
}

const Kit* GuessInput::handleEvent(const sf::Event& event)
{
    if (const auto* typed = event.getIf<sf::Event::TextEntered>())
    {
        const char32_t c = typed->unicode;
        if (c == '\b')
        {
            if (!text_.empty())
                text_.pop_back();
            updateSuggestions();
        }
        else if (c >= ' ' && c <= '~' && text_.size() < 40) // printable ASCII only
        {
            text_ += static_cast<char>(c);
            updateSuggestions();
        }
    }
    else if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        const int count = static_cast<int>(suggestions_.size());
        switch (key->code)
        {
        case sf::Keyboard::Key::Enter:
            return pickHighlighted();
        case sf::Keyboard::Key::Down:
            if (count > 0)
                highlighted_ = (highlighted_ + 1) % count;
            break;
        case sf::Keyboard::Key::Up:
            if (count > 0)
                highlighted_ = (highlighted_ + count - 1) % count;
            break;
        case sf::Keyboard::Key::Escape:
            clear();
            break;
        default:
            break;
        }
    }
    else if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        const int index = suggestionAt(sf::Vector2f(moved->position));
        if (index >= 0)
            highlighted_ = index;
    }
    else if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (click->button == sf::Mouse::Button::Left)
        {
            const int index = suggestionAt(sf::Vector2f(click->position));
            if (index >= 0)
                return suggestions_[index];
        }
    }
    return nullptr;
}

sf::FloatRect GuessInput::inputRect()
{
    return {{theme::margin, theme::inputTop},
            {theme::windowWidth - 2 * theme::margin, theme::inputHeight}};
}

sf::FloatRect GuessInput::suggestionRect(int index)
{
    const sf::FloatRect input = inputRect();
    return {{input.position.x, input.position.y + input.size.y + 4.f + index * theme::suggestionHeight},
            {input.size.x, theme::suggestionHeight}};
}

int GuessInput::suggestionAt(sf::Vector2f point) const
{
    for (int i = 0; i < static_cast<int>(suggestions_.size()); ++i)
    {
        if (suggestionRect(i).contains(point))
            return i;
    }
    return -1;
}

void GuessInput::draw(sf::RenderTarget& target, const theme::Fonts& fonts) const
{
    // Input box
    const sf::FloatRect box = inputRect();
    sf::RectangleShape background(box.size);
    background.setPosition(box.position);
    background.setFillColor(theme::panel);
    background.setOutlineThickness(-2.f);
    background.setOutlineColor(theme::mutedText);
    target.draw(background);

    const float textLeft = box.position.x + 16.f;
    if (text_.empty())
    {
        sf::Text placeholder(fonts.body, "Type a team, e.g. \"ars\" or \"man away\"", 26);
        placeholder.setFillColor(theme::mutedText);
        theme::leftAlignIn(placeholder, box, textLeft);
        target.draw(placeholder);
    }
    else
    {
        sf::Text typed(fonts.body, text_, 26);
        typed.setFillColor(theme::textColor);
        theme::leftAlignIn(typed, box, textLeft);
        target.draw(typed);

        // Text cursor just after the typed text
        const float cursorX = typed.getPosition().x + typed.getLocalBounds().size.x + 4.f;
        sf::RectangleShape cursor({2.f, box.size.y * 0.55f});
        cursor.setPosition({cursorX, box.position.y + box.size.y * 0.225f});
        cursor.setFillColor(theme::textColor);
        target.draw(cursor);

        if (suggestions_.empty())
        {
            sf::Text none(fonts.body, "No matching kits", 22);
            none.setFillColor(theme::mutedText);
            theme::leftAlignIn(none, suggestionRect(0), textLeft);
            target.draw(none);
        }
    }

    // Suggestion list
    for (int i = 0; i < static_cast<int>(suggestions_.size()); ++i)
    {
        const Kit& kit = *suggestions_[i];
        const sf::FloatRect row = suggestionRect(i);

        sf::RectangleShape rowBackground(row.size);
        rowBackground.setPosition(row.position);
        rowBackground.setFillColor(i == highlighted_ ? theme::panelHover : theme::panel);
        target.draw(rowBackground);

        constexpr float radius = 8.f;
        sf::CircleShape swatch(radius);
        swatch.setFillColor(theme::swatchFor(kit.primaryColor));
        swatch.setOutlineThickness(1.5f);
        swatch.setOutlineColor(theme::textColor);
        swatch.setPosition({textLeft, row.position.y + row.size.y / 2.f - radius});
        target.draw(swatch);

        sf::Text team(fonts.body, kit.team, 24);
        team.setFillColor(theme::textColor);
        theme::leftAlignIn(team, row, textLeft + 2 * radius + 12.f);
        target.draw(team);

        sf::Text type(fonts.body, kit.type, 24);
        type.setFillColor(theme::mutedText);
        const float typeRight = row.position.x + row.size.x - 16.f;
        theme::leftAlignIn(type, row, typeRight - type.getLocalBounds().size.x);
        target.draw(type);
    }
}
