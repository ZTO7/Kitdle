#include "Kit.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

namespace
{
// Splits "a,b,,d," into {"a", "b", "", "d", ""}.
// (std::getline with ',' would silently drop a trailing empty field.)
std::vector<std::string> splitCsvLine(const std::string& line)
{
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true)
    {
        const std::size_t comma = line.find(',', start);
        if (comma == std::string::npos)
        {
            fields.push_back(line.substr(start));
            return fields;
        }
        fields.push_back(line.substr(start, comma - start));
        start = comma + 1;
    }
}

Result exactMatch(const std::string& guess, const std::string& answer)
{
    return guess == answer ? Result::Correct : Result::Wrong;
}

// Correct if the primary colours match.
// Close if a primary colour matches the other kit's secondary colour.
Result compareColors(const Kit& guess, const Kit& answer)
{
    if (guess.primaryColor == answer.primaryColor)
        return Result::Correct;

    const bool guessPrimaryIsAnswerSecondary =
        !answer.secondaryColor.empty() && guess.primaryColor == answer.secondaryColor;
    const bool guessSecondaryIsAnswerPrimary =
        !guess.secondaryColor.empty() && guess.secondaryColor == answer.primaryColor;

    if (guessPrimaryIsAnswerSecondary || guessSecondaryIsAnswerPrimary)
        return Result::Close;

    return Result::Wrong;
}
} // namespace

std::vector<Kit> loadKits(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        std::cerr << "Could not open " << path << '\n';
        return {};
    }

    std::vector<Kit> kits;
    std::string line;
    std::getline(file, line); // skip the header row

    int lineNumber = 1;
    while (std::getline(file, line))
    {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') // file saved with Windows line endings
            line.pop_back();
        if (line.empty())
            continue;

        const std::vector<std::string> fields = splitCsvLine(line);
        if (fields.size() != 6)
        {
            std::cerr << path << " line " << lineNumber << ": expected 6 fields, found "
                      << fields.size() << " - skipped\n";
            continue;
        }
        kits.push_back({fields[0], fields[1], fields[2], fields[3], fields[4], fields[5]});
    }
    return kits;
}

Feedback compare(const Kit& guess, const Kit& answer)
{
    return {
        exactMatch(guess.team, answer.team),
        exactMatch(guess.type, answer.type),
        exactMatch(guess.sponsorType, answer.sponsorType),
        exactMatch(guess.manufacturer, answer.manufacturer),
        compareColors(guess, answer),
    };
}

std::string toLower(std::string text)
{
    std::ranges::transform(text, text.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}
