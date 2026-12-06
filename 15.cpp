#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker.");
    window.setFramerateLimit(60);

    // SUELO
    sf::Texture texturaSuelo;
    texturaSuelo.loadFromFile("ground.png");
    sf::Sprite suelo(texturaSuelo);
    suelo.setPosition({ 0, 0 });
    suelo.setScale({ 0.5f, 0.5f });

    // MANEK
    sf::Texture texturaManek;
    texturaManek.loadFromFile("manek1small.png");
    // Quitamos el fondo blanco
    sf::Image img = texturaManek.copyToImage();
    img.createMaskFromColor(sf::Color::White);
    texturaManek.loadFromImage(img);

    sf::Sprite manek(texturaManek);
    manek.setScale({ 0.15f, 0.15f });
    // Esto hace que gire desde el centro y no pegue saltos
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    manek.setPosition({ 100, 520 });

    // Para saber hacia donde mira
    bool mirandoDerecha = true;

    // Reloj para el tiempo delta
    sf::Clock reloj;

    while (window.isOpen()) {
        while (auto e = window.pollEvent())
            if (e->is<sf::Event::Closed>()) window.close();

        // Tiempo que pasó desde el último fotograma
        float dt = reloj.restart().asSeconds();

        // --- MOVER IZQUIERDA / DERECHA ---
        // 250 = píxeles por segundo, ya no cambia con la ventana
        float velocidad = 250 * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            manek.move({ -velocidad, 0 });
            // Dar la vuelta para mirar a la izquierda
            if (mirandoDerecha) {
                manek.setScale({ -0.15f, 0.15f });
                mirandoDerecha = false;
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            manek.move({ velocidad, 0 });
            // Dar la vuelta para mirar a la derecha
            if (!mirandoDerecha) {
                manek.setScale({ 0.15f, 0.15f });
                mirandoDerecha = true;
            }
        }

        // Que no se salga de la pantalla
        if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
        if (manek.getPosition().x > 750) manek.setPosition({ 750, manek.getPosition().y });

        window.clear(sf::Color(90, 150, 255)); // cielo azul
        window.draw(suelo);
        window.draw(manek);
        window.display();
    }
}
