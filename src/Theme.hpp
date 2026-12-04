#pragma once
// Colours, layout sizes and small text helpers shared by all the drawing code.

#include <SFML/Graphics.hpp>

#include <string>

namespace theme
{
// --- Palette ------------------------------------------------------------------
inline const sf::Color background{18, 18, 24};
inline const sf::Color panel{30, 30, 38};
inline const sf::Color panelHover{50, 50, 62};
inline const sf::Color outline{64, 64, 78};
inline const sf::Color textColor{240, 240, 245};
inline const sf::Color mutedText{140, 140, 155};

inline const sf::Color correct{46, 160, 67};
inline const sf::Color close{214, 160, 20};
inline const sf::Color wrong{58, 58, 68};

// Swatch colour for each colour name used in kits.csv.
sf::Color swatchFor(const std::string& colorName);

// --- Layout (pixels) ------------------------------------------------------------
inline constexpr unsigned windowWidth = 900;
inline constexpr unsigned windowHeight = 860;

inline constexpr float margin = 30.f;
inline constexpr float columnGap = 10.f;
inline constexpr float columnWidth = (windowWidth - 2 * margin - 4 * columnGap) / 5.f;

inline constexpr float titleY = 14.f;
inline constexpr float headerY = 104.f;
inline constexpr float boardTop = 134.f;
inline constexpr float rowHeight = 62.f;
inline constexpr float rowGap = 8.f;

inline constexpr float inputTop = 570.f;
inline constexpr float inputHeight = 52.f;
inline constexpr float suggestionHeight = 40.f;
inline constexpr int maxSuggestions = 5;

// --- Fonts ------------------------------------------------------------------------
struct Fonts
{
    sf::Font heading; // Anton: title and column headers
    sf::Font body;    // Barlow Condensed: everything else
};

// --- Text helpers -------------------------------------------------------------------
// Makes the text smaller until it is no wider than maxWidth.
void shrinkToFit(sf::Text& text, float maxWidth, unsigned minSize = 12);

// Positions the text so it is centred inside the area.
void centerIn(sf::Text& text, const sf::FloatRect& area);

// Positions the text so it is vertically centred, with its left edge at x.
void leftAlignIn(sf::Text& text, const sf::FloatRect& area, float x);

std::string toUpper(std::string s);
} // namespace theme
