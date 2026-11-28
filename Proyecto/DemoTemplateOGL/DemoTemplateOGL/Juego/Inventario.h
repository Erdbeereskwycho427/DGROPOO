#pragma once
#include <array>

enum class Arma { Puno, Bate, Knuckles };
enum class Recurso { Madera, Piedra, Metal, Comida, Hueso, Bate, Knuckles, Total };

// Cantidades y arma elegida. No dibuja ni carga modelos.
class Inventario {
public:
    void agregar(Recurso tipo, int unidades = 1) {
        if (unidades <= 0) return;
        if (tipo == Recurso::Bate || tipo == Recurso::Knuckles) {
            if (cantidad(tipo)>0) return;
            unidades=1;
        }
        cantidades[static_cast<int>(tipo)] += unidades;
        if (tipo == Recurso::Bate) equipada = Arma::Bate;
        if (tipo == Recurso::Knuckles) equipada = Arma::Knuckles;
    }
    bool gastar(Recurso tipo, int unidades) {
        if (unidades<=0 || cantidad(tipo)<unidades) return false;
        cantidades[static_cast<int>(tipo)]-=unidades;
        return true;
    }
    int cantidad(Recurso tipo) const { return cantidades[static_cast<int>(tipo)]; }
    bool equipar(Arma arma) {
        if (arma == Arma::Bate && cantidad(Recurso::Bate) == 0) return false;
        if (arma == Arma::Knuckles && cantidad(Recurso::Knuckles) == 0) return false;
        equipada = arma;
        return true;
    }
    Arma getArma() const { return equipada; }
    int getDanio() const { return equipada == Arma::Knuckles ? 100 : equipada == Arma::Bate ? 50 : 25; }
    const wchar_t* nombreArma() const {
        return equipada == Arma::Knuckles ? L"Knuckles" : equipada == Arma::Bate ? L"Bate" : L"Puno";
    }
    void reiniciar() { cantidades.fill(0); equipada = Arma::Puno; }
private:
    std::array<int, static_cast<int>(Recurso::Total)> cantidades{};
    Arma equipada = Arma::Puno;
};
