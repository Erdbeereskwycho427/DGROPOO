#pragma once
#include <algorithm>
#include "Inventario.h"

// Reglas de Negan. Su modelo y sus controles siguen en la plantilla.
class Jugador {
public:
    void actualizar(float segundos) { esperaGolpe = (std::max)(0.0f, esperaGolpe - segundos); }
    bool intentarGolpe() {
        if (!estaVivo() || esperaGolpe > 0.0f) return false;
        esperaGolpe = intervaloGolpe;
        return true;
    }
    void recibirDanio(int cantidad) {
        if (cantidad > 0) vida = (std::max)(0, vida - cantidad);
    }
    void curar(int cantidad) { if (estaVivo() && cantidad>0) vida = (std::min)(vidaMaxima, vida+cantidad); }
    int getVida() const { return vida; }
    bool estaVivo() const { return vida > 0; }
    Inventario& getInventario() { return inventario; }
    void reiniciar() { vida = vidaMaxima; esperaGolpe = 0.0f; inventario.reiniciar(); }

private:
    Inventario inventario;
    const int vidaMaxima = 100;
    const float intervaloGolpe = 0.45f; // Segundos entre intentos con F.
    int vida = vidaMaxima;
    float esperaGolpe = 0.0f;
};
