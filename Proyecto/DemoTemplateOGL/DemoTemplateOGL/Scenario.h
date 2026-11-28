#ifndef GRAPHICSRR_H
#define GRAPHICSRR_H

#ifdef _WIN32 
#include <windows.h>
#include <windowsx.h>
#endif
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include "Base/camera.h"
#include "Base/Billboard.h"
#include "Base/BillboardAnimation.h"
#include <iostream>
#include "Base/Scene.h"
#include "Texto.h"
#include "Billboard2D.h"
#include "CollitionBox.h"
#include "spritesec.h"
#include "Primitivos.h"
#include "Juego/Enemigo.h"
class Partida;
#include "Juego/Recolectable.h"
#include "Juego/ManoPrimeraPersona.h"

class Scenario : public Scene {
private:
	SkyDome* sky;
	Terreno* terreno;
	Model* esfera = NULL;
	std::vector<Billboard*> billBoard;
	std::vector<BillboardAnimation*> billBoardAnim;
	std::vector<Billboard2D*> billBoard2D;
	std::vector<spritesec*> spriteSec;
	std::vector<Model*> ourModel;
    std::vector<Enemigo*> enemigos; // Referencias; ourModel es quien los elimina.
    void inicializarEnemigos();
    Jugador jugador;
    Partida* partida = nullptr;
    Texto* textoObjetivo = nullptr;
    std::wstring objetivoMostrado;
    Texto* textoVida = nullptr;
    int vidaMostrada = -1;
    bool fAnterior = false, rAnterior = false;
    void actualizarTextoVida();
    ManoPrimeraPersona* mano = nullptr;
    std::vector<Recolectable> recogibles;
    Texto* textoInventario = nullptr;
    Texto* textoInteraccion = nullptr;
    std::wstring inventarioMostrado, interaccionMostrada;
    bool eAnterior = false;
    int danioPendiente = 0;
    void inicializarRecoleccion();
    Recolectable* buscarRecogible();
    void actualizarTextoInventario();
    bool aplicarGolpe();
	Model* camara;
	Water* water;
	float angulo;
	float animacion = 0;
	std::vector<Texto*> ourText;
public:
	Scenario(Camera *cam);
	Scenario(Model *camIni);
	void InitGraph(Model *main);
	void cargarModelosMojo();

	void inicializaBillboards();

	//el metodo render toma el dispositivo sobre el cual va a dibujar
	//y hace su tarea ya conocida
	Scene* Render();

	std::vector<Model*> *getLoadedModels();
	std::vector<Billboard*> *getLoadedBillboards();
	std::vector<BillboardAnimation*> *getLoadedBillboardsAnimation();
	std::vector<Billboard2D*> *getLoadedBillboards2D();
	std::vector<spritesec*> *getLoadedSpriteSec();
	std::vector<Texto*> *getLoadedText();
	Model* getMainModel();
	void setMainModel(Model* mainModel);
	float getAngulo();
	void setAngulo(float angulo);
	SkyDome* getSky();
	Terreno* getTerreno();
	Model* getEsfera();
    int update() override;
    Jugador& getJugador() { return jugador; }
    const std::vector<Enemigo*>& getEnemigos() const { return enemigos; }
    bool intentarGolpe();
    void reiniciarCombate();
    bool recogerCercano();
    bool equiparArma(Arma arma);
    const std::vector<Recolectable>& getRecogibles() const { return recogibles; }
    Partida* getPartida() { return partida; }
    void registrarRecogible(Model* modelo, Recurso tipo, const wchar_t* nombre) { recogibles.emplace_back(modelo,tipo,nombre); }
    ManoPrimeraPersona* getMano() { return mano; }
    ~Scenario();
};

#endif