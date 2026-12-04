#include "Theme.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>

namespace theme
{
sf::Color swatchFor(const std::string& colorName)
{
    static const std::map<std::string, sf::Color> swatches = {
        {"Red", {200, 16, 46}},     {"White", {245, 245, 245}},   {"Black", {15, 15, 15}},
        {"Navy", {22, 38, 90}},     {"Blue", {30, 85, 205}},      {"Sky Blue", {110, 175, 225}},
        {"Claret", {125, 30, 60}},  {"Yellow", {253, 212, 0}},    {"Gold", {196, 158, 64}},
        {"Amber", {245, 160, 0}},   {"Purple", {112, 52, 160}},   {"Pink", {242, 120, 172}},
        {"Green", {0, 122, 61}},    {"Teal", {0, 128, 128}},      {"Orange", {240, 110, 30}},
        {"Grey", {112, 112, 118}},
    };
    const auto it = swatches.find(colorName);
    return it != swatches.end() ? it->second : sf::Color::Magenta; // magenta = missing from this list
}

void shrinkToFit(sf::Text& text, float maxWidth, unsigned minSize)
{
    while (text.getLocalBounds().size.x > maxWidth && text.getCharacterSize() > minSize)
        text.setCharacterSize(text.getCharacterSize() - 1);
}

namespace
{
// The vertical middle of a capital letter, relative to the text's top.
// Centring on this (rather than on the actual letters) keeps words like
// "Away" (with a descender) level with words like "Home".
float capitalMiddle(const sf::Text& text)
{
    const sf::Text reference(text.getFont(), "H", text.getCharacterSize());
    const sf::FloatRect bounds = reference.getLocalBounds();
    return bounds.position.y + bounds.size.y / 2.f;
}
} // namespace

void centerIn(sf::Text& text, const sf::FloatRect& area)
{
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, capitalMiddle(text)});
    const sf::Vector2f center = area.position + area.size / 2.f;
    text.setPosition({std::round(center.x), std::round(center.y)});
}

void leftAlignIn(sf::Text& text, const sf::FloatRect& area, float x)
{
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x, capitalMiddle(text)});
    text.setPosition({std::round(x), std::round(area.position.y + area.size.y / 2.f)});
}

std::string toUpper(std::string s)
{
    std::ranges::transform(s, s.begin(),
                           [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return s;
}
} // namespace theme
