#include "ValidarEstructuras.h"
#include <fstream>
#include <cmath>

// Comprobacion opcional, separada de la jugabilidad. Solo se activa para probar cambios.
void validarEstructuras(Scene* escena) {
    std::ofstream resultado("validacion_estructuras.log", std::ios::trunc);
    std::ifstream rutas("models/mojo/rutas_colisiones.txt");
    Model* jugador = escena->getMainModel();
    const glm::vec3 inicio = *jugador->getTranslate();
    const glm::vec3 velocidad = *jugador->getVelocity();
    const double tiempoAnterior = gameTime.deltaTime;
    const float giroAnterior = jugador->getRotY();
    const size_t cantidadInicial = escena->getLoadedModels()->size();
    gameTime.deltaTime = 16.0;
    jugador->setRotY(0); jugador->setNextRotY(0);
    std::string grupo, anterior;
    float x, z;
    bool bien = static_cast<bool>(rutas);
    int pasos = 0;
    while (rutas >> grupo >> x >> z) {
        glm::vec3 destino(x, escena->getTerreno()->Superficie(x, z), z);
        if (grupo != anterior) {
            jugador->setTranslate(&destino);
            anterior = grupo;
        }
        jugador->setNextTranslate(&destino);
        *jugador->getVelocity() = glm::vec3(0);
        escena->update();
        glm::vec3 obtenido = *jugador->getTranslate();
        const float error = glm::length(glm::vec2(obtenido.x - x, obtenido.z - z));
        if (error > 0.01f || obtenido.y < destino.y - 0.05f) {
            resultado << "FAIL " << grupo << " paso=" << pasos << " destino=" << x << "," << z
                      << " obtenido=" << obtenido.x << "," << obtenido.y << "," << obtenido.z << std::endl;
            bien = false;
            break;
        }
        ++pasos;
    }

    // Las paredes conservan una colision real; no basta con poder atravesar todo.
    int paredesDetectadas = 0;
    for (Model* objeto : *escena->getLoadedModels()) {
        if (objeto->name.find("Mojo_Casa Dojo Haus_colision_") != 0 || objeto->walkeable)
            continue;
        glm::vec3 prueba = *objeto->getTranslate();
        prueba.y = escena->getTerreno()->Superficie(prueba.x, prueba.z);
        jugador->setTranslate(&prueba);jugador->setNextTranslate(&prueba);
        glm::vec3 eje(0);
        if (jugador->colisionaCon(objeto->getModelAttributes()->at(0), eje))
            ++paredesDetectadas;
    }
    bien = bien && pasos > 100 && paredesDetectadas > 0
        && cantidadInicial == escena->getLoadedModels()->size();
    resultado << (bien ? "PASS" : "FAIL") << " pasos=" << pasos
              << " paredes_detectadas=" << paredesDetectadas
              << " objetos_conservados=" << (cantidadInicial == escena->getLoadedModels()->size()) << std::endl;

    glm::vec3 restaurada = inicio;
    jugador->setTranslate(&restaurada);jugador->setNextTranslate(&restaurada);
    jugador->setRotY(giroAnterior);jugador->setNextRotY(giroAnterior);
    *jugador->getVelocity() = velocidad;
    gameTime.deltaTime = tiempoAnterior;
}
