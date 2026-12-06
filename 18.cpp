#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker.");
    window.setFramerateLimit(60);

    // --- CAMARA FIJA ---
    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    // --- TAMAÑO DEL BLOQUE ---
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

    // --- GENERACION DE TERRENO VARIOPINTA ---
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

    // Generador aleatorio
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dado(-1, 1); // -1 bajar, 0 igual, 1 subir
    std::uniform_int_distribution<int> dadoHueco(0, 9); // 1 de cada 10 sale hueco
    std::uniform_int_distribution<int> dadoPlataforma(0, 4); // plataformas

    float alturaSuelo = 520; // altura inicial
    float primerSueloY = 520;

    // 10 columnas de 80 = 800 de ancho
    for (int col = 0; col < 10; col++) {
        float x = col * tamBloque;

        // Si no es la primera columna, cambiamos la altura un poquito
        if (col > 0) {
            alturaSuelo += dado(rng) * tamBloque; // sube o baja 1 bloque
            // Que no se salga de la pantalla
            if (alturaSuelo < 280) alturaSuelo = 280;
            if (alturaSuelo > 520) alturaSuelo = 520;
        }
        if (col == 0) primerSueloY = alturaSuelo;

        // ¿Hueco? A veces no ponemos suelo para que haya que saltar
        bool esHueco = (col > 1 && col < 9 && dadoHueco(rng) == 0);
        if (esHueco) continue; // saltamos esta columna, queda un agujero

        // Ponemos ladrillos desde la altura hasta abajo, para que parezca montaña
        for (float y = alturaSuelo; y < 600; y += tamBloque) {
            crearLadrillo(x, y);
        }

        // ¿Plataforma flotante? A veces ponemos 2 bloques en el aire
        if (dadoPlataforma(rng) == 0 && alturaSuelo > 360) {
            float yPlataforma = alturaSuelo - 160; // 2 bloques por encima
            crearLadrillo(x, yPlataforma);
            // Si hay sitio, ponemos otro al lado para que sea más larga
            if (col < 9) crearLadrillo(x + tamBloque, yPlataforma);
        }
    }

    // MANEK - aparece en el primer suelo
    sf::Texture texturaManek;
    texturaManek.loadFromFile("manek1.png");
    sf::Image img = texturaManek.copyToImage();
    img.createMaskFromColor(sf::Color::White);
    texturaManek.loadFromImage(img);

    sf::Sprite manek(texturaManek);
    manek.setScale({ 0.15f, 0.15f });
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    manek.setPosition({ 40, primerSueloY });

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

        // --- COLISION ---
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

        // Si se cae en un hueco, reaparece al inicio
        if (manek.getPosition().y > 650) {
            manek.setPosition({ 40, primerSueloY });
            velocidadY = 0;
        }

        if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
        if (manek.getPosition().x > 750) manek.setPosition({ 750, manek.getPosition().y });

        window.clear(colorFondo);
        window.draw(rejillaChica);
        for (auto& linea : rejillaGorda) window.draw(linea);
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        window.draw(manek);
        window.display();
    }
}
