#pragma once

#include <array>
#include <string>
#include <vector>

// One row of assets/kits.csv.
struct Kit
{
    std::string team;
    std::string type;           // Home / Away / Third
    std::string sponsorType;
    std::string manufacturer;
    std::string primaryColor;
    std::string secondaryColor;
};

// Feedback for one category of a guess.
enum class Result
{
    Correct,
    Close,  // only used for colour: right colour, wrong role (primary vs secondary)
    Wrong
};

// The five categories, in the order they're shown to the player.
constexpr int categoryCount = 5;
constexpr std::array<const char*, categoryCount> categoryNames = {
    "Team", "Kit", "Sponsor", "Maker", "Colour"};

using Feedback = std::array<Result, categoryCount>;

// Reads every kit from a CSV file (header row is skipped).
// Returns an empty vector if the file can't be opened.
std::vector<Kit> loadKits(const std::string& path);

// Compares a guess against the answer, one Result per category.
Feedback compare(const Kit& guess, const Kit& answer);

// Returns a lower-case copy of the text (ASCII only).
std::string toLower(std::string text);
