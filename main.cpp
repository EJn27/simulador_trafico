#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

constexpr unsigned int anchoVial = 900;
constexpr unsigned int altoVial = 550;
constexpr unsigned int anchoPanel = 300;
constexpr float largoVehiculo = 30.f;
constexpr float separacion = 45.f;

struct NivelTrafico
{
    sf::Keyboard::Key tecla;
    const char* nombre;
    sf::Time intervaloAvenida;
    sf::Time intervaloVertical;
};

// Intervalos en milisegundos simulados del escenario ficticio.
constexpr NivelTrafico nivelesTrafico[] = {
    {sf::Keyboard::Key::Num1, "BAJO",  sf::milliseconds(5000), sf::milliseconds(8000)},
    {sf::Keyboard::Key::Num2, "MEDIO", sf::milliseconds(2500), sf::milliseconds(4000)},
    {sf::Keyboard::Key::Num3, "ALTO",  sf::milliseconds(1250), sf::milliseconds(2000)}
};

// Dibuja un rectangulo.
void dibujarRectangulo(sf::RenderWindow& ventana,
                       float x, float y,
                       float ancho, float alto,
                       sf::Color color)
{
    sf::RectangleShape figura({ancho, alto});
    figura.setPosition({x, y});
    figura.setFillColor(color);
    ventana.draw(figura);
}

// Dibuja las marcas y flechas de las calles.
void dibujarMarcas(sf::RenderWindow& ventana)
{
    sf::Color blanco(220, 220, 220);

    // Bordes de la avenida horizontal.
    for (int x = 0; x < 900; x += 40)
    {
        if ((x + 20 > 260 && x < 340) ||
            (x + 20 > 560 && x < 640))
        {
            continue;
        }

        dibujarRectangulo(ventana, x, 240, 20, 3, blanco);
        dibujarRectangulo(ventana, x, 307, 20, 3, blanco);
    }

    // Flechas hacia la derecha.
    for (float x : {150.f, 450.f, 750.f})
    {
        dibujarRectangulo(ventana, x, 292, 25, 4, blanco);

        sf::ConvexShape punta;
        punta.setPointCount(3);
        punta.setPoint(0, {x + 25.f, 286.f});
        punta.setPoint(1, {x + 35.f, 294.f});
        punta.setPoint(2, {x + 25.f, 302.f});
        punta.setFillColor(blanco);
        ventana.draw(punta);
    }

    // Marcas de las dos calles verticales.
    for (float centro : {300.f, 600.f})
    {
        for (int y = 0; y < 550; y += 40)
        {
            // No dibujar marcas dentro del cruce.
            if (y + 20 > 235 && y < 315)
                continue;

            dibujarRectangulo(
                ventana, centro - 35, y, 3, 20, blanco
            );

            dibujarRectangulo(
                ventana, centro + 32, y, 3, 20, blanco
            );
        }

        // Flechas hacia abajo.
        for (float y : {140.f, 430.f})
        {
            dibujarRectangulo(
                ventana, centro + 20, y, 4, 25, blanco
            );

            sf::ConvexShape punta;
            punta.setPointCount(3);
            punta.setPoint(0, {centro + 14.f, y + 25.f});
            punta.setPoint(1, {centro + 30.f, y + 25.f});
            punta.setPoint(2, {centro + 22.f, y + 35.f});
            punta.setFillColor(blanco);
            ventana.draw(punta);
        }
    }
}

// Estado: 0 = rojo, 1 = amarillo, 2 = verde.
void dibujarSemaforo(sf::RenderWindow& ventana,
                     float x, float y, int estado)
{
    dibujarRectangulo(
        ventana, x, y, 26, 80,
        sf::Color(25, 25, 25)
    );

    dibujarRectangulo(
        ventana, x + 11, y + 80, 4, 18,
        sf::Color(150, 150, 150)
    );

    sf::Color colores[3] = {
        sf::Color::Red,
        sf::Color::Yellow,
        sf::Color::Green
    };

    sf::Color apagados[3] = {
        sf::Color(75, 30, 30),
        sf::Color(75, 65, 20),
        sf::Color(25, 65, 25)
    };

    for (int i = 0; i < 3; i++)
    {
        sf::CircleShape luz(8.f);
        luz.setPosition({x + 5.f, y + 5.f + i * 26.f});
        luz.setFillColor(
            estado == i ? colores[i] : apagados[i]
        );
        ventana.draw(luz);
    }
}

// Dibuja el mismo tipo de vehiculo en dos orientaciones.
// vertical = false: hacia la derecha.
// vertical = true: hacia abajo.
void dibujarVehiculo(sf::RenderWindow& ventana,
                     float x, float y, bool vertical)
{
    sf::Color negro(20, 20, 20);
    sf::Color carroceria(70, 170, 240);
    sf::Color vidrio(185, 225, 245);

    if (!vertical)
    {
        // Ruedas.
        dibujarRectangulo(ventana, x + 4, y - 2, 6, 4, negro);
        dibujarRectangulo(ventana, x + 20, y - 2, 6, 4, negro);
        dibujarRectangulo(ventana, x + 4, y + 16, 6, 4, negro);
        dibujarRectangulo(ventana, x + 20, y + 16, 6, 4, negro);

        // Carroceria y ventanas.
        dibujarRectangulo(ventana, x, y, 30, 18, carroceria);
        dibujarRectangulo(ventana, x + 7, y + 3, 5, 12, vidrio);
        dibujarRectangulo(ventana, x + 20, y + 3, 5, 12, vidrio);
    }
    else
    {
        // Ruedas.
        dibujarRectangulo(ventana, x - 2, y + 4, 4, 6, negro);
        dibujarRectangulo(ventana, x + 16, y + 4, 4, 6, negro);
        dibujarRectangulo(ventana, x - 2, y + 20, 4, 6, negro);
        dibujarRectangulo(ventana, x + 16, y + 20, 4, 6, negro);

        // Carroceria y ventanas.
        dibujarRectangulo(ventana, x, y, 18, 30, carroceria);
        dibujarRectangulo(ventana, x + 3, y + 7, 12, 5, vidrio);
        dibujarRectangulo(ventana, x + 3, y + 20, 12, 5, vidrio);
    }
}

void actualizarSemaforos(sf::Time tiempoSimulado,
                         int (&estadoSemaforo)[2], int (&estadoVertical)[2])
{
    // El segundo cruce lleva 2 segundos de adelanto en el ciclo de 16.
    const auto segundos = tiempoSimulado.asMicroseconds() / 1'000'000;
    for (int j = 0; j < 2; j++)
    {
        const int fase = static_cast<int>((segundos + j * 2) % 16);

        if (fase < 5)
            estadoSemaforo[j] = 2;
        else if (fase < 7)
            estadoSemaforo[j] = 1;
        else
            estadoSemaforo[j] = 0;

        if (fase >= 8 && fase < 13)
            estadoVertical[j] = 2;
        else if (fase >= 13 && fase < 15)
            estadoVertical[j] = 1;
        else
            estadoVertical[j] = 0;
    }
}

std::string tituloSimulacion(const char* nivel, bool pausada)
{
    return std::string("Trafico | ") + nivel +
           (pausada ? " | EN PAUSA" : " | EN EJECUCION") +
           " | 1-3: nivel | Espacio: pausa | R: reinicio | S: resumen | Esc: salir";
}

struct Estadisticas
{
    std::size_t completadosAvenida = 0;
    std::array<std::size_t, 2> completadosVerticales{};
    std::array<std::size_t, 2> detenidosAvenida{};
    std::array<std::size_t, 2> detenidosVerticales{};

    std::size_t totalCompletados() const
    {
        return completadosAvenida + completadosVerticales[0] + completadosVerticales[1];
    }
};

void mostrarEstadisticas(const Estadisticas& estadisticas, sf::Time tiempo, const char* nivel)
{
    std::cout << "\nTiempo simulado: " << tiempo.asSeconds() << " s | Nivel: " << nivel << '\n'
              << "Completados | Avenida: " << estadisticas.completadosAvenida
              << " | Vertical 1: " << estadisticas.completadosVerticales[0]
              << " | Vertical 2: " << estadisticas.completadosVerticales[1]
              << " | Total: " << estadisticas.totalCompletados() << '\n'
              << "Detenidos | Avenida cruce 1: " << estadisticas.detenidosAvenida[0]
              << " | Avenida cruce 2: " << estadisticas.detenidosAvenida[1]
              << " | Vertical 1: " << estadisticas.detenidosVerticales[0]
              << " | Vertical 2: " << estadisticas.detenidosVerticales[1] << '\n'
              << std::flush;
}

void dibujarPanel(sf::RenderWindow& ventana, const sf::Font& fuente,
                  const Estadisticas& estadisticas, sf::Time tiempo,
                  const char* nivel, bool pausada)
{
    dibujarRectangulo(ventana, anchoVial, 0, anchoPanel, altoVial, sf::Color(24, 30, 39));

    const float margen = 20.f;
    const float izquierda = anchoVial + margen;
    const float derecha = anchoVial + anchoPanel - margen;
    const sf::Color colorTexto(232, 237, 244);
    const sf::Color colorTitulo(143, 199, 246);
    sf::Text texto(fuente);
    float y = 18.f;

    // Ajustar los bordes visibles de cada texto para alinear las dos columnas.
    const auto escribir = [&](const sf::String& contenido, bool alinearDerecha) {
        texto.setString(contenido);
        const auto limites = texto.getLocalBounds();
        const float x = alinearDerecha ? derecha - limites.size.x : izquierda;
        texto.setPosition({x - limites.position.x, y - limites.position.y});
        ventana.draw(texto);
    };
    const auto titulo = [&](const sf::String& contenido) {
        texto.setCharacterSize(18);
        texto.setStyle(sf::Text::Bold);
        texto.setFillColor(colorTitulo);
        escribir(contenido, false);
        y += 27.f;
        texto.setCharacterSize(17);
        texto.setStyle(sf::Text::Regular);
        texto.setFillColor(colorTexto);
    };
    const auto fila = [&](const sf::String& etiqueta, const sf::String& valor) {
        escribir(etiqueta, false);
        escribir(valor, true);
        y += 21.f;
    };
    const auto separar = [&] {
        dibujarRectangulo(ventana, izquierda, y + 3.f, derecha - izquierda, 1,
                          sf::Color(61, 73, 89));
        y += 16.f;
    };

    std::ostringstream segundos;
    segundos << std::fixed << std::setprecision(1) << tiempo.asSeconds() << " s";

    titulo(L"SIMULACIÓN");
    fila(L"Estado", pausada ? L"En pausa" : L"En ejecución");
    fila(L"Nivel", nivel);
    fila(L"Tiempo simulado", segundos.str());

    separar();
    titulo(L"VEHÍCULOS COMPLETADOS");
    fila(L"Avenida", std::to_string(estadisticas.completadosAvenida));
    fila(L"Calle vertical 1", std::to_string(estadisticas.completadosVerticales[0]));
    fila(L"Calle vertical 2", std::to_string(estadisticas.completadosVerticales[1]));
    fila(L"Total", std::to_string(estadisticas.totalCompletados()));

    separar();
    titulo(L"VEHÍCULOS DETENIDOS");
    fila(L"Avenida, acceso al cruce 1", std::to_string(estadisticas.detenidosAvenida[0]));
    fila(L"Avenida, acceso al cruce 2", std::to_string(estadisticas.detenidosAvenida[1]));
    fila(L"Calle vertical 1", std::to_string(estadisticas.detenidosVerticales[0]));
    fila(L"Calle vertical 2", std::to_string(estadisticas.detenidosVerticales[1]));

    separar();
    titulo(L"CONTROLES");
    fila(L"1 / 2 / 3", L"Nivel de tráfico");
    fila(L"Espacio", L"Pausar o reanudar");
    fila(L"R", L"Reiniciar");
    fila(L"S", L"Resumen en terminal");
    fila(L"Esc", L"Salir");
}

std::size_t actualizarEntradasYSalidas(std::deque<float>& posiciones, float salida,
                                      sf::Time tiempoSimulado, sf::Time intervalo,
                                      sf::Time& proximaLlegada)
{
    // Contar cada vehiculo justo al retirarlo, cuando sale su parte trasera.
    std::size_t completados = 0;
    while (!posiciones.empty() && posiciones.front() >= salida)
    {
        posiciones.pop_front();
        ++completados;
    }

    const float entrada = -largoVehiculo;
    if (tiempoSimulado >= proximaLlegada &&
        (posiciones.empty() || posiciones.back() >= entrada + separacion))
    {
        posiciones.push_back(entrada);
        // Si la entrada estuvo ocupada, la siguiente espera empieza aqui.
        proximaLlegada = tiempoSimulado + intervalo;
    }

    return completados;
}

struct ZonaCruce
{
    float lineaDetencion;
    float salida;
};

bool detenidoEnAcceso(float anterior, float actual, float inicio, ZonaCruce zona)
{
    constexpr float tolerancia = 0.001f;
    // Debe verse en la ventana y su frente no debe haber cruzado la linea.
    return std::abs(actual - anterior) <= tolerancia && actual > -largoVehiculo &&
           actual >= inicio && actual <= zona.lineaDetencion - largoVehiculo;
}

bool cruceOcupado(const std::deque<float>& fila, ZonaCruce zona)
{
    // Desde que el frente rebasa la linea hasta que sale la parte trasera.
    return std::any_of(fila.begin(), fila.end(), [zona](float posicion) {
        return posicion > zona.lineaDetencion - largoVehiculo &&
               posicion < zona.salida;
    });
}

float limitarEntrada(float posicion, float siguiente, ZonaCruce zona, bool puedeEntrar)
{
    const float limite = zona.lineaDetencion - largoVehiculo;
    // Solo se frena al que aun esta antes de la linea.
    if (posicion <= limite && !puedeEntrar)
        return std::min(siguiente, limite);

    return siguiente;
}

int main()
{
    const NivelTrafico* nivel = &nivelesTrafico[1]; // Medio al iniciar.
    bool pausada = false;

    const char* rutaFuente = "assets/fonts/Barlow-Regular.ttf";
    sf::Font fuentePanel;
    const bool panelDisponible = fuentePanel.openFromFile(rutaFuente);
    if (!panelDisponible)
    {
        std::cerr << "No se pudo cargar la fuente del panel: " << rutaFuente << '\n'
                  << "Ejecuta desde la raiz del proyecto con el archivo de fuente incluido. "
                  << "Pulsa S para consultar las estadisticas en la terminal.\n";
    }

    const unsigned int anchoVentana = anchoVial + (panelDisponible ? anchoPanel : 0);
    sf::RenderWindow ventana(
        sf::VideoMode({anchoVentana, altoVial}),
        tituloSimulacion(nivel->nombre, pausada)
    );

    // Recortar la escena vial en su borde original, incluso con el panel visible.
    sf::View vistaVial(sf::FloatRect({0.f, 0.f}, {anchoVial, altoVial}));
    vistaVial.setViewport(sf::FloatRect({0.f, 0.f}, {static_cast<float>(anchoVial) / anchoVentana, 1.f}));

    ventana.setFramerateLimit(60);
    ventana.setKeyRepeatEnabled(false);

    const float cruces[2] = {300.f, 600.f};
    const ZonaCruce zonasAvenida[2] = {
        {cruces[0] - 40.f, cruces[0] + 40.f},
        {cruces[1] - 40.f, cruces[1] + 40.f}
    };
    const ZonaCruce zonaVertical{232.f, 315.f};

    // 0 = rojo, 1 = amarillo, 2 = verde.
    int estadoSemaforo[2];
    int estadoVertical[2];

    // Cada recorrido guarda sus vehiculos del primero al ultimo.
    std::deque<float> posiciones;
    std::array<std::deque<float>, 2> posicionesVerticales;

    sf::Time proximaLlegadaAvenida;
    std::array<sf::Time, 2> proximasLlegadasVerticales;

    const float velocidad = 90.f;

    sf::Time tiempoSimulado;
    Estadisticas estadisticas;

    const auto reiniciar = [&] {
        posiciones = {180.f, 120.f, 60.f, 0.f};
        posicionesVerticales = {{{100.f, 40.f}, {70.f, 10.f}}};
        proximaLlegadaAvenida = nivel->intervaloAvenida;
        proximasLlegadasVerticales.fill(nivel->intervaloVertical);
        tiempoSimulado = sf::Time::Zero;
        estadisticas = {};
        actualizarSemaforos(tiempoSimulado, estadoSemaforo, estadoVertical);
        ventana.setTitle(tituloSimulacion(nivel->nombre, pausada));
    };

    reiniciar();
    sf::Clock relojFotograma;

    while (ventana.isOpen())
    {
        // 1. Eventos.
        bool descartarPaso = false;
        while (const auto evento = ventana.pollEvent())
        {
            if (evento->is<sf::Event::Closed>())
                ventana.close();

            if (const auto* tecla =
                    evento->getIf<sf::Event::KeyPressed>())
            {
                if (tecla->code == sf::Keyboard::Key::Escape)
                    ventana.close();
                else if (tecla->code == sf::Keyboard::Key::Space)
                {
                    pausada = !pausada;
                    ventana.setTitle(tituloSimulacion(nivel->nombre, pausada));
                    descartarPaso = true;
                }
                else if (tecla->code == sf::Keyboard::Key::R)
                {
                    pausada = false;
                    reiniciar();
                    descartarPaso = true;
                }
                else if (tecla->code == sf::Keyboard::Key::S)
                    mostrarEstadisticas(estadisticas, tiempoSimulado, nivel->nombre);
                else
                {
                    for (const auto& candidato : nivelesTrafico)
                    {
                        if (tecla->code == candidato.tecla && nivel != &candidato)
                        {
                            // Al cambiar de nivel se conserva el estado de pausa.
                            nivel = &candidato;
                            reiniciar();
                            descartarPaso = true;
                            break;
                        }
                    }
                }
            }
        }

        if (!ventana.isOpen())
            break;

        // 2. Consumir el tiempo de cada fotograma, incluso durante la pausa.
        // Al cambiar de estado o reiniciar se descarta el intervalo anterior.
        const sf::Time paso = std::min(relojFotograma.restart(), sf::milliseconds(50));
        if (!pausada && !descartarPaso && paso > sf::Time::Zero)
        {
            // Los detenidos se vuelven a contar solo cuando avanza la simulacion.
            estadisticas.detenidosAvenida.fill(0);
            estadisticas.detenidosVerticales.fill(0);
            tiempoSimulado += paso;
            actualizarSemaforos(tiempoSimulado, estadoSemaforo, estadoVertical);
            const float segundos = paso.asSeconds();

            // 3. Movimiento horizontal.
            const bool ocupacionVertical[2] = {
                cruceOcupado(posicionesVerticales[0], zonaVertical),
                cruceOcupado(posicionesVerticales[1], zonaVertical)
            };

            for (std::size_t i = 0; i < posiciones.size(); i++)
            {
                float nuevaPosicion =
                    posiciones[i] + velocidad * segundos;

                for (int j = 0; j < 2; j++)
                {
                    const ZonaCruce zona = zonasAvenida[j];
                    // El vehiculo de adelante debe dejar sitio para que el
                    // siguiente saque toda la carroceria y mantenga distancia.
                    const bool salidaLibre = i == 0 || posiciones[i - 1] >= zona.salida + separacion;
                    const bool puedeEntrar = estadoSemaforo[j] == 2 &&
                                             salidaLibre && !ocupacionVertical[j];
                    nuevaPosicion = limitarEntrada(posiciones[i], nuevaPosicion, zona, puedeEntrar);
                }

                // Mantener distancia con el vehiculo de adelante.
                if (i > 0)
                {
                    nuevaPosicion = std::min(
                        nuevaPosicion,
                        posiciones[i - 1] - separacion
                    );
                }

                if (detenidoEnAcceso(posiciones[i], nuevaPosicion, -largoVehiculo, zonasAvenida[0]))
                    ++estadisticas.detenidosAvenida[0];
                else if (detenidoEnAcceso(posiciones[i], nuevaPosicion, zonasAvenida[0].salida, zonasAvenida[1]))
                    ++estadisticas.detenidosAvenida[1];

                posiciones[i] = nuevaPosicion;
            }

            estadisticas.completadosAvenida += actualizarEntradasYSalidas(
                posiciones, anchoVial, tiempoSimulado, nivel->intervaloAvenida, proximaLlegadaAvenida
            );

            // 4. Movimiento vertical en cada cruce.
            for (int j = 0; j < 2; j++)
            {
                auto& fila = posicionesVerticales[j];
                // Consultar la avenida despues de moverla en este fotograma.
                const bool ocupacionAvenida = cruceOcupado(posiciones, zonasAvenida[j]);
                for (std::size_t i = 0; i < fila.size(); i++)
                {
                    float nuevaPosicion = fila[i] + velocidad * segundos;

                    const bool salidaLibre = i == 0 || fila[i - 1] >= zonaVertical.salida + separacion;
                    const bool puedeEntrar = estadoVertical[j] == 2 &&
                                             salidaLibre && !ocupacionAvenida;
                    nuevaPosicion = limitarEntrada(fila[i], nuevaPosicion, zonaVertical, puedeEntrar);

                    // Mantener distancia con el vehiculo de adelante.
                    if (i > 0)
                    {
                        nuevaPosicion = std::min(
                            nuevaPosicion,
                            fila[i - 1] - separacion
                        );
                    }

                    if (detenidoEnAcceso(fila[i], nuevaPosicion, -largoVehiculo, zonaVertical))
                        ++estadisticas.detenidosVerticales[j];

                    fila[i] = nuevaPosicion;
                }

                estadisticas.completadosVerticales[j] += actualizarEntradasYSalidas(
                    fila, altoVial, tiempoSimulado, nivel->intervaloVertical, proximasLlegadasVerticales[j]
                );
            }
        }

        // 5. Dibujar calles, incluso durante la pausa.
        ventana.setView(vistaVial);
        ventana.clear(sf::Color(55, 85, 55));

        dibujarRectangulo(
            ventana, 0, 235, anchoVial, 80,
            sf::Color(65, 65, 65)
        );

        for (int j = 0; j < 2; j++)
        {
            dibujarRectangulo(
                ventana, cruces[j] - 40, 0, 80, altoVial,
                sf::Color(65, 65, 65)
            );
        }

        dibujarMarcas(ventana);

        // 6. Dibujar lineas de detencion y semaforos.
        for (int j = 0; j < 2; j++)
        {
            // Linea de la avenida.
            dibujarRectangulo(
                ventana, zonasAvenida[j].lineaDetencion, 245, 3, 60,
                sf::Color::White
            );

            // Linea de la calle vertical.
            dibujarRectangulo(
                ventana, cruces[j] - 30, zonaVertical.lineaDetencion, 60, 3,
                sf::Color::White
            );

            dibujarSemaforo(
                ventana,
                cruces[j] - 75.f,
                325.f,
                estadoSemaforo[j]
            );

            dibujarSemaforo(
                ventana,
                cruces[j] + 50.f,
                130.f,
                estadoVertical[j]
            );
        }

        // 7. Dibujar vehiculos horizontales.
        for (float x : posiciones)
        {
            dibujarVehiculo(
                ventana, x, 265.f, false
            );
        }

        // 8. Dibujar vehiculos verticales.
        for (int j = 0; j < 2; j++)
        {
            for (float y : posicionesVerticales[j])
            {
                dibujarVehiculo(
                    ventana,
                    cruces[j] - 9.f,
                    y,
                    true
                );
            }
        }

        if (panelDisponible)
        {
            ventana.setView(ventana.getDefaultView());
            dibujarPanel(ventana, fuentePanel, estadisticas, tiempoSimulado, nivel->nombre, pausada);
        }

        ventana.display();
    }

    return 0;
}
