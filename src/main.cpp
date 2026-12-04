#include "Board.hpp"
#include "Game.hpp"
#include "GuessInput.hpp"
#include "Kit.hpp"
#include "Theme.hpp"

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <iostream>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace
{
// The assets folder is copied next to Kitdle.exe by the build, so look for it
// there - that way the game works no matter which folder it's launched from.
std::filesystem::path assetsDir()
{
    wchar_t exePath[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    return std::filesystem::path(exePath, exePath + length).parent_path() / "assets";
}
} // namespace

int main()
{
    const std::filesystem::path assets = assetsDir();

    std::vector<Kit> kits = loadKits((assets / "kits.csv").string());
    if (kits.empty())
    {
        std::cerr << "No kits loaded from " << (assets / "kits.csv").string() << '\n';
        return 1;
    }

    theme::Fonts fonts;
    if (!fonts.heading.openFromFile(assets / "fonts" / "Anton-Regular.ttf") ||
        !fonts.body.openFromFile(assets / "fonts" / "BarlowCondensed-SemiBold.ttf"))
    {
        std::cerr << "Could not load fonts from " << (assets / "fonts").string() << '\n';
        return 1;
    }

    Game game(std::move(kits));
    GuessInput input(game);

    sf::RenderWindow window(sf::VideoMode({theme::windowWidth, theme::windowHeight}), "Kitdle",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (game.state() == GameState::Playing)
            {
                if (const Kit* picked = input.handleEvent(*event))
                {
                    game.makeGuess(*picked);
                    input.clear();
                }
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>();
                     key && key->code == sf::Keyboard::Key::Enter)
            {
                game.newRound();
                input.clear();
            }
        }

        window.clear(theme::background);
        drawBoard(window, fonts, game);
        if (game.state() == GameState::Playing)
            input.draw(window, fonts);
        else
            drawEndPanel(window, fonts, game);
        window.display();
    }
}
