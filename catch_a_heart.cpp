#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
using namespace std;

enum class Menu {
    Menu,
    Game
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

    sf::FloatRect getBounds() {
        sf::FloatRect b = sprite.getGlobalBounds();
        float extra = 20.f;                       // на сколько пикселей шире

        b.position -= {extra, extra};             // сдвигаем угол влево и вверх
        b.size += {extra * 2.f, extra * 2.f};     // увеличиваем ширину и высоту
        return b;
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "catch_heart");
    Menu current_menu = Menu::Menu;
    vector<Heart> hearts_menu;
    vector<Heart> hearts_game;
    sf::Clock spawn_clock;
    int count = 0;

    sf::Texture heart_texture;
    if (!heart_texture.loadFromFile("C:\\Ivan\\git\\cpp_games\\staff\\heart.png")) return -1;

    Heart::randomSpawn(hearts_game, heart_texture);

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

    sf::Text pashalka(font, "You cant catch a heart? Then its not yours.", 50);
    pashalka.setFillColor(sf::Color::White);
    pashalka.setPosition({480.f, 503.f});

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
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
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

            if (!hearts_game.empty() && hearts_game[0].getBounds().contains(mousePos)) {
                hearts_game.clear();                                 // - старое
                Heart::randomSpawn(hearts_game, heart_texture);      // + новое
                count++;
            }

            for (Heart& h : hearts_game) {
                h.draw(window);
            }

            if (count >= 15) {
                window.draw(pashalka);
            }
        }
        
        window.display();
    }
} 
// g++ catch_a_heart.cpp -o catch_a_heart.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lsfml-graphics -lsfml-window -lsfml-system