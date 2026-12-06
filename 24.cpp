#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <tuple>
#include <cmath>
#include <algorithm>

enum class Modo { EDITAR, JUGAR };
enum class Herramienta { TERRENO, MARIO, RECTANGULO };

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Manek Maker 3.");
    window.setFramerateLimit(60);

    sf::View vista(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    window.setView(vista);

    float tamBloque = 40;
    float tamChico = tamBloque / 3.f;

    sf::Font fuente;
    bool tieneFuente = false;
    if (fuente.openFromFile("arial.ttf")) tieneFuente = true;
    else if (fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) tieneFuente = true;
    else if (fuente.openFromFile("C:/Windows/Fonts/Arial.ttf")) tieneFuente = true;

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

    sf::Texture texturaSuelo;
    if (!texturaSuelo.loadFromFile("ground.png")) {
        sf::Image img({ 80, 80 }, sf::Color(139, 69, 19));
        for (unsigned int x = 0; x < 80; x++) {
            for (unsigned int y = 0; y < 80; y++) {
                if (x < 3 || y < 3 || x > 76 || y > 76) img.setPixel({ x, y }, sf::Color(90, 40, 10));
            }
        }
        texturaSuelo.loadFromImage(img);
    }

    std::vector<sf::Texture> frames;
    for (int i = 1; i <= 2; i++) {
        sf::Texture tex;
        if (!tex.loadFromFile("manek" + std::to_string(i) + "small.png")) {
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

    Modo modo = Modo::EDITAR;
    Herramienta herramienta = Herramienta::TERRENO;

    sf::Color colorLadrillo(165, 82, 40);
    sf::Color colorBordeLadrillo(90, 40, 10);
    sf::Color colorBordeArriba(232, 200, 140);

    auto hacerBoton = [&](float x, float y, float w, float h, std::string texto) {
        sf::RectangleShape b({ w, h });
        b.setPosition({ x, y });
        b.setFillColor(colorLadrillo);
        b.setOutlineColor(colorBordeLadrillo);
        b.setOutlineThickness(3);
        sf::RectangleShape top({ w, 10 });
        top.setPosition({ x, y });
        top.setFillColor(colorBordeArriba);
        sf::VertexArray rayas(sf::PrimitiveType::Lines);
        for (float rx = x + w / 2.f; rx < x + w; rx += w / 2.f) {
            rayas.append(sf::Vertex({ rx, y + 10 }, colorBordeLadrillo));
            rayas.append(sf::Vertex({ rx, y + h }, colorBordeLadrillo));
        }
        sf::Text t(fuente, texto, 18);
        t.setFillColor(sf::Color::White);
        t.setOutlineColor(sf::Color(60, 25, 5));
        t.setOutlineThickness(2);
        auto tb = t.getLocalBounds();
        t.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
        t.setPosition({ x + w / 2.f, y + h / 2.f + 3 });
        return std::tuple<sf::RectangleShape, sf::RectangleShape, sf::VertexArray, sf::Text>(b, top, rayas, t);
        };

    auto [botonJugar, topJugar, rayasJugar, textoJugar] = hacerBoton(620, 10, 160, 50, "JUGAR");
    auto [botonTerreno, topTerreno, rayasTerreno, textoTerreno] = hacerBoton(10, 10, 60, 50, "");
    auto [botonMario, topMario, rayasMario, textoMario] = hacerBoton(80, 10, 60, 50, "");
    auto [botonRect, topRect, rayasRect, textoRect] = hacerBoton(150, 10, 60, 50, "");

    sf::Sprite iconoTerreno(texturaSuelo);
    {
        auto s = texturaSuelo.getSize();
        iconoTerreno.setScale({ 36.f / s.x, 36.f / s.y });
        iconoTerreno.setPosition({ 10 + 12, 10 + 12 });
    }
    sf::Sprite iconoManek(frames[0]);
    {
        auto s = frames[0].getSize();
        float escala = 36.f / (float)s.y;
        float ancho = s.x * escala;
        iconoManek.setScale({ escala, escala });
        iconoManek.setPosition({ 80 + (60 - ancho) / 2.f, 10 + 12 });
    }
    sf::RectangleShape iconoRect;
    {
        iconoRect.setSize({ 36, 28 });
        iconoRect.setPosition({ 150 + 12, 10 + 15 });
        iconoRect.setFillColor(sf::Color(139, 69, 19, 180));
        iconoRect.setOutlineColor(sf::Color::White);
        iconoRect.setOutlineThickness(3);
    }
    sf::RectangleShape iconoRectBorde;
    {
        iconoRectBorde.setSize({ 36, 28 });
        iconoRectBorde.setPosition({ 150 + 12, 10 + 15 });
        iconoRectBorde.setFillColor(sf::Color::Transparent);
        iconoRectBorde.setOutlineColor(sf::Color::Yellow);
        iconoRectBorde.setOutlineThickness(1);
    }

    auto actualizarBotonesHerramienta = [&]() {
        auto reset = [&](sf::RectangleShape& b, sf::RectangleShape& t) {
            b.setOutlineColor(colorBordeLadrillo);
            b.setOutlineThickness(3);
            t.setFillColor(colorBordeArriba);
            };
        auto activo = [&](sf::RectangleShape& b, sf::RectangleShape& t) {
            b.setOutlineColor(sf::Color::Yellow);
            b.setOutlineThickness(5);
            t.setFillColor(sf::Color::Yellow);
            };
        reset(botonTerreno, topTerreno);
        reset(botonMario, topMario);
        reset(botonRect, topRect);
        if (herramienta == Herramienta::TERRENO) activo(botonTerreno, topTerreno);
        else if (herramienta == Herramienta::MARIO) activo(botonMario, topMario);
        else activo(botonRect, topRect);
        };
    actualizarBotonesHerramienta();

    std::vector<sf::Sprite> ladrillos;
    auto crearLadrillo = [&](float x, float y) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, y });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
        ladrillos.push_back(ladrillo);
        };
    for (float x = 0; x < 800; x += tamBloque) crearLadrillo(x, 520);

    auto hayLadrilloEn = [&](float x, float y) -> int {
        for (int i = 0; i < (int)ladrillos.size(); i++) {
            if (ladrillos[i].getPosition().x == x && ladrillos[i].getPosition().y == y) return i;
        }
        return -1;
        };

    sf::Sprite manek(frames[0]);
    manek.setScale({ 0.15f, 0.15f });
    auto bounds = manek.getLocalBounds();
    manek.setOrigin({ bounds.size.x / 2.f, bounds.size.y });
    sf::Vector2f inicioManek = { 40, 520 };
    manek.setPosition(inicioManek);

    bool mirandoDerecha = true;
    sf::Clock reloj;
    bool pie = false;
    float tiempoAcumulado = 0;
    float velocidadY = 0;
    float gravedad = 1800;
    float fuerzaSalto = -650;
    bool enSuelo = true;

    sf::RectangleShape marcadorInicio({ tamBloque, tamBloque });
    marcadorInicio.setFillColor(sf::Color(255, 255, 0, 80));
    marcadorInicio.setOutlineColor(sf::Color::Yellow);
    marcadorInicio.setOutlineThickness(3);

    // --- VARIABLES RECTANGULO ---
    bool arrastrandoRect = false;
    bool borrarConRect = false; // false = poner, true = borrar
    sf::Vector2f inicioRect = { 0, 0 };
    sf::Vector2f finRect = { 0, 0 };
    sf::RectangleShape previewRect;
    previewRect.setFillColor(sf::Color(255, 255, 255, 100));
    previewRect.setOutlineColor(sf::Color::Yellow);
    previewRect.setOutlineThickness(3);

    while (window.isOpen()) {
        while (auto e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) window.close();
            if (e->is<sf::Event::Resized>()) window.setView(vista);

            if (e->is<sf::Event::MouseButtonPressed>()) {
                auto* clic = e->getIf<sf::Event::MouseButtonPressed>();
                sf::Vector2f posRaton = window.mapPixelToCoords({ clic->position.x, clic->position.y });

                if (botonJugar.getGlobalBounds().contains(posRaton)) {
                    if (modo == Modo::EDITAR) {
                        modo = Modo::JUGAR;
                        textoJugar.setString("EDITAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                    }
                    else {
                        modo = Modo::EDITAR;
                        textoJugar.setString("JUGAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                    }
                    auto tb = textoJugar.getLocalBounds();
                    textoJugar.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
                    textoJugar.setPosition({ 620 + 80, 10 + 25 + 3 });
                }
                if (modo == Modo::EDITAR && botonTerreno.getGlobalBounds().contains(posRaton)) {
                    herramienta = Herramienta::TERRENO;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonMario.getGlobalBounds().contains(posRaton)) {
                    herramienta = Herramienta::MARIO;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonRect.getGlobalBounds().contains(posRaton)) {
                    herramienta = Herramienta::RECTANGULO;
                    actualizarBotonesHerramienta();
                }

                // EMPEZAR RECTANGULO - IZQUIERDO = PONER, DERECHO = BORRAR
                if (modo == Modo::EDITAR && herramienta == Herramienta::RECTANGULO) {
                    bool encimaBoton = botonJugar.getGlobalBounds().contains(posRaton) ||
                        botonTerreno.getGlobalBounds().contains(posRaton) ||
                        botonMario.getGlobalBounds().contains(posRaton) ||
                        botonRect.getGlobalBounds().contains(posRaton);
                    if (!encimaBoton) {
                        arrastrandoRect = true;
                        if (clic->button == sf::Mouse::Button::Left) {
                            borrarConRect = false;
                            previewRect.setFillColor(sf::Color(255, 255, 0, 100));
                            previewRect.setOutlineColor(sf::Color::Yellow);
                        }
                        else if (clic->button == sf::Mouse::Button::Right) {
                            borrarConRect = true;
                            previewRect.setFillColor(sf::Color(255, 0, 0, 100));
                            previewRect.setOutlineColor(sf::Color::Red);
                        }
                        else {
                            arrastrandoRect = false;
                        }
                        if (arrastrandoRect) {
                            float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                            float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                            inicioRect = { gx, gy };
                            finRect = { gx, gy };
                        }
                    }
                }
            }

            // SOLTAR RECTANGULO -> PONER O BORRAR
            if (e->is<sf::Event::MouseButtonReleased>()) {
                auto* clic = e->getIf<sf::Event::MouseButtonReleased>();
                if (arrastrandoRect) {
                    // Solo si sueltas con el mismo boton con el que empezaste
                    bool esIzq = (clic->button == sf::Mouse::Button::Left && !borrarConRect);
                    bool esDer = (clic->button == sf::Mouse::Button::Right && borrarConRect);
                    if (esIzq || esDer) {
                        arrastrandoRect = false;
                        float x1 = std::min(inicioRect.x, finRect.x);
                        float x2 = std::max(inicioRect.x, finRect.x);
                        float y1 = std::min(inicioRect.y, finRect.y);
                        float y2 = std::max(inicioRect.y, finRect.y);
                        if (!borrarConRect) {
                            // PONER
                            for (float x = x1; x <= x2; x += tamBloque) {
                                for (float y = y1; y <= y2; y += tamBloque) {
                                    if (hayLadrilloEn(x, y) == -1) crearLadrillo(x, y);
                                }
                            }
                        }
                        else {
                            // BORRAR - borrar de atras hacia adelante para no saltar indices
                            for (int i = (int)ladrillos.size() - 1; i >= 0; i--) {
                                float lx = ladrillos[i].getPosition().x;
                                float ly = ladrillos[i].getPosition().y;
                                if (lx >= x1 && lx <= x2 && ly >= y1 && ly <= y2) {
                                    ladrillos.erase(ladrillos.begin() + i);
                                }
                            }
                        }
                    }
                }
            }
        }

        float dt = reloj.restart().asSeconds();
        if (dt > 0.016f) dt = 0.016f;

        if (modo == Modo::EDITAR) {
            sf::Vector2i posPixel = sf::Mouse::getPosition(window);
            sf::Vector2f posRaton = window.mapPixelToCoords(posPixel);
            bool encimaBoton = botonJugar.getGlobalBounds().contains(posRaton) ||
                botonTerreno.getGlobalBounds().contains(posRaton) ||
                botonMario.getGlobalBounds().contains(posRaton) ||
                botonRect.getGlobalBounds().contains(posRaton);

            if (arrastrandoRect) {
                float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                finRect = { gx, gy };
                float x1 = std::min(inicioRect.x, finRect.x);
                float y1 = std::min(inicioRect.y, finRect.y);
                float w = std::abs(finRect.x - inicioRect.x) + tamBloque;
                float h = std::abs(finRect.y - inicioRect.y) + tamBloque;
                previewRect.setPosition({ x1, y1 });
                previewRect.setSize({ w, h });
            }

            // Herramientas normales (no rectangulo) siguen como antes
            if (!arrastrandoRect && !encimaBoton && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                if (herramienta == Herramienta::TERRENO) {
                    if (hayLadrilloEn(gx, gy) == -1) crearLadrillo(gx, gy);
                }
                else if (herramienta == Herramienta::MARIO) {
                    inicioManek = { gx + tamBloque / 2.f, gy + tamBloque };
                    manek.setPosition(inicioManek);
                }
            }
            if (!arrastrandoRect && !encimaBoton && sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
                if (herramienta == Herramienta::TERRENO) {
                    float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                    float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                    int idx = hayLadrilloEn(gx, gy);
                    if (idx != -1) ladrillos.erase(ladrillos.begin() + idx);
                }
                // RECTANGULO ya no borra aqui uno a uno, borra con arrastrar
            }
            manek.setTexture(frames[0]);
            float mx = (int)(inicioManek.x / tamBloque) * tamBloque;
            float my = (int)((inicioManek.y - 1) / tamBloque) * tamBloque;
            marcadorInicio.setPosition({ mx, my });
        }

        if (modo == Modo::JUGAR) {
            float velocidadX = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
                velocidadX = -140;
                if (mirandoDerecha) mirandoDerecha = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
                velocidadX = 140;
                if (!mirandoDerecha) mirandoDerecha = true;
            }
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

        window.clear(colorFondo);
        if (modo == Modo::EDITAR) {
            window.draw(rejillaChica);
            for (auto& linea : rejillaGorda) window.draw(linea);
            window.draw(marcadorInicio);
        }
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        if (modo == Modo::EDITAR && arrastrandoRect) window.draw(previewRect);
        window.draw(manek);

        window.draw(botonJugar);
        window.draw(topJugar);
        window.draw(rayasJugar);
        if (tieneFuente) window.draw(textoJugar);

        if (modo == Modo::EDITAR) {
            window.draw(botonTerreno);
            window.draw(topTerreno);
            window.draw(rayasTerreno);
            window.draw(iconoTerreno);
            window.draw(botonMario);
            window.draw(topMario);
            window.draw(rayasMario);
            window.draw(iconoManek);
            window.draw(botonRect);
            window.draw(topRect);
            window.draw(rayasRect);
            window.draw(iconoRect);
            window.draw(iconoRectBorde);
        }
        window.display();
    }
}
