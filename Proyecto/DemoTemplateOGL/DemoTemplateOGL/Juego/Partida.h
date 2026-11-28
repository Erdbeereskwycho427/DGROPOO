#pragma once
#include "../Base/model.h"
#include "../Water.h"
#include "Clima.h"
#include "Inventario.h"
#include <random>

class Scenario;

struct CajaLoot {
    Model* modelo = nullptr;
    glm::vec3 lugar{};
    float espera = 0;
    int defensa = -1; // -1: caja del bosque; otro valor: pertenece a una torreta.
};

struct CarneDrop {
    Model* modelo = nullptr;
    float vida = 0;
};

struct Defensa {
    enum class Tipo { Picos, Torreta };
    Tipo tipo;
    Model* modelo = nullptr;
    Model* marca = nullptr;
    Model* rayo = nullptr;
    bool construida = false;
    bool originalCasa = false;
    float ataque = 0;
};

class JefeFinal {
public:
    Model* modelo = nullptr;
    int vida = 600;
    float ataque = 0;
    bool activo = false;
};

class Partida {
public:
    Partida(Scenario& escena);
    ~Partida();
    void actualizar(float segundos);
    void dibujar();
    bool interactuar();
    bool golpear(int danio, float distanciaLimite);
    void reiniciar();
    std::wstring ayuda() const;
    std::wstring objetivo() const;
    Recurso premio();
    void otorgar(Recurso recurso);
    bool victoria() const { return ganada; }
    Clima& getClima() { return clima; }
    const std::vector<CajaLoot>& getCajas() const { return cajas; }
    const std::vector<Defensa>& getDefensas() const { return defensas; }
    const std::vector<CarneDrop>& getCarnes() const { return carnes; }
    int huesosColocados() const { return colocados; }
    JefeFinal& getJefe() { return jefe; }
    glm::vec3 centroIsla() const { return altar; }
private:
    Scenario& escena;
    Clima clima;
    std::mt19937 azar{1337};
    std::vector<CajaLoot> cajas;
    std::vector<CarneDrop> carnes;
    size_t siguienteCarne = 0;
    std::vector<Defensa> defensas;
    std::vector<Model*> huesos;
    std::vector<Water*> agua;
    JefeFinal jefe;
    glm::vec3 altar{};
    int colocados = 0;
    bool ganada = false;
    float invocacion = -1, oleada = 20;
    size_t siguienteAparicion = 0;
    std::wstring aviso;
    float tiempoAviso = 0;
    Model* encontrar(const std::string& nombre);
    Model* duplicar(Model* original, glm::vec3 lugar, float escala, const std::string& nombre);
    Model* crearPicos();
    Model* crearMarca(glm::vec3 lugar, glm::vec3 color, glm::vec3 mitad);
    void prepararArboles();
    void prepararCarne();
    void actualizarCarne(float segundos);
    int carneCercana() const;
    int construccionCercana() const;
    void ajustarColisionPicos(Model* modelo);
    bool picosLibres(Model* modelo);
    void prepararIsla();
    void prepararDefensas();
    void prepararCajas();
    void actualizarJefe(float segundos);
    void actualizarDefensas(float segundos);
    void actualizarApariciones(float segundos);
    bool alFrente(Model* modelo, float alcance) const;
    float distancia(glm::vec3 punto) const;
    void reaparecer(CajaLoot& caja);
    bool lugarLibre(Model* modelo, glm::vec3 punto, bool unirCasa = false);
};
