#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
using namespace std;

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
};

int main() {
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "catch_heart");

    sf::Texture heart_texture;
    if (!heart_texture.loadFromFile("C:\\Ivan\\git\\cpp_games\\staff\\heart.png")) return -1;

    Heart heart_test({500.f, 500.f}, heart_texture);

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.clear(sf::Color::Black);
        heart_test.draw(window);
        window.display();
    }
} 
// g++ catch_a_heart.cpp -o catch_a_heart.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lsfml-graphics -lsfml-window -lsfml-system
// i am so tired((