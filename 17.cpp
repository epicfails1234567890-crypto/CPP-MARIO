#include <SFML/Graphics.hpp>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker.");
    window.setFramerateLimit(60);

    // --- CAMARA FIJA ---
    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    // --- TAMAÑO DEL BLOQUE ---
    float tamBloque = 40;
    float tamChico = tamBloque / 3.f; // cada bloque dividido en 3

    // --- REJILLA ESTILO MARIO MAKER 64 BETA ---
    sf::Color colorFondo(92, 148, 252);

    // 1. LÍNEAS CHICAS (3x3 dentro de cada bloque)
    sf::VertexArray rejillaChica(sf::PrimitiveType::Lines);
    sf::Color colorChica(255, 255, 255, 50); // muy suave

    for (float x = 0; x <= 800; x += tamChico) {
        rejillaChica.append(sf::Vertex({ x, 0 }, colorChica));
        rejillaChica.append(sf::Vertex({ x, 600 }, colorChica));
    }
    for (float y = 0; y <= 600; y += tamChico) {
        rejillaChica.append(sf::Vertex({ 0, y }, colorChica));
        rejillaChica.append(sf::Vertex({ 800, y }, colorChica));
    }

    // 2. LÍNEAS GORDAS (cada 80, tamaño del bloque)
    std::vector<sf::RectangleShape> rejillaGorda;
    sf::Color colorGorda(255, 255, 255, 180); // más fuerte
    float grosor = 3.f; // que tan gorda quieres la línea

    // Verticales gordas
    for (float x = 0; x <= 800; x += tamBloque) {
        sf::RectangleShape linea({ grosor, 600 });
        linea.setPosition({ x - grosor / 2, 0 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }
    // Horizontales gordas
    for (float y = 0; y <= 600; y += tamBloque) {
        sf::RectangleShape linea({ 800, grosor });
        linea.setPosition({ 0, y - grosor / 2 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }

    // --- LADRILLOS DEL SUELO ---
    sf::Texture texturaSuelo;
    texturaSuelo.loadFromFile("ground.png");
    std::vector<sf::Sprite> ladrillos;

    for (float x = 0; x < 800; x += tamBloque) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, 520 });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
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

        window.clear(colorFondo);
        window.draw(rejillaChica); // primero las chicas
        for (auto& linea : rejillaGorda) window.draw(linea); // luego las gordas encima
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        window.draw(manek);
        window.display();
    }
}
