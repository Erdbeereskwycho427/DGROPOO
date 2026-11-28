#include "Enemigo.h"
#include "Combate.h"
#include <cmath>
#include <fstream>
#include <stdexcept>

Enemigo::Enemigo(Camera* camara, const glm::vec3& inicio, const std::string& nombre)
    : Model("models/mojo/zombi_animado.glb", camara), posicionInicial(inicio) {
    name = nombre;
    walkeable = false;
    glm::vec3 escala(4.5f / (AABBsize.m_halfHeight * 2.0f));
    setScale(&escala);
    // Los nombres evitan depender del orden de exportacion de Blender.
    auto clips = Animation::loadAllAnimations("models/mojo/zombi_animado.glb",
        GetBoneInfoMap(), getBonesInfo(), GetBoneCount());
    bool tieneCaminar = false, tieneAtacar = false, tieneMorir = false;
    for (unsigned int i = 0; i < clips.size(); ++i) {
        setAnimator(Animator(clips[i]));
        const float duracion = static_cast<float>(clips[i].GetDuration() / clips[i].GetTicksPerSecond());
        if (clips[i].getNombre() == "Caminar") { caminar = i; tieneCaminar = true; }
        if (clips[i].getNombre() == "Atacar") { atacar = i; duracionAtaque = duracion; tieneAtacar = true; }
        if (clips[i].getNombre() == "Morir") { morir = i; duracionMuerte = duracion; tieneMorir = true; }
    }
    if (!tieneCaminar || !tieneAtacar || !tieneMorir)
        throw std::runtime_error("Falta una accion del zombi");
    reiniciar();
}

void Enemigo::crearColision() {
    ModelAttributes& datos = getModelAttributes()->at(0);
    delete static_cast<Model*>(datos.hitbox);
    datos.hitbox = nullptr;
    const float escala = getScale()->y;
    // Una caja de torso: los brazos animados no bloquean toda la puerta.
    buildCollider(0, 2.25f / escala, 0, 0.65f / escala, 2.25f / escala, 0.5f / escala);
    setScale(getScale());
}

void Enemigo::reiniciar() {
    vida = 100;
    carnePendiente = false;
    estado = Estado::Quieto;
    tiempoEstado = 0;
    golpeRealizado = false;
    setActive(true);
    crearColision();
    setTranslate(&posicionInicial);
    setNextTranslate(&posicionInicial);
    setRotY(0); setNextRotY(0);
    glm::vec3 cero(0); setVelocity(&cero);
    setAnimation(caminar);
    getAnimator()[caminar].PlayAnimation();
    pausarAnimacion(true);
}

void Enemigo::cambiarEstado(Estado nuevo) {
    if (estado == nuevo) return;
    estado = nuevo;
    tiempoEstado = 0;
    golpeRealizado = false;
    const unsigned int clip = nuevo == Estado::Atacando ? atacar : nuevo == Estado::Muerto ? morir : caminar;
    setAnimation(clip);
    // Reinicia tambien si repetimos el mismo ataque en el siguiente ciclo.
    getAnimator()[clip].PlayAnimation();
    pausarAnimacion(nuevo == Estado::Quieto);
    const char* nombres[] = { "QUIETO", "PERSIGUIENDO", "ATACANDO", "MUERTO" };
    std::ofstream("enemigos.log", std::ios::app) << name << " " << nombres[static_cast<int>(nuevo)] << '\n';
}

void Enemigo::recibirGolpe(int danioRecibido) {
    if (!estaVivo() || danioRecibido <= 0) return;
    vida = (std::max)(0, vida - danioRecibido);
    if (vida > 0) return;
    carnePendiente = true;
    cambiarEstado(Estado::Muerto);
    ModelAttributes& datos = getModelAttributes()->at(0);
    delete static_cast<Model*>(datos.hitbox);
    datos.hitbox = nullptr; // El cadaver ya no bloquea, pero se sigue dibujando la caida.
    setNextTranslate(getTranslate());
}

void Enemigo::actualizar(Model& principal, Jugador& jugador, Terreno* terreno,
                        const std::vector<Model*>& modelos, float segundos) {
    if (!terreno || segundos <= 0) return;
    tiempoEstado += segundos;
    if (!estaVivo()) {
        if (tiempoEstado >= duracionMuerte - 0.05f) setActive(false);
        return;
    }
    if (!jugador.estaVivo()) { cambiarEstado(Estado::Quieto); return; }
    glm::vec3 posicion = *getTranslate();
    glm::vec3 direccion = *principal.getTranslate() - posicion;
    const float diferenciaAltura = std::abs(direccion.y);
    direccion.y = 0;
    const float distancia = glm::length(direccion);
    if (estado == Estado::Atacando) {
        if (!golpeRealizado && tiempoEstado >= momentoDelGolpe) {
            golpeRealizado = true; // Solo una vez por ataque, no una vez por cuadro.
            if (distancia <= alcanceAtaque && diferenciaAltura < 3.0f &&
                !hayObstaculoEntre(*this, principal, modelos)) jugador.recibirDanio(danio);
        }
        if (tiempoEstado < duracionAtaque) return;
        cambiarEstado(Estado::Quieto);
    }
    if (distancia > radioDeteccion) { cambiarEstado(Estado::Quieto); return; }
    if (distancia > 0.01f) {
        direccion /= distancia;
        setNextRotY(glm::degrees(std::atan2(direccion.x, direccion.z)));
    }
    if (distancia <= distanciaParada + 0.01f) {
        if (diferenciaAltura < 3.0f && !hayObstaculoEntre(*this, principal, modelos))
            cambiarEstado(Estado::Atacando);
        else cambiarEstado(Estado::Quieto);
        return;
    }
    cambiarEstado(Estado::Persiguiendo);
    const float paso = (std::min)(velocidad * segundos, distancia - distanciaParada);
    posicion += direccion * paso;
    posicion.y = terreno->Superficie(posicion.x, posicion.z);
    setNextTranslate(&posicion); // Scene confirma el movimiento si no hay colision.
}
