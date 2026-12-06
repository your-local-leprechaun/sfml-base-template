#include <SFML/Graphics.hpp>

void applyLetterbox(sf::View &view, sf::RenderWindow &window)
{
    const sf::Vector2u windowSize = window.getSize();

    float windowRatio = static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y);
    float viewRatio = view.getSize().x / view.getSize().y;

    float sizeX = 1.f, sizeY = 1.f, posX = 0.f, posY = 0.f;

    if (windowRatio > viewRatio)
    {
        sizeX = viewRatio / windowRatio;
        posX = (1.f - sizeX) / 2.f;
    }
    else
    {
        sizeY = windowRatio / viewRatio;
        posY = (1.f - sizeY) / 2.f;
    }

    view.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
    window.setView(view);
}

int main()
{
    const sf::Vector2f gameSize{1280.f, 720.f}; // your "virtual" resolution

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "SFML Template");
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({0.f, 0.f}, gameSize));
    applyLetterbox(view, window);

    sf::RectangleShape background(gameSize);
    background.setFillColor(sf::Color(50, 50, 50));

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (event->is<sf::Event::Resized>())
                applyLetterbox(view, window);
        }

        window.clear(sf::Color::Black);
        window.draw(background);

        window.display();
    }
}