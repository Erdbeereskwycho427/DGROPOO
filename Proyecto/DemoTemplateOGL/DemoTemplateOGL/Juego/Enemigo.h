#pragma once
#include "../Base/model.h"
#include "../Terreno.h"
#include "Jugador.h"

class Enemigo : public Model {
public:
    enum class Estado { Quieto, Persiguiendo, Atacando, Muerto };
    Enemigo(Camera* camara, const glm::vec3& posicionInicial, const std::string& nombre);
    void actualizar(Model& modeloJugador, Jugador& jugador, Terreno* terreno,
                    const std::vector<Model*>& modelos, float segundos);
    void recibirGolpe(int danioRecibido = 100);
    bool tomarCarnePendiente(glm::vec3& lugar) {
        if(!carnePendiente) return false;
        carnePendiente=false;lugar=*getTranslate();return true;
    }
    void cancelarCarne() { carnePendiente=false; }
    int getVida() const { return vida; }
    void reiniciar();
    void aparecer(glm::vec3 posicion) { posicionInicial=posicion;reiniciar(); }
    bool estaVivo() const { return estado != Estado::Muerto; }
    Estado getEstado() const { return estado; }

private:
    int vida = 100;
    float velocidad = 4.2f;
    bool carnePendiente = false;
    float radioDeteccion = 45.0f;
    float distanciaParada = 2.4f;
    float alcanceAtaque = 3.0f;
    int danio = 10;
    float momentoDelGolpe = 0.65f; // Contacto de las manos dentro de la animacion.
    float tiempoEstado = 0.0f;
    float duracionAtaque = 1.6f;
    float duracionMuerte = 2.4f;
    bool golpeRealizado = false;
    unsigned int caminar = 0, atacar = 0, morir = 0;
    Estado estado = Estado::Quieto;
    glm::vec3 posicionInicial;
    void cambiarEstado(Estado nuevo);
    void crearColision();
};
