#include <glad/glad.h>
#include <SFML/Window.hpp>
#include <fmt/base.h>

auto main() -> int {


    auto window = sf::Window(sf::VideoMode({1920, 1080}), "OpenGL", sf::Style::Default, sf::State::Windowed);

    if (!window.setActive(true))
    {
        fmt::print("Failed to activate OpenGL context");
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)sf::Context::getFunction))
    {
        fmt::print("Failed to initialize GLAD");
        return -1;
    }

    while (window.isOpen()) {

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                glViewport(0, 0, resized->size.x, resized->size.y);
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        window.display();

    }
}
