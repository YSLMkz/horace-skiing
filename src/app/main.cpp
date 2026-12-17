#include "app/Renderer.hpp"
#include "app/SoundPlayer.hpp"
#include "core/Game.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics.hpp>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#ifndef HORACE_ASSETS_DIR
#define HORACE_ASSETS_DIR "assets"
#endif
#ifndef HORACE_SCORES_FILE
#define HORACE_SCORES_FILE "highscores.txt"
#endif

namespace {

bool startMusic(sf::Music& music) {
    const std::string dir = std::string(HORACE_ASSETS_DIR) + "/music/";
    for (const char* name : {"theme.ogg", "theme.mp3", "theme.wav", "theme.flac"}) {
        if (music.openFromFile(dir + name)) {
            music.setLoop(true);
            music.setVolume(50.f);
            music.play();
            return true;
        }
    }
    std::cerr << "Music not found: put theme.ogg (or .mp3/.wav/.flac) into " << dir << "\n";
    return false;
}

}

int main() {
    using horace::Direction;
    using horace::Game;
    using horace::GameState;
    using horace::RoadLevel;

    sf::RenderWindow window(
        sf::VideoMode(static_cast<unsigned>(RoadLevel::kWidth), static_cast<unsigned>(RoadLevel::kHeight)),
        "Horace Goes Skiing", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    horace::Renderer renderer;
    const std::string fonts = std::string(HORACE_ASSETS_DIR) + "/fonts/";
    if (!renderer.loadFont(fonts + "PressStart2P-Regular.ttf", true) &&
        !renderer.loadFont(fonts + "DejaVuSansMono.ttf")) {
        std::cerr << "Font not found, text will not be shown\n";
    }
    if (!renderer.loadTextures(std::string(HORACE_ASSETS_DIR) + "/textures")) {
        std::cerr << "Some textures not found, drawing rectangles instead\n";
    }

    sf::Music music;
    const bool hasMusic = startMusic(music);
    horace::SoundPlayer sounds;

    Game game;
    game.highScores().load(HORACE_SCORES_FILE);
    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (game.state() == GameState::EnterName) {
                if (event.type == sf::Event::TextEntered) {
                    game.typeNameChar(static_cast<char32_t>(event.text.unicode));
                } else if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Enter) game.confirm();
                    if (event.key.code == sf::Keyboard::Escape) window.close();
                }
            } else if (event.type == sf::Event::KeyPressed &&
                       (event.key.scancode == sf::Keyboard::Scan::Grave ||
                        event.key.code == sf::Keyboard::Grave)) {
                game.pressDemoKey();
            } else if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                case sf::Keyboard::Up:    game.moveHorace(Direction::Up);    break;
                case sf::Keyboard::Down:  game.moveHorace(Direction::Down);  break;
                case sf::Keyboard::Left:  game.moveHorace(Direction::Left);  break;
                case sf::Keyboard::Right: game.moveHorace(Direction::Right); break;
                case sf::Keyboard::M:
                    if (hasMusic) {
                        if (music.getStatus() == sf::Music::Playing) music.pause();
                        else music.play();
                    }
                    break;
                case sf::Keyboard::P:
                    game.togglePause();
                    break;
                case sf::Keyboard::N:
                    sounds.toggleMute();
                    break;
                case sf::Keyboard::Enter:
                case sf::Keyboard::Space:
                    game.confirm();
                    break;
                case sf::Keyboard::Escape: window.close(); break;
                default: break;
                }
            }
        }

        const bool focused = window.hasFocus();
        const bool left  = focused && sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
        const bool right = focused && sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
        const bool down  = focused && sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
        game.setSteer((right ? 1 : 0) - (left ? 1 : 0));
        game.setTuck(down);

        const float dt = std::min(clock.restart().asSeconds(), 0.1f);
        game.update(dt);

        const std::vector<horace::GameEvent> events = game.takeEvents();
        sounds.handle(events);
        if (std::find(events.begin(), events.end(), horace::GameEvent::HighScoreAdded) != events.end() &&
            !game.highScores().save(HORACE_SCORES_FILE)) {
            std::cerr << "Cannot save high scores to " << HORACE_SCORES_FILE << "\n";
        }
        sounds.setSiren(game.state() == GameState::Road && !game.isPaused() &&
                        game.road().ambulance().isActive());

        renderer.draw(window, game);
        window.display();
    }
    return 0;
}
