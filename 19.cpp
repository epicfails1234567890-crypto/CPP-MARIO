#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <cmath>

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker.");
    window.setFramerateLimit(60);

    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    float tamBloque = 40;
    float tamChico = tamBloque / 3.f;

    // --- REJILLA ---
    sf::Color colorFondo(92, 148, 252);
    sf::VertexArray rejillaChica(sf::PrimitiveType::Lines);
    sf::Color colorChica(255, 255, 255, 50);
    for (float x = 0; x <= 800; x += tamChico) {
        rejillaChica.append(sf::Vertex({ x, 0 }, colorChica));
        rejillaChica.append(sf::Vertex({ x, 600 }, colorChica));
    }
    for (float y = 0; y <= 600; y += tamChico) {
        rejillaChica.append(sf::Vertex({ 0, y }, colorChica));
        rejillaChica.append(sf::Vertex({ 800, y }, colorChica));
    }
    std::vector<sf::RectangleShape> rejillaGorda;
    sf::Color colorGorda(255, 255, 255, 180);
    float grosor = 3.f;
    for (float x = 0; x <= 800; x += tamBloque) {
        sf::RectangleShape linea({ grosor, 600 });
        linea.setPosition({ x - grosor / 2, 0 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }
    for (float y = 0; y <= 600; y += tamBloque) {
        sf::RectangleShape linea({ 800, grosor });
        linea.setPosition({ 0, y - grosor / 2 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }

    // --- GENERACION DE TERRENO ---
    sf::Texture texturaSuelo;
    texturaSuelo.loadFromFile("ground.png");
    std::vector<sf::Sprite> ladrillos;

    auto crearLadrillo = [&](float x, float y) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, y });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
        ladrillos.push_back(ladrillo);
        };

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dado(-1, 1);
    std::uniform_int_distribution<int> dadoHueco(0, 9);
    std::uniform_int_distribution<int> dadoPlataforma(0, 4);

    float alturaSuelo = 520;
    float primerSueloY = 520;

    for (int col = 0; col < 10; col++) {
        float x = col * tamBloque;
        if (col > 0) {
            alturaSuelo += dado(rng) * tamBloque;
            if (alturaSuelo < 280) alturaSuelo = 280;
            if (alturaSuelo > 520) alturaSuelo = 520;
        }
        if (col == 0) primerSueloY = alturaSuelo;
        bool esHueco = (col > 1 && col < 9 && dadoHueco(rng) == 0);
        if (esHueco) continue;
        for (float y = alturaSuelo; y < 600; y += tamBloque) {
            crearLadrillo(x, y);
        }
        if (dadoPlataforma(rng) == 0 && alturaSuelo > 360) {
            float yPlataforma = alturaSuelo - 160;
            crearLadrillo(x, yPlataforma);
            if (col < 9) crearLadrillo(x + tamBloque, yPlataforma);
        }
    }

    // --- MANEK CON 2 TEXTURAS ---
    std::vector<sf::Texture> frames;
    for (int i = 1; i <= 2; i++) {
        sf::Texture tex;
        tex.loadFromFile("manek" + std::to_string(i) + "small.png");
        sf::Image img = tex.copyToImage();
        img.createMaskFromColor(sf::Color::White);
        tex.loadFromImage(img);
        frames.push_back(std::move(tex));
    }

    sf::Sprite manek(frames[0]);
    manek.setScale({ 0.15f, 0.15f });
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    manek.setPosition({ 40, primerSueloY });

    bool mirandoDerecha = true;
    sf::Clock reloj;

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

        float velocidadX = 0;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            velocidadX = -250;
            if (mirandoDerecha) mirandoDerecha = false;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            velocidadX = 250;
            if (!mirandoDerecha) mirandoDerecha = true;
        }

        // --- ANIMACION POR POSICION: x % 8 < 4 ---
        if (velocidadX != 0 && enSuelo) {
            int xEntero = (int)std::abs(manek.getPosition().x);
            if (xEntero % 8 < 4) {
                manek.setTexture(frames[0]); // manek1
            }
            else {
                manek.setTexture(frames[1]); // manek2
            }
        }
        else {
            // Parado o saltando -> siempre manek1
            manek.setTexture(frames[0]);
        }

        if (mirandoDerecha) manek.setScale({ 0.15f, 0.15f });
        else manek.setScale({ -0.15f, 0.15f });
        auto b = manek.getLocalBounds();
        manek.setOrigin({ b.size.x / 2.f, b.size.y });

        // --- SALTAR ---
        if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) && enSuelo) {
            velocidadY = fuerzaSalto;
            enSuelo = false;
        }

        velocidadY += gravedad * dt;

        // --- COLISION X ---
        manek.move({ velocidadX * dt, 0 });
        {
            sf::FloatRect caja = manek.getGlobalBounds();
            for (auto& ladrillo : ladrillos) {
                sf::FloatRect bloque = ladrillo.getGlobalBounds();
                if (caja.findIntersection(bloque)) {
                    if (velocidadX > 0) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                    else if (velocidadX < 0) manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                    caja = manek.getGlobalBounds();
                }
            }
        }

        // --- COLISION Y ---
        manek.move({ 0, velocidadY * dt });
        enSuelo = false;
        {
            sf::FloatRect caja = manek.getGlobalBounds();
            for (auto& ladrillo : ladrillos) {
                sf::FloatRect bloque = ladrillo.getGlobalBounds();
                if (caja.findIntersection(bloque)) {
                    if (velocidadY > 0) {
                        manek.setPosition({ manek.getPosition().x, bloque.position.y });
                        velocidadY = 0;
                        enSuelo = true;
                    }
                    else if (velocidadY < 0) {
                        manek.setPosition({ manek.getPosition().x, bloque.position.y + bloque.size.y + caja.size.y });
                        velocidadY = 0;
                    }
                    caja = manek.getGlobalBounds();
                }
            }
        }

        if (manek.getPosition().y > 650) {
            manek.setPosition({ 40, primerSueloY });
            velocidadY = 0;
        }

        if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
        if (manek.getPosition().x > 800) manek.setPosition({ 800, manek.getPosition().y });

        window.clear(colorFondo);
        window.draw(rejillaChica);
        for (auto& linea : rejillaGorda) window.draw(linea);
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        window.draw(manek);
        window.display();
    }
}
