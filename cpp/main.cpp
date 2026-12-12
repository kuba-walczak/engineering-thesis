#include <glad/glad.h>
#include <SFML/Window.hpp>
#include <fmt/base.h>
#include "ShaderProgram.h"
#include <SFML/System/Clock.hpp>

#include "Cube.h"
#include <random>

#include "Camera.h"

auto main() -> int {
    sf::Window window = sf::Window(sf::VideoMode({1920, 1080}), "OpenGL", sf::Style::Default, sf::State::Windowed);
    window.setMouseCursorVisible(false);
    window.setMouseCursorGrabbed(true);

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

    glEnable(GL_DEPTH_TEST);

    sf::Clock clock;
    Camera camera(glm::vec3(0.0f, 0.0f, 0.0f));

    std::mt19937 rng{ std::random_device{}() };
    std::uniform_real_distribution<float> pos(-10.0f, 10.0f);

    std::vector<Cube> cubes;
    cubes.reserve(100);
    for (int i = 0; i < 100; ++i) {
        cubes.emplace_back(glm::vec3(pos(rng), pos(rng), pos(rng)));
    }

    float deltaTime;

    while (window.isOpen()) {

        deltaTime = clock.restart().asSeconds();

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const sf::Event::KeyPressed* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
            else if (const sf::Event::Resized* resized = event->getIf<sf::Event::Resized>()) {
                glViewport(0, 0, resized->size.x, resized->size.y);
            }
            else if (const sf::Event::MouseMovedRaw* mouse = event->getIf<sf::Event::MouseMovedRaw>()) {
                camera.ProcessMouse(mouse);
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) camera.ProcessKeyboard(CameraMovement::FORWARD, deltaTime);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) camera.ProcessKeyboard(CameraMovement::BACKWARD, deltaTime);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) camera.ProcessKeyboard(CameraMovement::LEFT, deltaTime);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) camera.ProcessKeyboard(CameraMovement::RIGHT, deltaTime);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (Cube& c : cubes) {
            c.SetView(camera.GetViewMatrix());
            c.Draw();
        }

        window.display();

    }

    for (Cube& c : cubes) c.Delete();
}
