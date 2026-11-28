#pragma once
#include "../Base/model.h"
#include "Inventario.h"

// Antebrazo extraido de Negan. Conserva el balanceo y golpe por transformaciones.
class ManoPrimeraPersona {
public:
    ManoPrimeraPersona(Camera* camara);
    ~ManoPrimeraPersona();
    void golpear();
    bool actualizar(float segundos, bool caminando); // true una vez, en el contacto.
    void dibujar(Arma arma);
    bool estaGolpeando() const { return tiempoGolpe < duracionGolpe; }
    void reiniciar();
    glm::mat4 getTransformacion() const; // Tambien permite comprobar la animacion.
private:
    Camera* camara;
    Shader* shader = nullptr;
    Model* brazo = nullptr;
    Model* knuckles = nullptr;
    Model* bate = nullptr;
    float duracionGolpe = 0.45f;
    float contacto = 0.18f;
    float tiempoGolpe = 0.45f;
    float paso = 0, balanceo = 0;
    void dibujarModelo(Model* modelo, const glm::mat4& matriz);
};
