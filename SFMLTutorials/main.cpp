#include <iostream>
#include <SFML/Graphics.hpp>

class GravitySource
{
	sf::Vector2f pos;
	float strength;
public:
	GravitySource() {

	}
};

int main() {
	unsigned int width = 640;
	unsigned int height = 480;

	sf::RectangleShape rect;
	rect.setFillColor(sf::Color::Red);
	sf::Vector2f pos(320, 240);
	sf::Vector2f sz(50, 50);
	sf::Vector2f vel(3, 3);
	rect.setSize(sz);



	sf::RenderWindow* window = new sf::RenderWindow(sf::VideoMode({ width, height }), "HeloHeloDirtyFelo");
	window->setFramerateLimit(60);

	while (window->isOpen()) {
		while (const std::optional event = window->pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window->close();
			}

			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
					window->close();
				}
			}
		}

		// Render
		window->clear(sf::Color::Black);

		if (pos.x <= 0 || pos.x >= width - sz.x) vel.x = -1 * vel.x;
		if (pos.y <= 0 || pos.y >= height - sz.y) vel.y = -1 * vel.y;

		pos.x += vel.x;
		pos.y += vel.y;

		rect.setPosition(pos);
		window->draw(rect);

		// Drawing
		window->display();
	}

	delete window;
	return 0;
}