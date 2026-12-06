#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <tuple>
#include <cmath>
#include <algorithm>

enum class Modo { EDITAR, JUGAR };
enum class Herramienta { MARIO, RECT_SUELO, RECT_BLOCK, META, TRAMPOLIN, MONEDA, BLOQUE_MONEDA, BLOQUE_MULTI };

int main() {
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Super Mario Maker by an aporocrat.");
    window.setFramerateLimit(60);

    float mundoAncho = 10000;
    float mundoAlto = 600;

    sf::View vistaMundo(sf::FloatRect({ 0.f, 0.f }, { 800.f, 600.f }));
    vistaMundo.setCenter({ 400, 300 });
    sf::View vistaUI = window.getDefaultView();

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
    for (float x = 0; x <= mundoAncho; x += tamChico) {
        rejillaChica.append(sf::Vertex({ x, 0 }, colorChica));
        rejillaChica.append(sf::Vertex({ x, mundoAlto }, colorChica));
    }
    for (float y = 0; y <= mundoAlto; y += tamChico) {
        rejillaChica.append(sf::Vertex({ 0, y }, colorChica));
        rejillaChica.append(sf::Vertex({ mundoAncho, y }, colorChica));
    }
    std::vector<sf::RectangleShape> rejillaGorda;
    sf::Color colorGorda(255, 255, 255, 180);
    float grosor = 3.f;
    for (float x = 0; x <= mundoAncho; x += tamBloque) {
        sf::RectangleShape linea({ grosor, mundoAlto });
        linea.setPosition({ x - grosor / 2, 0 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }
    for (float y = 0; y <= mundoAlto; y += tamBloque) {
        sf::RectangleShape linea({ mundoAncho, grosor });
        linea.setPosition({ 0, y - grosor / 2 });
        linea.setFillColor(colorGorda);
        rejillaGorda.push_back(linea);
    }

    sf::Texture texturaSuelo;
    if (!texturaSuelo.loadFromFile("ground.png")) {
        sf::Image img({ 80, 80 }, sf::Color(139, 69, 19));
        texturaSuelo.loadFromImage(img);
    }
    sf::Texture texturaBlock;
    if (!texturaBlock.loadFromFile("block.png")) {
        sf::Image img({ 80, 80 }, sf::Color(255, 180, 180));
        texturaBlock.loadFromImage(img);
    }
    sf::Texture texturaCoinBlock;
    if (!texturaCoinBlock.loadFromFile("coin_block.png")) {
        sf::Image img({ 80, 80 }, sf::Color(255, 180, 0));
        texturaCoinBlock.loadFromImage(img);
    }
    sf::Texture texturaEmptyBlock;
    if (!texturaEmptyBlock.loadFromFile("empty_block.png")) {
        sf::Image img({ 80, 80 }, sf::Color(150, 80, 20));
        texturaEmptyBlock.loadFromImage(img);
    }
    // NUEVO: solo para la leyenda, el sprite con la moneda dentro
    sf::Texture texturaMultiLeyenda;
    if (!texturaMultiLeyenda.loadFromFile("multiple_coins_block.png")) {
        sf::Image img({ 80, 80 }, sf::Color(255, 180, 0));
        texturaMultiLeyenda.loadFromImage(img);
    }
    else {
        sf::Image img = texturaMultiLeyenda.copyToImage();
        img.createMaskFromColor(sf::Color::White);
        texturaMultiLeyenda.loadFromImage(img);
    }

    sf::Texture texturaMoneda;
    if (!texturaMoneda.loadFromFile("coin.png")) {
        sf::Image img({ 32, 32 }, sf::Color(255, 215, 0));
        texturaMoneda.loadFromImage(img);
    }
    else {
        sf::Image img = texturaMoneda.copyToImage();
        img.createMaskFromColor(sf::Color::White);
        texturaMoneda.loadFromImage(img);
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
    Herramienta herramienta = Herramienta::RECT_SUELO;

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
    auto [botonMario, topMario, rayasMario, textoMario] = hacerBoton(10, 10, 60, 50, "");
    auto [botonRectSuelo, topRectSuelo, rayasRectSuelo, textoRectSuelo] = hacerBoton(80, 10, 60, 50, "");
    auto [botonRectBlock, topRectBlock, rayasRectBlock, textoRectBlock] = hacerBoton(150, 10, 60, 50, "");
    auto [botonMeta, topMeta, rayasMeta, textoMeta] = hacerBoton(220, 10, 60, 50, "");
    auto [botonTrampolin, topTrampolin, rayasTrampolin, textoTrampolin] = hacerBoton(290, 10, 60, 50, "");
    auto [botonMoneda, topMoneda, rayasMoneda, textoMoneda] = hacerBoton(360, 10, 60, 50, "");
    auto [botonBloqueMoneda, topBloqueMoneda, rayasBloqueMoneda, textoBloqueMoneda] = hacerBoton(430, 10, 60, 50, "");
    auto [botonMulti, topMulti, rayasMulti, textoMulti] = hacerBoton(500, 10, 60, 50, "");

    sf::Sprite iconoManek(frames[0]);
    {
        auto s = frames[0].getSize();
        float escala = 36.f / (float)s.y;
        float ancho = s.x * escala;
        iconoManek.setScale({ escala, escala });
        iconoManek.setPosition({ 10 + (60 - ancho) / 2.f, 10 + 12 });
    }
    sf::RectangleShape iconoRectSuelo;
    {
        iconoRectSuelo.setSize({ 36, 28 });
        iconoRectSuelo.setPosition({ 80 + 12, 10 + 15 });
        iconoRectSuelo.setFillColor(sf::Color(139, 69, 19, 180));
        iconoRectSuelo.setOutlineColor(sf::Color::White);
        iconoRectSuelo.setOutlineThickness(3);
    }
    sf::Sprite iconoBlock(texturaBlock);
    {
        auto s = texturaBlock.getSize();
        iconoBlock.setScale({ 36.f / s.x, 28.f / s.y });
        iconoBlock.setPosition({ 150 + 12, 10 + 15 });
    }

    sf::Texture texturaMeta;
    if (!texturaMeta.loadFromFile("flagpole.png")) {
        sf::Image img({ 20, 160 }, sf::Color::Green);
        texturaMeta.loadFromImage(img);
    }
    sf::Sprite metaSprite(texturaMeta);
    sf::Vector2f posMeta = { mundoAncho - 100, 520 };
    bool ganado = false;

    auto actualizarMetaVisual = [&]() {
        auto s = texturaMeta.getSize();
        float escala = tamBloque / (float)s.x;
        metaSprite.setScale({ escala, escala });
        auto b = metaSprite.getLocalBounds();
        metaSprite.setOrigin({ b.size.x / 2.f, b.size.y });
        metaSprite.setPosition(posMeta);
        };
    actualizarMetaVisual();

    sf::Texture texturaIconoMeta;
    if (!texturaIconoMeta.loadFromFile("flagpole_icon.png")) {
        sf::Image img({ 20, 20 }, sf::Color::Green);
        texturaIconoMeta.loadFromImage(img);
    }
    else {
        sf::Image img = texturaIconoMeta.copyToImage();
        img.createMaskFromColor(sf::Color::White);
        texturaIconoMeta.loadFromImage(img);
    }
    sf::Sprite iconoMeta(texturaIconoMeta);
    {
        auto s = texturaIconoMeta.getSize();
        float escalaIcono = 32.f / (float)s.y;
        iconoMeta.setScale({ escalaIcono, escalaIcono });
        auto b = iconoMeta.getLocalBounds();
        iconoMeta.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
        iconoMeta.setPosition({ 220 + 30, 10 + 25 });
    }

    sf::RectangleShape iconoTrampolinTop;
    sf::RectangleShape iconoTrampolinBase;
    sf::RectangleShape iconoTrampolinPataIzq;
    sf::RectangleShape iconoTrampolinPataDer;
    {
        iconoTrampolinTop.setSize({ 36, 10 });
        iconoTrampolinTop.setPosition({ 290 + 12, 10 + 16 });
        iconoTrampolinTop.setFillColor(sf::Color(50, 220, 80));
        iconoTrampolinTop.setOutlineColor(sf::Color::White);
        iconoTrampolinTop.setOutlineThickness(1.5f);
        iconoTrampolinBase.setSize({ 36, 10 });
        iconoTrampolinBase.setPosition({ 290 + 12, 10 + 32 });
        iconoTrampolinBase.setFillColor(sf::Color(230, 90, 30));
        iconoTrampolinBase.setOutlineColor(sf::Color::White);
        iconoTrampolinBase.setOutlineThickness(1.5f);
        iconoTrampolinPataIzq.setSize({ 4, 6 });
        iconoTrampolinPataIzq.setPosition({ 290 + 12 + 5, 10 + 26 });
        iconoTrampolinPataIzq.setFillColor(sf::Color::Black);
        iconoTrampolinPataDer.setSize({ 4, 6 });
        iconoTrampolinPataDer.setPosition({ 290 + 12 + 27, 10 + 26 });
        iconoTrampolinPataDer.setFillColor(sf::Color::Black);
    }

    sf::Sprite iconoMoneda(texturaMoneda);
    {
        auto s = texturaMoneda.getSize();
        float escalaX = 28.f / (float)s.x;
        float escalaY = 32.f / (float)s.y;
        iconoMoneda.setScale({ escalaX, escalaY });
        auto b = iconoMoneda.getLocalBounds();
        iconoMoneda.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
        iconoMoneda.setPosition({ 360 + 30, 10 + 25 });
    }
    sf::Sprite iconoBloqueMoneda(texturaCoinBlock);
    {
        auto s = texturaCoinBlock.getSize();
        iconoBloqueMoneda.setScale({ 36.f / s.x, 28.f / s.y });
        iconoBloqueMoneda.setPosition({ 430 + 12, 10 + 15 });
    }
    // NUEVO: icono leyenda = multiple_coins_block.png
    sf::Sprite iconoMulti(texturaMultiLeyenda);
    {
        auto s = texturaMultiLeyenda.getSize();
        iconoMulti.setScale({ 36.f / s.x, 28.f / s.y });
        iconoMulti.setPosition({ 500 + 12, 10 + 15 });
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
        reset(botonMario, topMario);
        reset(botonRectSuelo, topRectSuelo);
        reset(botonRectBlock, topRectBlock);
        reset(botonMeta, topMeta);
        reset(botonTrampolin, topTrampolin);
        reset(botonMoneda, topMoneda);
        reset(botonBloqueMoneda, topBloqueMoneda);
        reset(botonMulti, topMulti);
        if (herramienta == Herramienta::MARIO) activo(botonMario, topMario);
        else if (herramienta == Herramienta::RECT_SUELO) activo(botonRectSuelo, topRectSuelo);
        else if (herramienta == Herramienta::RECT_BLOCK) activo(botonRectBlock, topRectBlock);
        else if (herramienta == Herramienta::META) activo(botonMeta, topMeta);
        else if (herramienta == Herramienta::TRAMPOLIN) activo(botonTrampolin, topTrampolin);
        else if (herramienta == Herramienta::BLOQUE_MONEDA) activo(botonBloqueMoneda, topBloqueMoneda);
        else if (herramienta == Herramienta::BLOQUE_MULTI) activo(botonMulti, topMulti);
        else activo(botonMoneda, topMoneda);
        };
    actualizarBotonesHerramienta();

    std::vector<sf::Sprite> ladrillos;
    std::vector<sf::Sprite> ladrillosBlock;

    struct BloqueMoneda {
        sf::Vector2f pos;
        bool activo = true;
    };
    std::vector<BloqueMoneda> bloquesMoneda;

    // NUEVO: Bloque multi
    // estado: 0 = normal (?), 1 = activo (suelta), 2 = inactivo (usado)
    struct BloqueMulti {
        sf::Vector2f pos;
        int estado = 0;
        float tiempoRestante = 0.f;
    };
    std::vector<BloqueMulti> bloquesMulti;
    const float DURACION_MULTI = 3.f; // cambia esto si quieres mas/menos tiempo activo

    struct MonedaVoladora {
        sf::Vector2f pos;
        float vy = -600;
        float vida = 0.6f;
    };
    std::vector<MonedaVoladora> monedasVoladoras;

    // NUEVO: monedas que caen hacia abajo al golpear el multi
    struct MonedaCayendo {
        sf::Vector2f pos;
        float vy = 150.f;
        float vida = 1.5f;
    };
    std::vector<MonedaCayendo> monedasCayendo;

    auto crearLadrillo = [&](float x, float y) {
        sf::Sprite ladrillo(texturaSuelo);
        ladrillo.setPosition({ x, y });
        auto tam = texturaSuelo.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
        ladrillos.push_back(ladrillo);
        };
    auto crearBlock = [&](float x, float y) {
        sf::Sprite ladrillo(texturaBlock);
        ladrillo.setPosition({ x, y });
        auto tam = texturaBlock.getSize();
        ladrillo.setScale({ tamBloque / tam.x, tamBloque / tam.y });
        ladrillosBlock.push_back(ladrillo);
        };
    auto crearBloqueMoneda = [&](float x, float y) {
        BloqueMoneda b;
        b.pos = { x, y };
        b.activo = true;
        bloquesMoneda.push_back(b);
        };
    auto hayBloqueMonedaEn = [&](float x, float y) -> bool {
        for (auto& b : bloquesMoneda) if (b.pos.x == x && b.pos.y == y) return true;
        return false;
        };
    auto crearBloqueMulti = [&](float x, float y) {
        BloqueMulti b;
        b.pos = { x, y };
        b.estado = 0;
        b.tiempoRestante = 0.f;
        bloquesMulti.push_back(b);
        };
    auto hayBloqueMultiEn = [&](float x, float y) -> bool {
        for (auto& b : bloquesMulti) if (b.pos.x == x && b.pos.y == y) return true;
        return false;
        };
    for (float x = 0; x < 800; x += tamBloque) crearLadrillo(x, 520);

    auto hayLadrilloEn = [&](float x, float y) -> bool {
        for (auto& l : ladrillos) if (l.getPosition().x == x && l.getPosition().y == y) return true;
        for (auto& l : ladrillosBlock) if (l.getPosition().x == x && l.getPosition().y == y) return true;
        for (auto& b : bloquesMoneda) if (b.pos.x == x && b.pos.y == y) return true;
        for (auto& b : bloquesMulti) if (b.pos.x == x && b.pos.y == y) return true;
        return false;
        };

    struct Trampolin {
        sf::RectangleShape top;
        sf::RectangleShape base;
        sf::RectangleShape pataIzq;
        sf::RectangleShape pataDer;
        sf::RectangleShape palo1;
        sf::RectangleShape palo2;
        float anim = 0;
        float topYBase = 0;
        float topHBase = 0;
        float x = 0;
        float yBottom = 0;
    };
    std::vector<Trampolin> trampolines;

    auto crearTrampolin = [&](float x, float yBottom) {
        Trampolin t;
        t.x = x;
        t.yBottom = yBottom;
        t.top.setSize({ tamBloque, 10 });
        t.top.setPosition({ x, yBottom - 32 });
        t.top.setFillColor(sf::Color(50, 220, 80));
        t.top.setOutlineColor(sf::Color::White);
        t.top.setOutlineThickness(2);
        t.topYBase = yBottom - 32;
        t.topHBase = 10;
        t.base.setSize({ tamBloque, 10 });
        t.base.setPosition({ x, yBottom - 10 });
        t.base.setFillColor(sf::Color(230, 90, 30));
        t.base.setOutlineColor(sf::Color(90, 30, 5));
        t.base.setOutlineThickness(2);
        t.pataIzq.setSize({ 5, 8 });
        t.pataIzq.setPosition({ x + 5, yBottom - 18 });
        t.pataIzq.setFillColor(sf::Color::Black);
        t.pataDer.setSize({ 5, 8 });
        t.pataDer.setPosition({ x + tamBloque - 10, yBottom - 18 });
        t.pataDer.setFillColor(sf::Color::Black);
        float centroX = x + tamBloque / 2.f;
        float centroY = yBottom - 20;
        t.palo1.setSize({ 32, 4 });
        t.palo1.setOrigin({ 16, 2 });
        t.palo1.setPosition({ centroX, centroY });
        t.palo1.setRotation(sf::degrees(35));
        t.palo1.setFillColor(sf::Color::Black);
        t.palo2.setSize({ 32, 4 });
        t.palo2.setOrigin({ 16, 2 });
        t.palo2.setPosition({ centroX, centroY });
        t.palo2.setRotation(sf::degrees(-35));
        t.palo2.setFillColor(sf::Color::Black);
        trampolines.push_back(t);
        };
    auto hayTrampolinEn = [&](float x, float yBottom) -> bool {
        for (auto& t : trampolines) {
            if (t.base.getPosition().x == x && t.base.getPosition().y + 10 == yBottom) return true;
        }
        return false;
        };

    auto cajaTrampolin = [&](Trampolin& t) {
        return sf::FloatRect({ t.x, t.topYBase }, { tamBloque, 32.f });
        };

    struct Moneda {
        float fase = 0;
        float baseX = 0;
        float baseY = 0;
    };
    std::vector<Moneda> monedas;
    int monedasCogidas = 0;
    std::vector<Moneda> monedasOriginales;

    auto crearMoneda = [&](float x, float y) {
        Moneda m;
        m.baseX = x + tamBloque / 2.f;
        m.baseY = y + tamBloque / 2.f;
        m.fase = (x + y) * 0.05f;
        monedas.push_back(m);
        };
    auto hayMonedaEn = [&](float x, float y) -> bool {
        float cx = x + tamBloque / 2.f;
        float cy = y + tamBloque / 2.f;
        for (auto& m : monedas) {
            if (m.baseX == cx && m.baseY == cy) return true;
        }
        return false;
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
    float fuerzaSalto = -800;
    float fuerzaTrampolin = -1250;
    bool enSuelo = true;
    float velocidadMov = 300;
    float tiempoGlobal = 0;

    sf::RectangleShape marcadorInicio({ tamBloque, tamBloque });
    marcadorInicio.setFillColor(sf::Color(255, 255, 0, 80));
    marcadorInicio.setOutlineColor(sf::Color::Yellow);
    marcadorInicio.setOutlineThickness(3);

    sf::Text textoGanaste(fuente, "NIVEL COMPLETADO!", 48);
    textoGanaste.setFillColor(sf::Color::Yellow);
    textoGanaste.setOutlineColor(sf::Color::Black);
    textoGanaste.setOutlineThickness(4);
    {
        auto tb = textoGanaste.getLocalBounds();
        textoGanaste.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
        textoGanaste.setPosition({ 400, 250 });
    }
    sf::Text textoGanaste2(fuente, "Dale a EDITAR para seguir creando", 22);
    textoGanaste2.setFillColor(sf::Color::White);
    textoGanaste2.setOutlineColor(sf::Color::Black);
    textoGanaste2.setOutlineThickness(3);
    {
        auto tb = textoGanaste2.getLocalBounds();
        textoGanaste2.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
        textoGanaste2.setPosition({ 400, 310 });
    }
    sf::RectangleShape fondoGanaste({ 800, 600 });
    fondoGanaste.setFillColor(sf::Color(0, 0, 0, 120));

    sf::Text textoMonedas(fuente, "x 0", 24);
    textoMonedas.setFillColor(sf::Color::White);
    textoMonedas.setOutlineColor(sf::Color::Black);
    textoMonedas.setOutlineThickness(3);
    textoMonedas.setPosition({ 540, 70 });
    sf::Sprite iconoMonedaContador(texturaMoneda);
    {
        auto s = texturaMoneda.getSize();
        iconoMonedaContador.setScale({ 18.f / (float)s.x, 22.f / (float)s.y });
        auto b = iconoMonedaContador.getLocalBounds();
        iconoMonedaContador.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
        iconoMonedaContador.setPosition({ 520, 82 });
    }

    auto resetearMonedas = [&]() {
        monedas = monedasOriginales;
        monedasCogidas = 0;
        textoMonedas.setString("x 0");
        };

    auto resetearBloquesMoneda = [&]() {
        monedasVoladoras.clear();
        for (auto& b : bloquesMoneda) {
            b.activo = true;
        }
        };
    auto resetearBloquesMulti = [&]() {
        monedasCayendo.clear();
        for (auto& b : bloquesMulti) {
            b.estado = 0;
            b.tiempoRestante = 0.f;
        }
        };

    bool arrastrandoRect = false;
    bool borrarConRect = false;
    sf::Vector2f inicioRect = { 0, 0 };
    sf::Vector2f finRect = { 0, 0 };
    sf::RectangleShape previewRect;
    previewRect.setFillColor(sf::Color(255, 255, 255, 100));
    previewRect.setOutlineColor(sf::Color::Yellow);
    previewRect.setOutlineThickness(3);

    auto esRectangulo = [&]() {
        return herramienta == Herramienta::RECT_SUELO || herramienta == Herramienta::RECT_BLOCK || herramienta == Herramienta::TRAMPOLIN || herramienta == Herramienta::MONEDA || herramienta == Herramienta::BLOQUE_MONEDA || herramienta == Herramienta::BLOQUE_MULTI;
        };

    auto centrarCamaraEn = [&](float x) {
        float cx = std::clamp(x, 400.f, mundoAncho - 400.f);
        vistaMundo.setCenter({ cx, 300 });
        };

    while (window.isOpen()) {
        while (auto e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) window.close();
            if (e->is<sf::Event::Resized>()) {
                vistaUI = window.getDefaultView();
            }

            if (e->is<sf::Event::MouseButtonPressed>()) {
                auto* clic = e->getIf<sf::Event::MouseButtonPressed>();
                sf::Vector2f posUI = window.mapPixelToCoords({ clic->position.x, clic->position.y }, vistaUI);
                sf::Vector2f posRaton = window.mapPixelToCoords({ clic->position.x, clic->position.y }, vistaMundo);

                if (botonJugar.getGlobalBounds().contains(posUI)) {
                    if (modo == Modo::EDITAR) {
                        modo = Modo::JUGAR;
                        textoJugar.setString("EDITAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                        ganado = false;
                        resetearMonedas();
                        resetearBloquesMoneda();
                        resetearBloquesMulti();
                        centrarCamaraEn(inicioManek.x);
                    }
                    else {
                        modo = Modo::EDITAR;
                        textoJugar.setString("JUGAR");
                        manek.setPosition(inicioManek);
                        velocidadY = 0;
                        ganado = false;
                        resetearMonedas();
                        resetearBloquesMoneda();
                        resetearBloquesMulti();
                        centrarCamaraEn(inicioManek.x);
                    }
                    auto tb = textoJugar.getLocalBounds();
                    textoJugar.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
                    textoJugar.setPosition({ 620 + 80, 10 + 25 + 3 });
                }
                if (modo == Modo::EDITAR && botonMario.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::MARIO;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonRectSuelo.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::RECT_SUELO;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonRectBlock.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::RECT_BLOCK;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonMeta.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::META;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonTrampolin.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::TRAMPOLIN;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonMoneda.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::MONEDA;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonBloqueMoneda.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::BLOQUE_MONEDA;
                    actualizarBotonesHerramienta();
                }
                if (modo == Modo::EDITAR && botonMulti.getGlobalBounds().contains(posUI)) {
                    herramienta = Herramienta::BLOQUE_MULTI;
                    actualizarBotonesHerramienta();
                }

                if (modo == Modo::EDITAR && esRectangulo()) {
                    bool encimaBoton = botonJugar.getGlobalBounds().contains(posUI) ||
                        botonMario.getGlobalBounds().contains(posUI) ||
                        botonRectSuelo.getGlobalBounds().contains(posUI) ||
                        botonRectBlock.getGlobalBounds().contains(posUI) ||
                        botonMeta.getGlobalBounds().contains(posUI) ||
                        botonTrampolin.getGlobalBounds().contains(posUI) ||
                        botonMoneda.getGlobalBounds().contains(posUI) ||
                        botonBloqueMoneda.getGlobalBounds().contains(posUI) ||
                        botonMulti.getGlobalBounds().contains(posUI);
                    if (!encimaBoton) {
                        arrastrandoRect = true;
                        if (clic->button == sf::Mouse::Button::Left) {
                            borrarConRect = false;
                            if (herramienta == Herramienta::TRAMPOLIN) {
                                previewRect.setFillColor(sf::Color(50, 220, 80, 100));
                                previewRect.setOutlineColor(sf::Color::Green);
                            }
                            else if (herramienta == Herramienta::MONEDA) {
                                previewRect.setFillColor(sf::Color(255, 215, 0, 100));
                                previewRect.setOutlineColor(sf::Color(255, 215, 0));
                            }
                            else if (herramienta == Herramienta::BLOQUE_MONEDA) {
                                previewRect.setFillColor(sf::Color(255, 180, 0, 100));
                                previewRect.setOutlineColor(sf::Color(255, 180, 0));
                            }
                            else if (herramienta == Herramienta::BLOQUE_MULTI) {
                                previewRect.setFillColor(sf::Color(255, 180, 0, 100));
                                previewRect.setOutlineColor(sf::Color(255, 180, 0));
                            }
                            else {
                                previewRect.setFillColor(sf::Color(255, 255, 0, 100));
                                previewRect.setOutlineColor(sf::Color::Yellow);
                            }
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

            if (e->is<sf::Event::MouseButtonReleased>()) {
                auto* clic = e->getIf<sf::Event::MouseButtonReleased>();
                if (arrastrandoRect) {
                    bool esIzq = (clic->button == sf::Mouse::Button::Left && !borrarConRect);
                    bool esDer = (clic->button == sf::Mouse::Button::Right && borrarConRect);
                    if (esIzq || esDer) {
                        arrastrandoRect = false;
                        float x1 = std::min(inicioRect.x, finRect.x);
                        float x2 = std::max(inicioRect.x, finRect.x);
                        float y1 = std::min(inicioRect.y, finRect.y);
                        float y2 = std::max(inicioRect.y, finRect.y);
                        if (!borrarConRect) {
                            for (float x = x1; x <= x2; x += tamBloque) {
                                for (float y = y1; y <= y2; y += tamBloque) {
                                    if (herramienta == Herramienta::TRAMPOLIN) {
                                        if (hayLadrilloEn(x, y)) continue;
                                        float yBottom = y + tamBloque;
                                        if (!hayTrampolinEn(x, yBottom)) crearTrampolin(x, yBottom);
                                    }
                                    else if (herramienta == Herramienta::MONEDA) {
                                        if (hayLadrilloEn(x, y)) continue;
                                        if (hayMonedaEn(x, y)) continue;
                                        float yBottom = y + tamBloque;
                                        if (hayTrampolinEn(x, yBottom)) continue;
                                        crearMoneda(x, y);
                                        monedasOriginales = monedas;
                                    }
                                    else if (herramienta == Herramienta::BLOQUE_MONEDA) {
                                        if (!hayLadrilloEn(x, y) && !hayBloqueMonedaEn(x, y)) crearBloqueMoneda(x, y);
                                    }
                                    else if (herramienta == Herramienta::BLOQUE_MULTI) {
                                        if (!hayLadrilloEn(x, y) && !hayBloqueMultiEn(x, y)) crearBloqueMulti(x, y);
                                    }
                                    else if (!hayLadrilloEn(x, y)) {
                                        if (herramienta == Herramienta::RECT_SUELO) crearLadrillo(x, y);
                                        else crearBlock(x, y);
                                    }
                                }
                            }
                        }
                        else {
                            for (int i = (int)ladrillos.size() - 1; i >= 0; i--) {
                                float lx = ladrillos[i].getPosition().x;
                                float ly = ladrillos[i].getPosition().y;
                                if (lx >= x1 && lx <= x2 && ly >= y1 && ly <= y2) ladrillos.erase(ladrillos.begin() + i);
                            }
                            for (int i = (int)ladrillosBlock.size() - 1; i >= 0; i--) {
                                float lx = ladrillosBlock[i].getPosition().x;
                                float ly = ladrillosBlock[i].getPosition().y;
                                if (lx >= x1 && lx <= x2 && ly >= y1 && ly <= y2) ladrillosBlock.erase(ladrillosBlock.begin() + i);
                            }
                            for (int i = (int)bloquesMoneda.size() - 1; i >= 0; i--) {
                                float bx = bloquesMoneda[i].pos.x;
                                float by = bloquesMoneda[i].pos.y;
                                if (bx >= x1 && bx <= x2 && by >= y1 && by <= y2) bloquesMoneda.erase(bloquesMoneda.begin() + i);
                            }
                            for (int i = (int)bloquesMulti.size() - 1; i >= 0; i--) {
                                float bx = bloquesMulti[i].pos.x;
                                float by = bloquesMulti[i].pos.y;
                                if (bx >= x1 && bx <= x2 && by >= y1 && by <= y2) bloquesMulti.erase(bloquesMulti.begin() + i);
                            }
                            for (int i = (int)trampolines.size() - 1; i >= 0; i--) {
                                float tx = trampolines[i].base.getPosition().x;
                                float ty = trampolines[i].base.getPosition().y;
                                if (tx >= x1 && tx <= x2 && ty >= y1 - 40 && ty <= y2 + 40) trampolines.erase(trampolines.begin() + i);
                            }
                            for (int i = (int)monedas.size() - 1; i >= 0; i--) {
                                float mx = monedas[i].baseX - tamBloque / 2.f;
                                float my = monedas[i].baseY - tamBloque / 2.f;
                                if (mx >= x1 - 1 && mx <= x2 + 1 && my >= y1 - 1 && my <= y2 + 1) monedas.erase(monedas.begin() + i);
                            }
                            monedasOriginales = monedas;
                        }
                    }
                }
            }
        }

        float dt = reloj.restart().asSeconds();
        if (dt > 0.016f) dt = 0.016f;
        tiempoGlobal += dt;

        if (modo == Modo::EDITAR) {
            float velCam = 500 * dt;
            sf::Vector2i posPixel = sf::Mouse::getPosition(window);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                vistaMundo.move({ -velCam, 0 });
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                vistaMundo.move({ velCam, 0 });
            }
            if (posPixel.x > 780 && posPixel.x < 800) vistaMundo.move({ velCam, 0 });
            if (posPixel.x < 20 && posPixel.x >= 0) vistaMundo.move({ -velCam, 0 });

            auto c = vistaMundo.getCenter();
            c.x = std::clamp(c.x, 400.f, mundoAncho - 400.f);
            c.y = 300;
            vistaMundo.setCenter(c);

            sf::Vector2f posRaton = window.mapPixelToCoords(posPixel, vistaMundo);
            sf::Vector2f posUI = window.mapPixelToCoords(posPixel, vistaUI);
            bool encimaBoton = botonJugar.getGlobalBounds().contains(posUI) ||
                botonMario.getGlobalBounds().contains(posUI) ||
                botonRectSuelo.getGlobalBounds().contains(posUI) ||
                botonRectBlock.getGlobalBounds().contains(posUI) ||
                botonMeta.getGlobalBounds().contains(posUI) ||
                botonTrampolin.getGlobalBounds().contains(posUI) ||
                botonMoneda.getGlobalBounds().contains(posUI) ||
                botonBloqueMoneda.getGlobalBounds().contains(posUI) ||
                botonMulti.getGlobalBounds().contains(posUI);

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

            if (!arrastrandoRect && !encimaBoton && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                if (herramienta == Herramienta::MARIO) {
                    float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                    float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                    inicioManek = { gx + tamBloque / 2.f, gy + tamBloque };
                    manek.setPosition(inicioManek);
                }
                if (herramienta == Herramienta::META) {
                    float gx = (int)(posRaton.x / tamBloque) * tamBloque;
                    float gy = (int)(posRaton.y / tamBloque) * tamBloque;
                    float centroX = gx + tamBloque / 2.f;
                    float sueloY = gy + tamBloque;
                    for (auto& l : ladrillos) {
                        float lx = l.getPosition().x;
                        if (lx == gx) {
                            float ly = l.getPosition().y;
                            if (ly >= gy && ly < sueloY) sueloY = ly;
                        }
                    }
                    for (auto& l : ladrillosBlock) {
                        float lx = l.getPosition().x;
                        if (lx == gx) {
                            float ly = l.getPosition().y;
                            if (ly >= gy && ly < sueloY) sueloY = ly;
                        }
                    }
                    posMeta = { centroX, sueloY };
                    actualizarMetaVisual();
                }
            }
            manek.setTexture(frames[0]);
            float mx = (int)(inicioManek.x / tamBloque) * tamBloque;
            float my = (int)((inicioManek.y - 1) / tamBloque) * tamBloque;
            marcadorInicio.setPosition({ mx, my });
        }

        for (int i = (int)monedasVoladoras.size() - 1; i >= 0; i--) {
            auto& mv = monedasVoladoras[i];
            mv.vida -= dt;
            mv.vy += 1800 * dt;
            mv.pos.y += mv.vy * dt;
            if (mv.vida <= 0) monedasVoladoras.erase(monedasVoladoras.begin() + i);
        }
        // NUEVO: actualizar monedas que caen hacia abajo
        for (int i = (int)monedasCayendo.size() - 1; i >= 0; i--) {
            auto& mc = monedasCayendo[i];
            mc.vida -= dt;
            mc.vy += 1800 * dt;
            mc.pos.y += mc.vy * dt;
            if (mc.vida <= 0) monedasCayendo.erase(monedasCayendo.begin() + i);
        }
        // NUEVO: temporizador del bloque multi
        for (auto& b : bloquesMulti) {
            if (b.estado == 1) {
                b.tiempoRestante -= dt;
                if (b.tiempoRestante <= 0.f) {
                    b.estado = 2; // inactivo
                    b.tiempoRestante = 0.f;
                }
            }
        }

        if (modo == Modo::JUGAR && !ganado) {
            float velocidadX = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
                velocidadX = -velocidadMov;
                if (mirandoDerecha) mirandoDerecha = false;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
                velocidadX = velocidadMov;
                if (!mirandoDerecha) mirandoDerecha = true;
            }
            if (velocidadX != 0 && enSuelo) {
                tiempoAcumulado += dt;
                if (tiempoAcumulado > 0.15f) {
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
                for (auto& ladrillo : ladrillosBlock) {
                    sf::FloatRect bloque = ladrillo.getGlobalBounds();
                    if (caja.findIntersection(bloque)) {
                        if (velocidadX > 0) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                        else if (velocidadX < 0) manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                        caja = manek.getGlobalBounds();
                    }
                }
                for (auto& b : bloquesMoneda) {
                    sf::FloatRect bloque({ b.pos.x, b.pos.y }, { tamBloque, tamBloque });
                    if (caja.findIntersection(bloque)) {
                        if (velocidadX > 0) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                        else if (velocidadX < 0) manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                        caja = manek.getGlobalBounds();
                    }
                }
                // NUEVO: colision lateral con multi (es solido como los demas)
                for (auto& bm : bloquesMulti) {
                    sf::FloatRect bloque({ bm.pos.x, bm.pos.y }, { tamBloque, tamBloque });
                    if (caja.findIntersection(bloque)) {
                        if (velocidadX > 0) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                        else if (velocidadX < 0) manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                        caja = manek.getGlobalBounds();
                    }
                }
                for (auto& t : trampolines) {
                    sf::FloatRect bloque = cajaTrampolin(t);
                    if (caja.findIntersection(bloque)) {
                        float pies = manek.getPosition().y;
                        float cabeza = pies - caja.size.y;
                        bool deLado = (pies > bloque.position.y + 8) && (cabeza < bloque.position.y + bloque.size.y - 2);
                        if (deLado) {
                            if (velocidadX > 0) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                            else if (velocidadX < 0) manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                            else {
                                float centroTramp = bloque.position.x + bloque.size.x / 2.f;
                                if (manek.getPosition().x < centroTramp) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                                else manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                            }
                            caja = manek.getGlobalBounds();
                        }
                    }
                }
            }

            float piesAntesY = manek.getPosition().y;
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
                for (auto& ladrillo : ladrillosBlock) {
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
                for (auto& b : bloquesMoneda) {
                    sf::FloatRect bloque({ b.pos.x, b.pos.y }, { tamBloque, tamBloque });
                    if (caja.findIntersection(bloque)) {
                        if (velocidadY > 0) {
                            manek.setPosition({ manek.getPosition().x, bloque.position.y });
                            velocidadY = 0;
                            enSuelo = true;
                        }
                        else if (velocidadY < 0) {
                            manek.setPosition({ manek.getPosition().x, bloque.position.y + bloque.size.y + caja.size.y });
                            velocidadY = 0;
                            if (b.activo) {
                                b.activo = false;
                                MonedaVoladora mv;
                                mv.pos = { bloque.position.x + bloque.size.x / 2.f, bloque.position.y - 20 };
                                mv.vy = -650;
                                mv.vida = 0.6f;
                                monedasVoladoras.push_back(mv);
                                monedasCogidas++;
                                textoMonedas.setString("x " + std::to_string(monedasCogidas));
                            }
                        }
                        caja = manek.getGlobalBounds();
                    }
                }
                // NUEVO: golpeo del bloque multi
                for (auto& bm : bloquesMulti) {
                    sf::FloatRect bloque({ bm.pos.x, bm.pos.y }, { tamBloque, tamBloque });
                    if (caja.findIntersection(bloque)) {
                        if (velocidadY > 0) {
                            manek.setPosition({ manek.getPosition().x, bloque.position.y });
                            velocidadY = 0;
                            enSuelo = true;
                        }
                        else if (velocidadY < 0) {
                            manek.setPosition({ manek.getPosition().x, bloque.position.y + bloque.size.y + caja.size.y });
                            velocidadY = 0;
                            if (bm.estado == 0) {
                                bm.estado = 1;
                                bm.tiempoRestante = DURACION_MULTI;
                                MonedaCayendo mc;
                                mc.pos = { bloque.position.x + bloque.size.x / 2.f, bloque.position.y + bloque.size.y + 10 };
                                mc.vy = 150.f;
                                mc.vida = 1.5f;
                                monedasCayendo.push_back(mc);
                                monedasCogidas++;
                                textoMonedas.setString("x " + std::to_string(monedasCogidas));
                            }
                            else if (bm.estado == 1) {
                                // sigue activo: suelta otra moneda hacia abajo
                                MonedaCayendo mc;
                                mc.pos = { bloque.position.x + bloque.size.x / 2.f, bloque.position.y + bloque.size.y + 10 };
                                mc.vy = 150.f;
                                mc.vida = 1.5f;
                                monedasCayendo.push_back(mc);
                                monedasCogidas++;
                                textoMonedas.setString("x " + std::to_string(monedasCogidas));
                            }
                            // estado 2 = inactivo, no hace nada
                        }
                        caja = manek.getGlobalBounds();
                    }
                }
                for (auto& t : trampolines) {
                    sf::FloatRect bloque = cajaTrampolin(t);
                    if (caja.findIntersection(bloque)) {
                        if (velocidadY > 0) {
                            float caidaEsteFrame = velocidadY * dt + 2;
                            if (piesAntesY <= bloque.position.y + caidaEsteFrame) {
                                manek.setPosition({ manek.getPosition().x, bloque.position.y });
                                velocidadY = fuerzaTrampolin;
                                enSuelo = false;
                                t.anim = 0.25f;
                            }
                            else {
                                float centroTramp = bloque.position.x + bloque.size.x / 2.f;
                                if (manek.getPosition().x < centroTramp) manek.setPosition({ bloque.position.x - caja.size.x / 2.f, manek.getPosition().y });
                                else manek.setPosition({ bloque.position.x + bloque.size.x + caja.size.x / 2.f, manek.getPosition().y });
                            }
                        }
                        else if (velocidadY < 0) {
                            manek.setPosition({ manek.getPosition().x, bloque.position.y + bloque.size.y + caja.size.y });
                            velocidadY = 0;
                        }
                        caja = manek.getGlobalBounds();
                    }
                }
            }

            for (auto& t : trampolines) {
                if (t.anim > 0) {
                    t.anim -= dt;
                    float f = std::max(0.f, t.anim / 0.25f);
                    float h = t.topHBase - 5 * f;
                    float y = t.topYBase + (t.topHBase - h);
                    t.top.setSize({ tamBloque, h });
                    t.top.setPosition({ t.top.getPosition().x, y });
                    if (t.anim <= 0) {
                        t.top.setSize({ tamBloque, t.topHBase });
                        t.top.setPosition({ t.top.getPosition().x, t.topYBase });
                    }
                }
            }

            {
                sf::FloatRect caja = manek.getGlobalBounds();
                for (int i = (int)monedas.size() - 1; i >= 0; i--) {
                    float bobY = std::sin(tiempoGlobal * 2.0f + monedas[i].fase) * 3.0f;
                    sf::FloatRect cajaMoneda({ monedas[i].baseX - 13, monedas[i].baseY + bobY - 16 }, { 26, 32 });
                    if (caja.findIntersection(cajaMoneda)) {
                        monedas.erase(monedas.begin() + i);
                        monedasCogidas++;
                        textoMonedas.setString("x " + std::to_string(monedasCogidas));
                    }
                }
            }

            if (manek.getPosition().y > 650) {
                manek.setPosition(inicioManek);
                velocidadY = 0;
                resetearMonedas();
                resetearBloquesMoneda();
                resetearBloquesMulti();
                centrarCamaraEn(inicioManek.x);
            }
            if (manek.getPosition().x < 0) manek.setPosition({ 0, manek.getPosition().y });
            if (manek.getPosition().x > mundoAncho) manek.setPosition({ mundoAncho, manek.getPosition().y });

            centrarCamaraEn(manek.getPosition().x);

            sf::FloatRect cajaManek = manek.getGlobalBounds();
            sf::FloatRect cajaMeta = metaSprite.getGlobalBounds();
            if (cajaManek.findIntersection(cajaMeta)) {
                ganado = true;
            }
        }

        window.setView(vistaMundo);
        window.clear(colorFondo);
        if (modo == Modo::EDITAR) {
            window.draw(rejillaChica);
            for (auto& linea : rejillaGorda) window.draw(linea);
            window.draw(marcadorInicio);
        }
        for (auto& ladrillo : ladrillos) window.draw(ladrillo);
        for (auto& ladrillo : ladrillosBlock) window.draw(ladrillo);
        for (auto& b : bloquesMoneda) {
            sf::Sprite s(b.activo ? texturaCoinBlock : texturaEmptyBlock);
            auto tam = (b.activo ? texturaCoinBlock : texturaEmptyBlock).getSize();
            s.setScale({ tamBloque / tam.x, tamBloque / tam.y });
            s.setPosition(b.pos);
            window.draw(s);
        }
        // NUEVO: dibujo multi - en el mapa SIEMPRE se ve como ? normal, salvo inactivo
        for (auto& b : bloquesMulti) {
            sf::Sprite s(b.estado == 2 ? texturaEmptyBlock : texturaCoinBlock);
            auto tam = (b.estado == 2 ? texturaEmptyBlock : texturaCoinBlock).getSize();
            s.setScale({ tamBloque / tam.x, tamBloque / tam.y });
            s.setPosition(b.pos);
            // parpadeo cuando esta activo, para que se note que esta en modo multi
            if (b.estado == 1) {
                float parp = std::sin(tiempoGlobal * 10.f) * 0.5f + 0.5f;
                s.setColor(sf::Color(255, 255 - (int)(80 * parp), 255 - (int)(80 * parp)));
            }
            window.draw(s);
        }

        for (auto& t : trampolines) {
            window.draw(t.base);
            window.draw(t.palo1);
            window.draw(t.palo2);
            window.draw(t.pataIzq);
            window.draw(t.pataDer);
            window.draw(t.top);
        }

        for (auto& m : monedas) {
            float angulo = tiempoGlobal * 2.2f + m.fase;
            float cosA = std::cos(angulo);
            float escalaX = cosA;
            if (std::abs(escalaX) < 0.12f) escalaX = (escalaX >= 0 ? 0.12f : -0.12f);
            auto s = texturaMoneda.getSize();
            float baseEscalaX = 26.f / (float)s.x;
            float baseEscalaY = 32.f / (float)s.y;
            float bobY = std::sin(tiempoGlobal * 2.0f + m.fase) * 3.0f;
            float escalaY = baseEscalaY * (1.0f + 0.06f * std::sin(angulo * 2));
            sf::Sprite sp(texturaMoneda);
            sp.setScale({ baseEscalaX * escalaX, escalaY });
            auto bb = sp.getLocalBounds();
            sp.setOrigin({ bb.size.x / 2.f, bb.size.y / 2.f });
            sp.setPosition({ m.baseX, m.baseY + bobY });
            float brilloCara = std::abs(cosA);
            if (cosA >= 0) {
                int b = (int)(180 + 75 * brilloCara);
                if (b > 255) b = 255;
                sp.setColor(sf::Color(b, b, b));
            }
            else {
                int b = (int)(110 + 60 * brilloCara);
                sp.setColor(sf::Color(b, (int)(b * 0.95f), (int)(b * 0.75f)));
            }
            window.draw(sp);
        }
        for (auto& mv : monedasVoladoras) {
            sf::Sprite s(texturaMoneda);
            auto sz = texturaMoneda.getSize();
            s.setScale({ 26.f / (float)sz.x, 32.f / (float)sz.y });
            auto bb = s.getLocalBounds();
            s.setOrigin({ bb.size.x / 2.f, bb.size.y / 2.f });
            s.setPosition(mv.pos);
            window.draw(s);
        }
        // NUEVO: dibujar monedas cayendo hacia abajo
        for (auto& mc : monedasCayendo) {
            sf::Sprite s(texturaMoneda);
            auto sz = texturaMoneda.getSize();
            s.setScale({ 26.f / (float)sz.x, 32.f / (float)sz.y });
            auto bb = s.getLocalBounds();
            s.setOrigin({ bb.size.x / 2.f, bb.size.y / 2.f });
            s.setPosition(mc.pos);
            window.draw(s);
        }

        if (modo == Modo::EDITAR && arrastrandoRect) window.draw(previewRect);

        window.draw(metaSprite);
        window.draw(manek);

        window.setView(vistaUI);
        window.draw(botonJugar);
        window.draw(topJugar);
        window.draw(rayasJugar);
        if (tieneFuente) window.draw(textoJugar);

        window.draw(iconoMonedaContador);
        if (tieneFuente) window.draw(textoMonedas);

        if (modo == Modo::EDITAR) {
            window.draw(botonMario);
            window.draw(topMario);
            window.draw(rayasMario);
            window.draw(iconoManek);

            window.draw(botonRectSuelo);
            window.draw(topRectSuelo);
            window.draw(rayasRectSuelo);
            window.draw(iconoRectSuelo);

            window.draw(botonRectBlock);
            window.draw(topRectBlock);
            window.draw(rayasRectBlock);
            window.draw(iconoBlock);

            window.draw(botonMeta);
            window.draw(topMeta);
            window.draw(rayasMeta);
            window.draw(iconoMeta);

            window.draw(botonTrampolin);
            window.draw(topTrampolin);
            window.draw(rayasTrampolin);
            window.draw(iconoTrampolinTop);
            window.draw(iconoTrampolinBase);
            window.draw(iconoTrampolinPataIzq);
            window.draw(iconoTrampolinPataDer);

            window.draw(botonMoneda);
            window.draw(topMoneda);
            window.draw(rayasMoneda);
            window.draw(iconoMoneda);

            window.draw(botonBloqueMoneda);
            window.draw(topBloqueMoneda);
            window.draw(rayasBloqueMoneda);
            window.draw(iconoBloqueMoneda);

            window.draw(botonMulti);
            window.draw(topMulti);
            window.draw(rayasMulti);
            window.draw(iconoMulti);
        }

        if (ganado && tieneFuente) {
            window.draw(fondoGanaste);
            window.draw(textoGanaste);
            window.draw(textoGanaste2);
        }
        window.display();
    }
}
