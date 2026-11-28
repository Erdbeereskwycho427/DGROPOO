#include "ValidarEquipo.h"
#include "../Juego/Combate.h"
#include <fstream>
#include <cmath>

void validarEquipo(Scenario* escena) {
    std::ofstream log("validacion_equipo.log", std::ios::trunc);
    int pasa = 0, falla = 0;
    auto comprobar = [&](bool condicion, const char* nombre) {
        condicion ? ++pasa : ++falla;
        log << (condicion ? "PASS " : "FAIL ") << nombre << std::endl;
    };
    auto colocar = [](Model* modelo, glm::vec3 lugar) {
        modelo->setTranslate(&lugar); modelo->setNextTranslate(&lugar);
        glm::vec3 cero(0); modelo->setVelocity(&cero);
    };
    Model* principal = escena->getMainModel();
    auto& inv = escena->getJugador().getInventario();
    const double tiempo = gameTime.deltaTime;
    gameTime.deltaTime = 50;
    auto avanzar = [&](int cuadros) { for (int i = 0; i < cuadros; ++i) escena->update(); };
    escena->reiniciarCombate();
    comprobar(!escena->equiparArma(Arma::Bate) && !escena->equiparArma(Arma::Knuckles), "no equipar armas sin recoger");
    comprobar(!escena->recogerCercano(), "no recoger objetos lejanos");
    for (const Recolectable& objeto : escena->getRecogibles()) {
        if (objeto.getTipo() != Recurso::Bate && objeto.getTipo() != Recurso::Knuckles) continue;
        Model* modelo = objeto.getModelo();
        glm::vec3 punto = objeto.puntoCercano(*modelo->getTranslate() + glm::vec3(0, 2, -5));
        glm::vec3 lugar(punto.x, escena->getTerreno()->Superficie(punto.x, punto.z - 2.5f), punto.z - 2.5f);
        colocar(principal, lugar); principal->setRotY(0); principal->setNextRotY(0);
        const int antes = inv.cantidad(objeto.getTipo());
        comprobar(escena->recogerCercano() && !modelo->getActive() && inv.cantidad(objeto.getTipo()) == antes + 1,
            objeto.getTipo() == Recurso::Bate ? "recoger bate real" : "recoger personaje Knuckles real");
        comprobar(!const_cast<Recolectable&>(objeto).recoger(inv) && inv.cantidad(objeto.getTipo()) == 1,
            "no duplicar un objeto recogido");
    }
    comprobar(escena->equiparArma(Arma::Bate) && inv.getDanio() == 50, "bate equipado hace cincuenta");
    comprobar(escena->equiparArma(Arma::Knuckles) && inv.getDanio() == 100, "Knuckles equipado hace cien");
    // Recoger tambien recursos reales y todas las piezas, incluidos origenes compartidos.
    for (const Recolectable& objeto : escena->getRecogibles()) {
        if (objeto.getTipo() == Recurso::Bate || objeto.getTipo() == Recurso::Knuckles) continue;
        Model* modelo = objeto.getModelo();
        const glm::vec3 punto = objeto.puntoCercano(*modelo->getTranslate() + glm::vec3(0, 2, -5));
        glm::vec3 lugar(punto.x, escena->getTerreno()->Superficie(punto.x, punto.z - 2.5f), punto.z - 2.5f);
        colocar(principal, lugar);principal->setRotY(0);principal->setNextRotY(0);
        for (int intento = 0; intento < 12 && modelo->getActive(); ++intento)
            if (!escena->recogerCercano()) break;
        comprobar(!modelo->getActive(), "objeto de recurso recogido desde su caja");
    }
    comprobar(inv.cantidad(Recurso::Madera) == 1 && inv.cantidad(Recurso::Piedra) == 1 &&
        inv.cantidad(Recurso::Metal) == 1 && inv.cantidad(Recurso::Comida) == 1 && inv.cantidad(Recurso::Hueso) == 6,
        "cantidades finales de madera, piedra, metal, comida y seis huesos");
    comprobar(escena->getEnemigos().size() == 2, "dos enemigos disponibles");
    if (escena->getEnemigos().size() != 2) return;
    Enemigo* zombi = escena->getEnemigos()[0];
    auto preparar = [&]() {
        escena->getJugador().reiniciar(); escena->getMano()->reiniciar();
        inv.agregar(Recurso::Bate); inv.agregar(Recurso::Knuckles);
        for (Enemigo* enemigo : escena->getEnemigos()) enemigo->reiniciar();
        glm::vec3 lugar(5, escena->getTerreno()->Superficie(5, -5), -5);
        colocar(principal, lugar); principal->setRotY(0);principal->setNextRotY(0);
        glm::vec3 cerca = lugar + glm::vec3(0, 0, 2.35f);
        cerca.y = escena->getTerreno()->Superficie(cerca.x, cerca.z);
        colocar(zombi, cerca);
        colocar(escena->getEnemigos()[1], glm::vec3(100, escena->getTerreno()->Superficie(100, 100), 100));
    };
    preparar(); escena->equiparArma(Arma::Bate);
    comprobar(escena->intentarGolpe() && zombi->getVida() == 100, "iniciar animacion no aplica danio instantaneo");
    comprobar(!escena->equiparArma(Arma::Knuckles), "no cambiar arma durante el golpe");
    avanzar(5);
    comprobar(zombi->getVida() == 50 && zombi->estaVivo(), "primer golpe de bate deja cincuenta");
    avanzar(5);
    comprobar(zombi->getVida() == 50, "un ciclo solo aplica un contacto");
    escena->intentarGolpe(); avanzar(5);
    comprobar(!zombi->estaVivo() && zombi->getVida() == 0, "segundo golpe de bate mata");
    preparar(); escena->equiparArma(Arma::Knuckles);
    escena->intentarGolpe(); avanzar(5);
    comprobar(!zombi->estaVivo(), "Knuckles mata de un golpe");
    preparar(); escena->equiparArma(Arma::Puno);
    escena->intentarGolpe(); avanzar(5);
    comprobar(zombi->getVida() == 75, "puno hace veinticinco");
    preparar(); escena->equiparArma(Arma::Knuckles);
    escena->intentarGolpe();
    colocar(principal, *principal->getTranslate() + glm::vec3(0, 0, -10));
    avanzar(5);
    comprobar(zombi->getVida() == 100, "alejarse antes del contacto hace fallar el golpe");
    preparar(); escena->equiparArma(Arma::Knuckles);
    glm::vec3 centro = (*principal->getTranslate() + *zombi->getTranslate()) * .5f + glm::vec3(0, 2, 0);
    glm::vec3 mitad(2, 3, .1f);CollitionBox pared(centro, mitad, principal->cameraDetails);pared.walkeable = false;
    pared.setNextTranslate(pared.getTranslate());
    escena->getLoadedModels()->push_back(&pared);
    escena->intentarGolpe(); avanzar(5);
    comprobar(zombi->getVida() == 100, "armas no golpean a traves de paredes");
    escena->getLoadedModels()->pop_back();
    ManoPrimeraPersona* mano = escena->getMano();
    mano->reiniciar(); const glm::mat4 reposo = mano->getTransformacion();
    mano->golpear(); int contactos = 0;
    for (int i = 0; i < 10; ++i) if (mano->actualizar(.05f, false)) ++contactos;
    comprobar(contactos == 1 && !mano->estaGolpeando(), "animacion emite un contacto y termina");
    for (int i = 0; i < 8; ++i) mano->actualizar(.05f, true);
    const glm::mat4 andando = mano->getTransformacion();
    comprobar(glm::length(glm::vec3(andando[3] - reposo[3])) > .001f, "caminar balancea la mano");
    escena->reiniciarCombate();
    bool visibles = true;
    for (const Recolectable& objeto : escena->getRecogibles()) visibles &= objeto.getModelo()->getActive();
    comprobar(visibles && inv.cantidad(Recurso::Bate) == 0 && inv.getArma() == Arma::Puno,
        "reinicio restaura objetos y limpia inventario");
    // Capturas del render real, sin cambiar las matrices de la camara para la mano.
    auto capturar = [&](const char* archivo) {
        escena->update();escena->Render();glFinish();
        GLint vp[4];glGetIntegerv(GL_VIEWPORT, vp);
        FIBITMAP* bitmap = FreeImage_Allocate(vp[2], vp[3], 24);
        glPixelStorei(GL_PACK_ALIGNMENT, 4);
        glReadPixels(0, 0, vp[2], vp[3], GL_BGR, GL_UNSIGNED_BYTE, FreeImage_GetBits(bitmap));
        const bool guardada = FreeImage_Save(FIF_PNG, bitmap, archivo) != 0;
        FreeImage_Unload(bitmap);comprobar(guardada, archivo);
    };
    principal->cameraDetails->setFirstPerson(false);
    capturar("mano_puno.png");
    inv.agregar(Recurso::Knuckles);capturar("mano_knuckles.png");
    inv.agregar(Recurso::Bate);capturar("mano_bate.png");
    mano->golpear();mano->actualizar(.18f, false);capturar("mano_golpe.png");
    principal->cameraDetails->setFirstPerson(true);capturar("mano_tercera.png");
    principal->cameraDetails->setFirstPerson(false);
    escena->reiniciarCombate();gameTime.deltaTime = tiempo;
    log << (falla == 0 ? "PASS" : "FAIL") << " TOTAL correctas=" << pasa << " fallas=" << falla << std::endl;
}
