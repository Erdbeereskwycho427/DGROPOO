#pragma once
#include "../Base/model.h"
#include "Inventario.h"

// Referencia a un modelo del escenario. Scenario sigue siendo su propietario.
class Recolectable {
public:
    Recolectable(Model* visual, Recurso tipo, const wchar_t* nombre)
        : visual(visual), tipo(tipo), nombre(nombre) {}
    bool recoger(Inventario& inventario) {
        if (!visual->getActive()) return false;
        inventario.agregar(tipo);
        if(tipo==Recurso::Knuckles) inventario.equipar(Arma::Knuckles);
        espera = 25;
        visual->setActive(false); // Oculto y sin colision; no borramos un puntero que usa Scene.
        return true;
    }
    void reiniciar() { espera=0; visual->setActive(true); }
    void actualizar(float segundos, const Inventario& inventario, Model* jugador = nullptr) {
        if(tipo==Recurso::Bate && inventario.cantidad(tipo)>0) { visual->setActive(false);return; }
        if(visual->getActive() || tipo==Recurso::Bate || tipo==Recurso::Hueso) return;
        espera-=segundos;
        if(espera>0) return;
        if(jugador && glm::length(glm::vec2(jugador->getTranslate()->x-visual->getTranslate()->x,
            jugador->getTranslate()->z-visual->getTranslate()->z))<2) return;
        visual->setActive(true);
    }

    Model* getModelo() const { return visual; }
    Recurso getTipo() const { return tipo; }
    const wchar_t* getNombre() const { return nombre; }
    glm::vec3 puntoCercano(const glm::vec3& jugador) const {
        const glm::mat4 matriz = visual->makeTransScale(glm::mat4(1));
        const glm::vec3 local = glm::vec3(glm::inverse(matriz) * glm::vec4(jugador, 1));
        const glm::vec3 centro(visual->AABBsize.m_center);
        const glm::vec3 mitad(visual->AABBsize.m_halfWidth, visual->AABBsize.m_halfHeight, visual->AABBsize.m_halfDepth);
        return glm::vec3(matriz * glm::vec4(glm::clamp(local, centro - mitad, centro + mitad), 1));
    }
private:
    float espera=0;
    Model* visual;
    Recurso tipo;
    const wchar_t* nombre;
};
