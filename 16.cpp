#include <SFML/Graphics.hpp>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker.");
    window.setFramerateLimit(60);

    // --- CAMARA FIJA: el juego siempre es 800x600 ---
    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    // --- LADRILLOS DEL SUELO ---
    sf::Texture texturaSuelo;
    texturaSuelo.loadFromFile("ground.png");
    std::vector<sf::Sprite> ladrillos;

    float anchoLadrillo = 80;
    float altoLadrillo = 80;

    for (float x = 0; x < 800; x += anchoLadrillo) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, 520 });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ anchoLadrillo / tam.x, altoLadrillo / tam.y });
        ladrillos.push_back(ladrillo);
    }

    // MANEK
    sf::Texture texturaManek;
    texturaManek.loadFromFile("manek1small.png");
    sf::Image img = texturaManek.copyToImage();
    img.createMaskFromColor(sf::Color::White);
    texturaManek.loadFromImage(img);

    sf::Sprite manek(texturaManek);
    manek.setScale({ 0.15f, 0.15f });
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    manek.setPosition({ 100, 520 });

    bool mirandoDerecha = true;
    sf::Clock reloj;

    // --- FISICA ---
    float velocidadY = 0;
    float gravedad = 1800;
    float fuerzaSalto = -650;
    bool enSuelo = true;

    while (window.isOpen()) {
        while (auto e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) window.close();
            if (e->is<sf::Event::Resized>()) {
                window.setView(vista);
            }
        }

        float dt = reloj.restart().asSeconds();
        if (dt > 0.016f) dt = 0.016f;

        float velocidad = 250 * dt;

        // --- MOVER ---
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            manek.move({ -velocidad, 0 });
            if (mirandoDerecha) {
                manek.setScale({ -0.15f, 0.15f });
                mirandoDerecha = false;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            manek.move({ velocidad, 0 });
            if (!mirandoDerecha) {
                manek.setScale({ 0.15f, 0.15f });
                mirandoDerecha = true;
            }
        }

        // --- SALTAR ---
        if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) && enSuelo) {
            velocidadY = fuerzaSalto;
            enSuelo = false;
        }

        // --- GRAVEDAD ---
        float posYAntes = manek.getPosition().y;
        velocidadY += gravedad * dt;
        manek.move({ 0, velocidadY * dt });

        // --- COLISION CON LOS LADRILLOS ---
        enSuelo = false;
        sf::FloatRect manekCaja = manek.getGlobalBounds();

        for (auto& ladrillo : ladrillos) {
            sf::FloatRect ladrilloCaja = ladrillo.getGlobalBounds();

            bool encimaEnX = manekCaja.position.x + manekCaja.size.x > ladrilloCaja.position.x + 5 &&
                manekCaja.position.x < ladrilloCaja.position.x + ladrilloCaja.size.x - 5;

            if (encimaEnX && velocidadY >= 0 && posYAntes <= ladrilloCaja.position.y + 1 && manek.getPosition().y >= ladrilloCaja.position.y) {
                manek.setPosition({ manek.getPosition().x, ladrilloCaja.position.y });
                velocidadY = 0;
                enSuelo = true;
            }
        }

        if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
        if (manek.getPosition().x > 750) manek.setPosition({ 750, manek.getPosition().y });

        window.clear(sf::Color(90, 150, 255));
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        window.draw(manek);
        window.display();
    }
}
