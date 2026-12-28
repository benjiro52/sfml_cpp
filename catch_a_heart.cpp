#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
using namespace std;

enum class Menu {
    Menu,
    Game,
    End
};

class Heart {
private:
    sf::CircleShape circle;
    sf::Sprite sprite;
public:
    Heart(sf::Vector2f startPos, const sf::Texture& texture) : circle({28.f}), sprite(texture) {
        circle.setFillColor(sf::Color::Red);
        circle.setPosition(startPos);
        sprite.setPosition(startPos);

        auto size = texture.getSize();
        float diameter = circle.getRadius() * 2.f;

        sprite.setScale({diameter / size.x, diameter / size.y}); // под размеры круга 
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }

    static void randomSpawn(vector<Heart>& hearts_game, const sf::Texture& texture) {
        static mt19937 gen(random_device{}());
        uniform_real_distribution<float> distX(0.f, 1864.f);   // 1920 - 56
        uniform_real_distribution<float> distY(0.f, 1024.f);   // 1080 - 56

        hearts_game.emplace_back(sf::Vector2f{distX(gen), distY(gen)}, texture);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "catch_heart");
    Menu current_menu = Menu::Menu;
    vector<Heart> hearts_menu;
    vector<Heart> hearts_game;
    sf::Clock spawn_clock;

    sf::Texture heart_texture;
    if (!heart_texture.loadFromFile("C:\\Ivan\\git\\cpp_games\\staff\\heart.png")) return -1;

    hearts_menu.emplace_back(sf::Vector2f{640.f, 420.f}, heart_texture);   
    hearts_menu.emplace_back(sf::Vector2f{1224.f, 420.f}, heart_texture);  
    hearts_menu.emplace_back(sf::Vector2f{640.f, 600.f}, heart_texture);    
    hearts_menu.emplace_back(sf::Vector2f{1224.f, 600.f}, heart_texture);

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) return -1;

    sf::Text text(font, "Press enter to continue", 50);
    text.setFillColor(sf::Color::White);
    text.setPosition({703.f, 503.f});

    sf::Text task(font, "Your task is to click on a heart to catch it", 20);
    task.setFillColor(sf::Color::White);
    task.setPosition({20.f, 960.f});

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(mouse->position);
                    // закончить
                }
            }
        }
        if (current_menu == Menu::Menu) { 
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
                current_menu = Menu::Game;
            }
        } 

        window.clear(sf::Color::Black);

        if (current_menu == Menu::Menu) {
            window.draw(text);
            window.draw(task);
            for (int i = 0; i < hearts_menu.size(); i++) {
                hearts_menu[i].draw(window);
            }
        } else if (current_menu == Menu::Game) {
            if (spawn_clock.getElapsedTime().asSeconds() >= 1.f) {
                Heart::randomSpawn(hearts_game, heart_texture);
                spawn_clock.restart();
            }
            for (Heart& h : hearts_game) {
                h.draw(window);
            }
        }
        
        window.display();
    }
} 
// g++ catch_a_heart.cpp -o catch_a_heart.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lsfml-graphics -lsfml-window -lsfml-system