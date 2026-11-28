#pragma once
#include "../Base/model.h"
#include <cmath>

// Adaptado de feature/rainSystem (carlosmax3D/FullDemoTemplateOGL).
// Conserva gotas con GL_LINES; usa segundos y sigue la zona del jugador.
class Lluvia : public Model {
public:
    Lluvia(Camera* camara);
    void actualizar(float segundos, glm::vec3 centro);
    void Draw() override;
private:
    float tiempo = 0;
};

class Clima {
public:
    Clima(Camera* camara) : lluvia(camara) {}
    void actualizar(float segundos, glm::vec3 centro) { tiempo += segundos; lluvia.actualizar(segundos, centro); }
    bool llueve() const { return std::fmod(tiempo, 105.0f) >= 60.0f; }
    int segundosCambio() const { return static_cast<int>((llueve() ? 105 : 60) - std::fmod(tiempo, 105.0f)) + 1; }
    void dibujar() { if (llueve()) lluvia.Draw(); }
    void reiniciar(float inicio = 0) { tiempo = inicio; }
private:
    float tiempo = 0; // 60 segundos seco, 45 de lluvia.
    Lluvia lluvia;
};
