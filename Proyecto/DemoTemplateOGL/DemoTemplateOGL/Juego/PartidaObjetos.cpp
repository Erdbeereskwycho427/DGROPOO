#include "../Scenario.h"
#include "Partida.h"
#include <cmath>

void Partida::prepararArboles() {
    Model* original=encontrar("Mojo_Arbol");
    auto tronco=[](Model* arbol) {
        const glm::vec3 escala=*arbol->getScale();
        auto& datos=arbol->getModelAttributes()->at(0);
        delete static_cast<Model*>(datos.hitbox);datos.hitbox=nullptr;
        const float alto=arbol->AABBsize.m_halfHeight*2;
        arbol->buildCollider(arbol->AABBsize.m_center.x,alto*.35f,arbol->AABBsize.m_center.z,
            .3f/escala.x,alto*.35f,.3f/escala.z);
        glm::vec3 s=escala;arbol->setScale(&s);
        arbol->setTranslate(arbol->getTranslate());arbol->setNextTranslate(arbol->getTranslate());
    };
    tronco(original);
    const glm::vec2 puntos[]={{-60,-30},{55,-45},{-80,40},{60,45},{-50,80},{10,85},{70,85},{-85,115},
        {-135,145},{-140,185},{-60,175},{115,165},{120,110},{-35,25},{35,25},{0,60},
        {-25,-55},{30,-65},{80,-20},{-80,-50},{-145,70},{130,55},{-45,125},{20,135}};
    for(int i=0;i<24;++i) {
        Model* arbol=duplicar(original,glm::vec3(puntos[i].x,0,puntos[i].y),.85f+(i%4)*.12f,"Bosque_Arbol");
        tronco(arbol);
    }
}

void Partida::ajustarColisionPicos(Model* modelo) {
    auto& datos=modelo->getModelAttributes()->at(0);
    delete static_cast<Model*>(datos.hitbox);datos.hitbox=nullptr;
    const Node& caja=modelo->AABBsize;
    float ancho=caja.m_halfWidth,profundo=caja.m_halfDepth;
    // Colision en el cuerpo central de la barrera, no en el aire entre las patas diagonales.
    if(ancho>=profundo) profundo=(std::min)(profundo,.22f);
    else ancho=(std::min)(ancho,.22f);
    modelo->buildCollider(caja.m_center.x,caja.m_center.y,caja.m_center.z,ancho,caja.m_halfHeight,profundo);
    glm::vec3 uno(1);modelo->setScale(&uno);
    modelo->setTranslate(modelo->getTranslate());modelo->setNextTranslate(modelo->getTranslate());
}

int Partida::construccionCercana() const {
    int indice=-1;float menor=4;
    for(size_t i=0;i<defensas.size();++i) if(!defensas[i].construida) {
        const float d=distancia(*defensas[i].modelo->getTranslate());
        if(d<menor) { menor=d;indice=static_cast<int>(i); }
    }
    return indice;
}

bool Partida::picosLibres(Model* modelo) {
    const bool activo=modelo->getActive();modelo->setActive(true);
    glm::vec3 eje(0);
    bool libre=!modelo->colisionaCon(escena.getMainModel()->getModelAttributes()->at(0),eje);
    for(Enemigo* enemigo:escena.getEnemigos()) if(enemigo->estaVivo())
        libre &= !modelo->colisionaCon(enemigo->getModelAttributes()->at(0),eje);
    if(jefe.activo) libre &= !modelo->colisionaCon(jefe.modelo->getModelAttributes()->at(0),eje);
    modelo->setActive(activo);
    return libre;
}

void Partida::prepararCarne() {
    Model* original=new Model("models/mojo/low-poly_tbone_steak.glb",escena.getMainModel()->cameraDetails);
    original->name="Carne_Zombi";original->walkeable=false;
    escena.getLoadedModels()->push_back(original);
    for(int i=0;i<12;++i) {
        CarneDrop carne;
        carne.modelo=i==0?original:duplicar(original,glm::vec3(0),.13f,"Carne_Zombi");
        auto& datos=carne.modelo->getModelAttributes()->at(0);
        delete static_cast<Model*>(datos.hitbox);datos.hitbox=nullptr; // Los objetos pequenos no bloquean el paso.
        glm::vec3 escala(.13f);carne.modelo->setScale(&escala);carne.modelo->setActive(false);
        carnes.push_back(carne);
    }
}

void Partida::actualizarCarne(float segundos) {
    for(CarneDrop& carne:carnes) if(carne.modelo->getActive()) {
        carne.vida-=segundos;
        if(carne.vida<=0) carne.modelo->setActive(false);
        else {
            float giro=carne.modelo->getRotY()+segundos*40;
            carne.modelo->setRotY(giro);carne.modelo->setNextRotY(giro);
        }
    }
    for(Enemigo* enemigo:escena.getEnemigos()) {
        glm::vec3 lugar;
        if(!enemigo->tomarCarnePendiente(lugar)) continue;
        CarneDrop& carne=carnes[siguienteCarne++%carnes.size()];
        lugar.y=escena.getTerreno()->Superficie(lugar.x,lugar.z)+.15f;
        carne.modelo->setTranslate(&lugar);carne.modelo->setNextTranslate(&lugar);
        carne.modelo->setActive(true);carne.vida=60;
    }
}

int Partida::carneCercana() const {
    int indice=-1;float menor=3;
    for(size_t i=0;i<carnes.size();++i) if(carnes[i].modelo->getActive()&&alFrente(carnes[i].modelo,menor)) {
        menor=distancia(*carnes[i].modelo->getTranslate());indice=static_cast<int>(i);
    }
    return indice;
}
