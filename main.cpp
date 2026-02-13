#include "Lattice.h"
#include "iostream"
//yippee
using namespace std;

int main() {
  sf::ContextSettings settings;
  settings.antialiasingLevel = 4;
  const int screens = 1;
  sf::RenderWindow window(sf::VideoMode(1920 * screens, 1080), "Leech Lattice",
                          sf::Style::None, settings);
  window.setVerticalSyncEnabled(true);
  sf::Event event;
  sf::Clock time;
  bool isDragging = false;
  sf::Vector2i previousMousePosition;

  sf::Vector2f winSize = sf::Vector2f(window.getSize().x, window.getSize().y);
  sf::Vector2f middle(winSize.x / screens / 2, winSize.y / 2);

  vector<Lattice *> lattice;
  for (int i = 0; i < screens; i++) {
    cout << i << endl;
    cout << middle.x + (winSize.x * i / screens) << endl;
    lattice.push_back(new Lattice(middle.x + (winSize.x / screens * i),
                                  middle.y, winSize.x, winSize.y));
  }

  while (window.isOpen()) {
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }
      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Q) {
          window.close();
        }
      }
      if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
          isDragging = true;
          previousMousePosition = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
        }
      }
      if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
          isDragging = false;
        }
      }
      if (event.type == sf::Event::MouseMoved) {
        if (isDragging) {
          sf::Vector2i currentMousePosition = sf::Vector2i(event.mouseMove.x, event.mouseMove.y);
          sf::Vector2i delta = currentMousePosition - previousMousePosition;
          for (auto lat : lattice) {
            lat->rotate(delta.x, delta.y);
          }
          previousMousePosition = currentMousePosition;
        }
      }
    }

    for (auto lat : lattice) {
      lat->update(time.getElapsedTime().asSeconds() / 30);
    }

    window.clear();

    for (auto lat : lattice) {
      lat->draw(window);
    }

    window.display();
  }

  for (int i = 0; i < lattice.size(); i++) {
    delete lattice[i];
  }
  lattice.clear();

  return 0;
}