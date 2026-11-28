#include "ValidarCombate.h"
#include "../Juego/Combate.h"
#include <fstream>
#include <cmath>

void validarCombate(Scenario* escena) {
    std::ofstream log("validacion_combate.log", std::ios::trunc);
    int correctas = 0, fallas = 0;
    auto verificar = [&](bool condicion, const char* nombre) {
        log << (condicion ? "PASS " : "FAIL ") << nombre << std::endl;
        condicion ? ++correctas : ++fallas;
    };
    Jugador vida;
    verificar(vida.intentarGolpe() && !vida.intentarGolpe(), "espera entre golpes del jugador");
    vida.actualizar(0.5f);
    verificar(vida.intentarGolpe(), "golpe disponible despues de la espera");
    vida.recibirDanio(1000);
    verificar(vida.getVida() == 0 && !vida.intentarGolpe(), "vida nunca negativa y muerto no golpea");
    verificar(escena->getEnemigos().size() == 2, "dos zombis creados");
    if (escena->getEnemigos().size() != 2) return;
    auto& enemigos = escena->getEnemigos();
    Model* principal = escena->getMainModel();
    Terreno* terreno = escena->getTerreno();
    auto& modelos = *escena->getLoadedModels();
    Enemigo* zombi = enemigos[0];
    auto golpear = [&]() {
        const int antes = zombi->getVida();
        if (!escena->intentarGolpe()) return false;
        const double tiempo = gameTime.deltaTime;
        gameTime.deltaTime = 50;
        for (int i = 0; i < 4; ++i) escena->update();
        gameTime.deltaTime = tiempo;
        return zombi->getVida() < antes;
    };
    auto preparar = [&]() {
        escena->reiniciarCombate();
        escena->getJugador().getInventario().agregar(Recurso::Knuckles);
        glm::vec3 cerca = *principal->getTranslate() + glm::vec3(0, 0, 2.35f);
        cerca.y = terreno->Superficie(cerca.x, cerca.z);
        zombi->setTranslate(&cerca); zombi->setNextTranslate(&cerca);
        glm::vec3 lejos(100, terreno->Superficie(100, 100), 100);
        enemigos[1]->setTranslate(&lejos); enemigos[1]->setNextTranslate(&lejos);
    };
    auto avanzar = [&](int cuadros) {
        for (int i = 0; i < cuadros; ++i)
            zombi->actualizar(*principal, escena->getJugador(), terreno, modelos, 0.05f);
    };
    preparar();
    avanzar(20);
    verificar(escena->getJugador().getVida() == 90, "un ataque resta diez y no diez por cuadro");
    avanzar(32);
    verificar(escena->getJugador().getVida() == 80, "segundo ciclo de ataque resta otros diez");
    preparar(); avanzar(1);
    glm::vec3 retirada = *principal->getTranslate() + glm::vec3(0, 0, -10);
    principal->setTranslate(&retirada);principal->setNextTranslate(&retirada);
    avanzar(20);
    verificar(escena->getJugador().getVida() == 100, "alejarse antes del contacto evita el golpe");
    preparar();
    glm::vec3 centro = (*principal->getTranslate() + *zombi->getTranslate()) * 0.5f;
    centro.y += 2;
    glm::vec3 mitad(2, 3, 0.1f);
    CollitionBox pared(centro, mitad, principal->cameraDetails);
    pared.walkeable = false;
    pared.setNextTranslate(pared.getTranslate());
    modelos.push_back(&pared);
    verificar(hayObstaculoEntre(*principal, *zombi, modelos), "segmento detecta pared");
    avanzar(50);
    verificar(escena->getJugador().getVida() == 100 && !golpear(), "ninguno golpea a traves de la pared");
    modelos.pop_back();
    preparar();
    glm::vec3 detras = *principal->getTranslate() + glm::vec3(0, 0, -2.35f);
    zombi->setTranslate(&detras);zombi->setNextTranslate(&detras);
    verificar(!golpear() && zombi->estaVivo(), "el golpe necesita mirar al enemigo");
    preparar();
    verificar(golpear() && !zombi->estaVivo(), "un golpe mata al zombi de enfrente");
    verificar(zombi->getModelAttributes()->at(0).hitbox == nullptr && zombi->getActive(), "cadaver no bloquea y permite dibujar la caida");
    avanzar(20);
    verificar(escena->getJugador().getVida() == 100, "zombi muerto no causa danio");
    avanzar(40);
    verificar(!zombi->getActive(), "zombi desaparece al terminar la caida");
    preparar();
    verificar(zombi->estaVivo() && zombi->getActive() && zombi->getModelAttributes()->at(0).hitbox,
        "reinicio restaura vida, estado y colision");
    // Comprueba las poses calculadas por el mismo motor que usa el juego.
    bool animacionesBien = zombi->getAnimator().size() == 3;
    for (Animator& animador : zombi->getAnimator()) {
        animador.PlayAnimation();animador.UpdateAnimation(0.05f);
        std::vector<glm::vec3> inicial;
        for (Mesh* malla : zombi->meshes) for (const Vertex& v : malla->vertices) {
            glm::vec4 punto(0);
            for (int k = 0; k < 4; ++k) if (v.m_BoneIDs[k] >= 0)
                punto += animador.GetFinalBoneMatrices()[v.m_BoneIDs[k]] * glm::vec4(v.Position, 1) * v.m_Weights[k];
            inicial.push_back(glm::vec3(punto));
            animacionesBien &= std::isfinite(punto.x) && std::isfinite(punto.y) && std::isfinite(punto.z)
                && glm::length(glm::vec3(punto)) < 5.0f && std::abs(punto.w - 1.0f) < 0.02f;
        }
        for (int i = 0; i < 12; ++i) animador.UpdateAnimation(0.05f);
        size_t n = 0;float cambio = 0;
        for (Mesh* malla : zombi->meshes) for (const Vertex& v : malla->vertices) {
            glm::vec4 punto(0);
            for (int k = 0; k < 4; ++k) if (v.m_BoneIDs[k] >= 0)
                punto += animador.GetFinalBoneMatrices()[v.m_BoneIDs[k]] * glm::vec4(v.Position, 1) * v.m_Weights[k];
            cambio += glm::length(glm::vec3(punto) - inicial[n++]);
        }
        verificar(cambio > 1.0f, animador.getAnimation().getNombre().c_str());
    }
    verificar(animacionesBien, "tres acciones con vertices finitos, pesos normalizados y escala correcta");
    escena->reiniciarCombate();
    log << (fallas == 0 ? "PASS" : "FAIL") << " TOTAL correctas=" << correctas << " fallas=" << fallas << std::endl;
}
