#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cmath>

enum class Modo { EDITAR, JUGAR };
enum class Herramienta { TERRENO, MARIO };

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker 3.");
    window.setFramerateLimit(60);

    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    float tamBloque = 40;
    float tamChico = tamBloque / 3.f;

    // --- FUENTE ---
    sf::Font fuente;
    bool tieneFuente = false;
    if (fuente.openFromFile("arial.ttf")) tieneFuente = true;
    else if (fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) tieneFuente = true;
    else if (fuente.openFromFile("C:/Windows/Fonts/Arial.ttf")) tieneFuente = true;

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

    // --- BOTONES ---
    Modo modo = Modo::EDITAR;
    Herramienta herramienta = Herramienta::TERRENO;

    auto hacerBoton = [&](float x, float y, float w, float h, sf::Color color, std::string texto) {
        sf::RectangleShape b({ w, h });
        b.setPosition({ x, y });
        b.setFillColor(color);
        b.setOutlineColor(sf::Color::White);
        b.setOutlineThickness(3);
        sf::Text t(fuente, texto, 18);
        t.setFillColor(sf::Color::White);
        auto tb = t.getLocalBounds();
        t.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
        t.setPosition({ x + w / 2.f, y + h / 2.f });
        return std::pair<sf::RectangleShape, sf::Text>(b, t);
        };

    // Boton 1: JUGAR / EDITAR
    auto [botonJugar, textoJugar] = hacerBoton(620, 10, 160, 50, sf::Color(0, 180, 80), "JUGAR");

    // Boton 2: TERRENO - seleccionado al inicio
    auto [botonTerreno, textoTerreno] = hacerBoton(10, 10, 160, 50, sf::Color(255, 180, 0), "TERRENO");
    // Boton 3: MARIO
    auto [botonMario, textoMario] = hacerBoton(180, 10, 160, 50, sf::Color(100, 100, 100), "MANEK");

    auto actualizarBotonesHerramienta = [&]() {
        if (herramienta == Herramienta::TERRENO) {
            botonTerreno.setFillColor(sf::Color(255, 180, 0));
            botonTerreno.setOutlineColor(sf::Color::Yellow);
            botonTerreno.setOutlineThickness(5);
            botonMario.setFillColor(sf::Color(100, 100, 100));
            botonMario.setOutlineColor(sf::Color::White);
            botonMario.setOutlineThickness(3);
        }
        else {
            botonMario.setFillColor(sf::Color(220, 60, 60));
            botonMario.setOutlineColor(sf::Color::Yellow);
            botonMario.setOutlineThickness(5);
            botonTerreno.setFillColor(sf::Color(100, 100, 100));
            botonTerreno.setOutlineColor(sf::Color::White);
            botonTerreno.setOutlineThickness(3);
        }
        };
    actualizarBotonesHerramienta();

    // --- TERRENO ---
    sf::Texture texturaSuelo;
    if (!texturaSuelo.loadFromFile("ground.png")) {
        std::cout << "No encontre ground.png, uso bloque marron" << std::endl;
        sf::Image img({ 80, 80 }, sf::Color(139, 69, 19));
        for (unsigned int x = 0; x < 80; x++) {
            for (unsigned int y = 0; y < 80; y++) {
                if (x < 3 || y < 3 || x > 76 || y > 76) img.setPixel({ x, y }, sf::Color(90, 40, 10));
            }
        }
        texturaSuelo.loadFromImage(img);
    }
    std::vector<sf::Sprite> ladrillos;

    auto crearLadrillo = [&](float x, float y) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, y });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
        ladrillos.push_back(ladrillo);
        };

    for (float x = 0; x < 800; x += tamBloque) {
        crearLadrillo(x, 520);
    }

    auto hayLadrilloEn = [&](float x, float y) -> int {
        for (int i = 0; i < (int)ladrillos.size(); i++) {
            if (ladrillos[i].getPosition().x == x && ladrillos[i].getPosition().y == y)
                return i;
        }
        return -1;
        };

    // --- MANEK ---
    std::vector<sf::Texture> frames;
    for (int i = 1; i <= 2; i++) {
        sf::Texture tex;
        if (!tex.loadFromFile("manek" + std::to_string(i) + "small.png")) {
            std::cout << "No encontre manek" << i << ".png, uso muñeco de color" << std::endl;
            sf::Color col = (i == 1) ? sf::Color::Red : sf::Color::Blue;
            sf::Image img({ 100, 100 }, sf::Color::White);
            for (unsigned int x = 20; x < 80; x++) {
                for (unsigned int y = 0; y < 100; y++) img.setPixel({ x, y }, col);
            }
            for (unsigned int x = 30; x < 70; x++) {
                for (unsigned int y = 0; y < 30; y++) img.setPixel({ x, y }, sf::Color(255, 220, 180));
            }
            tex.loadFromImage(img);
        }
        else {
            sf::Image img = tex.copyToImage();
            img.createMaskFromColor(sf::Color::White);
            tex.loadFromImage(img);
        }
        frames.push_back(std::move(tex));
    }

    sf::Sprite manek(frames[0]);
    manek.setScale({ 0.15f, 0.15f });
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    sf::Vector2f inicioManek = { 40, 520 };
    manek.setPosition(inicioManek);

    bool mirandoDerecha = true;
    sf::Clock reloj;

    float velocidadY = 0;
    float gravedad = 1800;
    float fuerzaSalto = -650;
    bool enSuelo = true;

    // Marcador de donde empieza Mario en EDITAR
    sf::RectangleShape marcadorInicio({ tamBloque, tamBloque });
    marcadorInicio.setFillColor(sf::Color(255, 255, 0, 80));
    marcadorInicio.setOutlineColor(sf::Color::Yellow);
    marcadorInicio.setOutlineThickness(3);

    while (window.isOpen()) {
        while (auto e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) window.close();
            if (e->is<sf::Event::Resized>()) window.setView(vista);

            if (e->is<sf::Event::MouseButtonPressed>()) {
                auto* clic = e->getIf<sf::Event::MouseButtonPressed>();
                sf::Vector2f posRaton = window.mapPixelToCoords({ clic->position.x, clic->position.y });

                // --- BOTON JUGAR / EDITAR ---
                if (botonJugar.getGlobalBounds().contains(posRaton)) {
                    if (modo == Modo::EDITAR) {
                        modo = Modo::JUGAR;
                        botonJugar.setFillColor(sf::Color(220, 60, 60));
                        textoJugar.setString("EDITAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                    }
                    else {
                        modo = Modo::EDITAR;
                        botonJugar.setFillColor(sf::Color(0, 180, 80));
                        textoJugar.setString("JUGAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                    }
                    auto tb = textoJugar.getLocalBounds();
                    textoJugar.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
                    textoJugar.setPosition({ 620 + 80, 10 + 25 });
                }

                // --- BOTON TERRENO ---
                if (modo == Modo::EDITAR && botonTerreno.getGlobalBounds().contains(posRaton)) {
                    herramienta = Herramienta::TERRENO;
                    actualizarBotonesHerramienta();
                }

                // --- BOTON MARIO ---
                if (modo == Modo::EDITAR && botonMario.getGlobalBounds().contains(posRaton)) {
                    herramienta = Herramienta::MARIO;
                    actualizarBotonesHerramienta();
                }
            }
        }

        float dt = reloj.restart().asSeconds();
        if (dt > 0.016f) dt = 0.016f;

        // --- MODO EDITAR ---
        if (modo == Modo::EDITAR) {
            sf::Vector2i posPixel = sf::Mouse::getPosition(window);
            sf::Vector2f posRaton = window.mapPixelToCoords(posPixel);
            bool encimaBoton = botonJugar.getGlobalBounds().contains(posRaton) ||
                botonTerreno.getGlobalBounds().contains(posRaton) ||
                botonMario.getGlobalBounds().contains(posRaton);

            if (!encimaBoton && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                float gy = (int)(posRaton.y / tamBloque) * tamBloque;

                if (herramienta == Herramienta::TERRENO) {
                    // Poner bloque
                    if (hayLadrilloEn(gx, gy) == -1) {
                        crearLadrillo(gx, gy);
                    }
                }
                else if (herramienta == Herramienta::MARIO) {
                    // Mover solo la posicion inicial de Mario
                    // Lo ponemos en el centro de la casilla, apoyado abajo
                    inicioManek = { gx + tamBloque / 2.f, gy + tamBloque };
                    manek.setPosition(inicioManek);
                }
            }
            if (!encimaBoton && sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
                // Clic derecho solo borra terreno, aunque estes en MARIO
                // Asi no borras a Mario sin querer
                if (herramienta == Herramienta::TERRENO) {
                    float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                    float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                    int idx = hayLadrilloEn(gx, gy);
                    if (idx != -1) {
                        ladrillos.erase(ladrillos.begin() + idx);
                    }
                }
            }
            manek.setTexture(frames[0]);

            // Actualizar marcador amarillo de inicio
            float mx = (int)(inicioManek.x / tamBloque) * tamBloque;
            float my = (int)((inicioManek.y - 1) / tamBloque) * tamBloque;
            marcadorInicio.setPosition({ mx, my });
        }

        // --- MODO JUGAR ---
        if (modo == Modo::JUGAR) {
            float velocidadX = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
                velocidadX = -250;
                if (mirandoDerecha) mirandoDerecha = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
                velocidadX = 250;
                if (!mirandoDerecha) mirandoDerecha = true;
            }

            // Animacion de caminar - cambia de pie cada 0.28 segundos, lento
            static sf::Clock relojCaminar;
            static bool pie = false;
            static float tiempoAcumulado = 0;

            if (velocidadX != 0 && enSuelo) {
                tiempoAcumulado += dt;
                if (tiempoAcumulado > 0.28f) {
                    tiempoAcumulado = 0;
                    pie = !pie;
                }
                if (pie) manek.setTexture(frames[0]);
                else manek.setTexture(frames[1]);
            }
            else {
                manek.setTexture(frames[0]);
                tiempoAcumulado = 0;
                pie = false;
            }

            if (mirandoDerecha) manek.setScale({ 0.15f, 0.15f });
            else manek.setScale({ -0.15f, 0.15f });
            auto b = manek.getLocalBounds();
            manek.setOrigin({ b.size.x / 2.f, b.size.y });

            if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) && enSuelo) {
                velocidadY = fuerzaSalto;
                enSuelo = false;
            }

            velocidadY += gravedad * dt;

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
                manek.setPosition(inicioManek);
                velocidadY = 0;
            }
            if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
            if (manek.getPosition().x > 800) manek.setPosition({ 800, manek.getPosition().y });
        }

        // --- DIBUJAR ---
        window.clear(colorFondo);
        if (modo == Modo::EDITAR) {
            window.draw(rejillaChica);
            for (auto& linea : rejillaGorda) window.draw(linea);
            // Cuadrado amarillo donde empieza Mario, solo en EDITAR
            window.draw(marcadorInicio);
        }
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        window.draw(manek);
        window.draw(botonJugar);
        if (tieneFuente) window.draw(textoJugar);

        // Los botones TERRENO / MARIO solo se ven en EDITAR
        if (modo == Modo::EDITAR) {
            window.draw(botonTerreno);
            window.draw(botonMario);
            if (tieneFuente) {
                window.draw(textoTerreno);
                window.draw(textoMario);
            }
        }
        window.display();
    }
}
