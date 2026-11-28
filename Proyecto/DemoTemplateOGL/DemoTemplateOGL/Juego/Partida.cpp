#include "../Scenario.h"
#include "Partida.h"
#include "Mapa.h"
#include "Combate.h"
#include <algorithm>
#include <fstream>
#include <cmath>

namespace {
void colocar(Model* modelo, glm::vec3 punto) {
    modelo->setTranslate(&punto);modelo->setNextTranslate(&punto);
}
void material(Model* modelo, glm::vec3 color) {
    Material m{};m.hasAmbient=m.hasDiffuse=m.hasSpecular=m.hasShininess=true;
    m.Ambient=m.Diffuse=color;m.Specular=glm::vec3(.03f);m.Shininess=16;
    for (Mesh* mesh : modelo->meshes) { mesh->materials.clear();mesh->materials.push_back(m); }
}
float distanciaXZ(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x-b.x,a.z-b.z)); }
}

Partida::Partida(Scenario& escena) : escena(escena), clima(escena.getMainModel()->cameraDetails) {
    // Los materiales salen del loot; no se crean objetos sueltos en el suelo.
    prepararArboles();prepararCarne();prepararIsla();prepararDefensas();prepararCajas();reiniciar();
}

Partida::~Partida() {
    for (Water* tramo : agua) delete tramo;
    for (Defensa& defensa:defensas) delete defensa.rayo;
}

Model* Partida::encontrar(const std::string& nombre) {
    for (Model* modelo : *escena.getLoadedModels()) if (modelo->name==nombre) return modelo;
    throw std::runtime_error("Recurso de partida ausente: "+nombre);
}

Model* Partida::duplicar(Model* original, glm::vec3 lugar, float escala, const std::string& nombre) {
    Model* modelo=original->clone();modelo->name=nombre;modelo->walkeable=false;
    glm::vec3 s(escala);modelo->setScale(&s);
    lugar.y=escena.getTerreno()->Superficie(lugar.x,lugar.z)+.1f;
    colocar(modelo,lugar);modelo->setActive(true);
    escena.getLoadedModels()->push_back(modelo);return modelo;
}

Model* Partida::crearMarca(glm::vec3 lugar, glm::vec3 color, glm::vec3 mitad) {
    auto vertices=init_cube(0,0,0,mitad.x,mitad.y,mitad.z);auto indices=getCubeIndex();
    Model* modelo=new Model(vertices,static_cast<unsigned int>(vertices.size()),indices,static_cast<unsigned int>(indices.size()),escena.getMainModel()->cameraDetails);
    modelo->name="MarcaConstruccion";material(modelo,color);colocar(modelo,lugar);
    escena.getLoadedModels()->push_back(modelo);return modelo;
}

Model* Partida::crearPicos() {
    Model* modelo=new Model("models/mojo/picos_casa.glb",escena.getMainModel()->cameraDetails);
    modelo->name="Defensa_Picos";modelo->walkeable=false;ajustarColisionPicos(modelo);
    escena.getLoadedModels()->push_back(modelo);return modelo;
}

void Partida::prepararDefensas() {
    for (int i=0;i<4;++i) {
        Defensa defensa;defensa.tipo=i<2?Defensa::Tipo::Picos:Defensa::Tipo::Torreta;
        glm::vec3 lugar(Mapa::Casa.x+(i%2==0?-12.0f:12.0f),0,Mapa::Casa.y-(i<2?27.0f:35.0f));
        lugar.y=escena.getTerreno()->Superficie(lugar.x,lugar.z)+.12f;
        defensa.modelo=i<2?crearPicos():duplicar(encontrar("Mojo_Torreta"),lugar,.45f,"Defensa_Torreta");
        colocar(defensa.modelo,lugar);defensa.modelo->setActive(false);
        defensa.marca=crearMarca(lugar, i<2?glm::vec3(.5f,.28f,.08f):glm::vec3(.12f,.6f,.8f),glm::vec3(i<2?2.7f:1.4f,.08f,1.1f));
        if (i>=2) {
            defensa.modelo->setRotY(180);defensa.modelo->setNextRotY(180);
            defensa.rayo=new Model();defensa.rayo->cameraDetails=escena.getMainModel()->cameraDetails;
            std::vector<Vertex> vertices(2);std::vector<unsigned int> indices;std::vector<Texture> texturas;
            defensa.rayo->meshes.push_back(Mesh::createMesh(vertices,indices,texturas,GL_DYNAMIC_DRAW,GL_DYNAMIC_DRAW,GL_LINES));
            defensa.rayo->gpuDemo=Shader::createShader("shaders/lluvia.vs","shaders/lluvia.fs");
        }
        defensas.push_back(defensa);
    }
    // Las siete cercas retiradas se construyen individualmente en su ubicacion original.
    std::ifstream sitios("models/mojo/cercas_construibles.txt");
    std::string archivo;glm::vec3 local;
    while (sitios>>archivo>>local.x>>local.y>>local.z) {
        Defensa defensa;defensa.tipo=Defensa::Tipo::Picos;defensa.originalCasa=true;
        defensa.modelo=new Model("models/mojo/"+archivo,escena.getMainModel()->cameraDetails);
        defensa.modelo->name="CercaCasa_Construible";defensa.modelo->walkeable=false;ajustarColisionPicos(defensa.modelo);
        glm::vec3 base(Mapa::Casa.x,escena.getTerreno()->Superficie(Mapa::Casa.x,Mapa::Casa.y)-.172013f,Mapa::Casa.y);
        colocar(defensa.modelo,base+local);defensa.modelo->setActive(false);
        escena.getLoadedModels()->push_back(defensa.modelo);
        glm::vec3 marca=base+local;marca.y+=.025f;
        defensa.marca=crearMarca(marca,glm::vec3(.5f,.28f,.08f),glm::vec3(defensa.modelo->AABBsize.m_halfWidth,.025f,defensa.modelo->AABBsize.m_halfDepth));
        defensas.push_back(defensa);
    }
    encontrar("Mojo_Torreta")->setActive(false);
}

void Partida::prepararCajas() {
    Model* original=encontrar("Mojo_Caja de recursos");
    const glm::vec2 sitios[]={{-5,-32},{22,-10},{-20,55},{28,70},{-40,100},{40,115},{-15,150},{65,105}};
    for (const glm::vec2& sitio:sitios) {
        CajaLoot caja;caja.modelo=duplicar(original,glm::vec3(sitio.x,0,sitio.y),.34f,"Caja_Loot");
        caja.lugar=*caja.modelo->getTranslate();cajas.push_back(caja);
    }
    for (int i=2;i<4;++i) {
        CajaLoot caja;caja.defensa=i;
        caja.modelo=duplicar(original,*defensas[i].modelo->getTranslate()+glm::vec3(0,0,-5),.34f,"Caja_Torreta");
        caja.lugar=*caja.modelo->getTranslate();cajas.push_back(caja);
    }
    const glm::vec2 extras[]={{-25,-5},{5,55},{-45,30},{45,20},{-60,145},{-125,135},{-75,175},{95,155}};
    for(const glm::vec2& p:extras) {
        CajaLoot caja;caja.modelo=duplicar(original,glm::vec3(p.x,0,p.y),.34f,"Caja_Loot");
        caja.lugar=*caja.modelo->getTranslate();cajas.push_back(caja);
    }
    original->setActive(false);
}

void Partida::prepararIsla() {
    altar=glm::vec3(75,escena.getTerreno()->Superficie(75,130),130);
    // Cinco franjas forman el canal; queda un paso de tierra de seis unidades al sur.
    const glm::vec4 tramos[]={{75,145,36,6},{60,130,6,24},{90,130,6,24},{64.5f,115,15,6},{85.5f,115,15,6}};
    for (const glm::vec4& t:tramos) {
        Water* tramo=new Water((WCHAR*)L"skydome/agua_plana.png",(WCHAR*)L"textures/water.bmp",t.z,t.w,escena.getMainModel()->cameraDetails);
        for (Mesh* malla:tramo->meshes) malla->VBOGLDrawType=GL_STATIC_DRAW; // Olas en shader; caras superiores visibles.
        colocar(tramo,glm::vec3(t.x,altar.y-.35f,t.y));agua.push_back(tramo);
    }
    crearMarca(altar+glm::vec3(0,.1f,0),glm::vec3(.38f,.45f,.48f),glm::vec3(5,.1f,5));
    for (int i=0;i<4;++i) crearMarca(altar+glm::vec3(i%2?5:-5,1,i<2?-5:5),glm::vec3(.16f,.75f,.8f),glm::vec3(.25f,1,.25f));
    for (int i=1;i<=6;++i) {
        Model* hueso=encontrar("Mojo_Dragon: parte "+std::to_string(i));
        glm::vec3 escala(.6f);hueso->setScale(&escala);colocar(hueso,altar+glm::vec3(0,.2f,0));
        // El esqueleto colocado es visual; no ocupa con una caja todo el altar.
        auto& a=hueso->getModelAttributes()->at(0);delete static_cast<Model*>(a.hitbox);a.hitbox=nullptr;
        huesos.push_back(hueso);
    }
    jefe.modelo=encontrar("Mojo_Dragon completo - jefe final");
    glm::vec3 escala(.65f);jefe.modelo->setScale(&escala);jefe.modelo->walkeable=false;
    auto& a=jefe.modelo->getModelAttributes()->at(0);delete static_cast<Model*>(a.hitbox);a.hitbox=nullptr;
    jefe.modelo->buildCollider(0,3/.65f,0,.85f/.65f,3/.65f,.85f/.65f);
    jefe.modelo->setScale(&escala);colocar(jefe.modelo,altar);
}

float Partida::distancia(glm::vec3 punto) const { return distanciaXZ(punto,*escena.getMainModel()->getTranslate()); }

bool Partida::alFrente(Model* modelo,float alcance) const {
    Model* jugador=escena.getMainModel();glm::vec3 d=*modelo->getTranslate()-*jugador->getTranslate();
    if (std::abs(d.y)>5) return false;d.y=0;const float longitud=glm::length(d);
    if (longitud>alcance) return false;
    const float a=glm::radians(jugador->getRotY());glm::vec3 frente(std::sin(a),0,std::cos(a));
    return (longitud<.01f||glm::dot(frente,d/longitud)>.5f)&&!hayObstaculoEntre(*jugador,*modelo,*escena.getLoadedModels());
}

std::wstring Partida::ayuda() const {
    if (ganada||!escena.getJugador().estaVivo()) return L"";
    if(carneCercana()>=0) return L"E: recoger carne (+5 vida)";
    if (tiempoAviso>0) return aviso;
    if (distancia(altar)<6&&!jefe.activo&&invocacion<0) {
        return colocados<6?L"E: colocar hueso en el altar ("+std::to_wstring(colocados)+L"/6)":L"";
    }
    const int indice=construccionCercana();
    if(indice>=0) return defensas[indice].tipo==Defensa::Tipo::Picos?L"E: construir picos (5 maderas)":L"E: construir torreta (5 metales)";
    return L"";
}

bool Partida::interactuar() {
    if (ganada||!escena.getJugador().estaVivo()) return false;
    Inventario& inv=escena.getJugador().getInventario();
    const int carne=carneCercana();
    if(carne>=0) { carnes[carne].modelo->setActive(false);escena.getJugador().curar(5);return true; }
    if (distancia(altar)<6&&!jefe.activo&&invocacion<0&&colocados<6) {
        if (inv.gastar(Recurso::Hueso,1)) {
            huesos[colocados++]->setActive(true);
            if (colocados==6) invocacion=4;
        }
        return true;
    }
    const int indice=construccionCercana();
    if(indice>=0) {
        Defensa& defensa=defensas[indice];
        Recurso coste=defensa.tipo==Defensa::Tipo::Picos?Recurso::Madera:Recurso::Metal;
        if (inv.cantidad(coste)<5) {
            aviso=coste==Recurso::Madera?L"Necesitas 5 maderas":L"Necesitas 5 metales";tiempoAviso=2.5f;
        } else if (!(defensa.tipo==Defensa::Tipo::Picos?picosLibres(defensa.modelo):lugarLibre(defensa.modelo,*defensa.modelo->getTranslate()))) {
            aviso=L"Apartate de la marca: espacio ocupado";tiempoAviso=2.5f;
        } else if (inv.gastar(coste,5)) {
            defensa.construida=true;defensa.modelo->setActive(true);defensa.marca->setActive(false);
            aviso=L"Defensa construida";tiempoAviso=1.5f;
        }
        return true;
    }
    return false;
}

Recurso Partida::premio() {
    Inventario& inv=escena.getJugador().getInventario();
    if (clima.llueve()&&colocados+inv.cantidad(Recurso::Hueso)<6&&azar()%3==0) return Recurso::Hueso;
    std::vector<Recurso> opciones={Recurso::Madera,Recurso::Metal,Recurso::Comida};
    if (inv.cantidad(Recurso::Bate)==0) opciones.push_back(Recurso::Bate);
    // Knuckles se encuentra exclusivamente dentro de la cueva.
    return opciones[azar()%opciones.size()];
}

void Partida::otorgar(Recurso recurso) {
    Inventario& inv=escena.getJugador().getInventario();
    if (recurso==Recurso::Hueso&&(!clima.llueve()||colocados+inv.cantidad(Recurso::Hueso)>=6)) return;
    if (recurso==Recurso::Comida) { escena.getJugador().curar(5);return; }
    const int cantidad=recurso==Recurso::Madera||recurso==Recurso::Metal?3+static_cast<int>(azar()%4):1;
    inv.agregar(recurso,cantidad);
}

bool Partida::golpear(int danio,float limite) {
    CajaLoot* elegida=nullptr;
    for (CajaLoot& caja:cajas) if (caja.modelo->getActive()&&alFrente(caja.modelo,(std::min)(4.0f,limite))) {
        const float d=distancia(*caja.modelo->getTranslate());if (d<limite) { limite=d;elegida=&caja; }
    }
    const bool contraJefe=jefe.activo&&jefe.modelo->getActive()&&alFrente(jefe.modelo,(std::min)(3.2f,limite));
    if (contraJefe) {
        jefe.vida=(std::max)(0,jefe.vida-danio);
        if (jefe.vida==0) {
            ganada=true;jefe.activo=false;jefe.modelo->setActive(false);
            for (Enemigo* enemigo:escena.getEnemigos()) {
                if (enemigo->estaVivo()) enemigo->recibirGolpe(10000);
                enemigo->setActive(false);
            }
        }
        return true;
    }
    if (!elegida) return false;
    elegida->modelo->setActive(false);elegida->espera=elegida->defensa<0?12.0f:18.0f;
    otorgar(premio());return true;
}

bool Partida::lugarLibre(Model* modelo, glm::vec3 punto, bool unirCasa) {
    const glm::vec3 anterior=*modelo->getTranslate(), siguiente=*modelo->getNextTranslate();
    const bool activo=modelo->getActive();
    modelo->setActive(true);colocar(modelo,punto);
    bool libre=true;glm::vec3 eje(0);
    for (Model* otro:*escena.getLoadedModels()) {
        if (otro==modelo || otro->walkeable) continue;
        if (unirCasa && otro->name.find("Mojo_Casa Dojo Haus_colision_")==0) continue;
        for (ModelAttributes& datos:*otro->getModelAttributes()) {
            if (modelo->colisionaCon(datos,eje)) { libre=false;break; }
        }
        if (!libre) break;
    }
    glm::vec3 restaurar=anterior, proxima=siguiente;
    modelo->setTranslate(&restaurar);modelo->setNextTranslate(&proxima);modelo->setActive(activo);
    return libre;
}

void Partida::reaparecer(CajaLoot& caja) {
    if (caja.defensa>=0) {
        Model* torreta=defensas[caja.defensa].modelo;
        const float a=glm::radians(torreta->getRotY());
        caja.lugar=*torreta->getTranslate()+glm::vec3(std::sin(a),0,std::cos(a))*5.0f;
        caja.lugar.y=escena.getTerreno()->Superficie(caja.lugar.x,caja.lugar.z)+.1f;
    }
    // Esperar si alguien ocupa el lugar; evita materializar una caja sobre el jugador.
    if (distancia(caja.lugar)<4) return;
    for (Enemigo* enemigo:escena.getEnemigos()) if (enemigo->estaVivo()&&distanciaXZ(*enemigo->getTranslate(),caja.lugar)<3) return;
    if (!lugarLibre(caja.modelo,caja.lugar)) return;
    colocar(caja.modelo,caja.lugar);caja.modelo->setActive(true);
}

void Partida::actualizarDefensas(float segundos) {
    std::vector<Model*> obstaculos;
    for (Model* modelo:*escena.getLoadedModels()) {
        bool esCaja=false;for (CajaLoot& caja:cajas) if (modelo==caja.modelo) esCaja=true;
        if (!esCaja) obstaculos.push_back(modelo);
    }
    for (Defensa& defensa:defensas) {
        if (!defensa.construida) continue;
        defensa.ataque-=segundos;if (defensa.ataque>0) continue;
        if (defensa.tipo==Defensa::Tipo::Picos) {
            bool contacto=false;
            for (Enemigo* enemigo:escena.getEnemigos()) if (enemigo->estaVivo()&&
                std::abs(enemigo->getTranslate()->x-defensa.modelo->getTranslate()->x)<defensa.modelo->AABBsize.m_halfWidth+.8f&&
                std::abs(enemigo->getTranslate()->z-defensa.modelo->getTranslate()->z)<defensa.modelo->AABBsize.m_halfDepth+.7f&&
                std::abs(enemigo->getTranslate()->y-defensa.modelo->getTranslate()->y)<4) {
                enemigo->recibirGolpe(35);contacto=true;
            }
            if (contacto) defensa.ataque=.8f;
        } else {
            Enemigo* objetivo=nullptr;float menor=28;
            for (Enemigo* enemigo:escena.getEnemigos()) if (enemigo->estaVivo()) {
                const float d=distanciaXZ(*enemigo->getTranslate(),*defensa.modelo->getTranslate());
                if (d<menor&&!hayObstaculoEntre(*defensa.modelo,*enemigo,obstaculos)) { objetivo=enemigo;menor=d; }
            }
            if (objetivo) {
                objetivo->recibirGolpe(30);defensa.ataque=.65f;
                defensa.rayo->meshes[0]->vertices[0].Position=*defensa.modelo->getTranslate()+glm::vec3(0,2,0);
                defensa.rayo->meshes[0]->vertices[1].Position=*objetivo->getTranslate()+glm::vec3(0,2,0);
                glm::vec3 d=*objetivo->getTranslate()-*defensa.modelo->getTranslate();
                float giro=glm::degrees(std::atan2(d.x,d.z));defensa.modelo->setRotY(giro);defensa.modelo->setNextRotY(giro);
            }
        }
    }
}

void Partida::actualizarApariciones(float segundos) {
    oleada-=segundos;if (oleada>0) return;oleada=18;
    const glm::vec2 puntos[]={{-25,-25},{30,-30},{-30,60},{40,105},{-5,155},{43,170},{65,100},{100,145},{-125,135},{-70,180}};
    const size_t cantidad=sizeof(puntos)/sizeof(puntos[0]);
    Enemigo* libre=nullptr;
    for (Enemigo* enemigo:escena.getEnemigos()) if (!enemigo->estaVivo()&&!enemigo->getActive()) { libre=enemigo;break; }
    if (!libre) return;
    for (size_t i=0;i<cantidad;++i) {
        const glm::vec2 punto=puntos[(siguienteAparicion+i)%cantidad];glm::vec3 lugar(punto.x,escena.getTerreno()->Superficie(punto.x,punto.y),punto.y);
        if (distancia(lugar)<14||distancia(lugar)>65) continue;
        bool ocupado=false;
        for (Enemigo* enemigo:escena.getEnemigos()) if (enemigo->estaVivo()&&distanciaXZ(*enemigo->getTranslate(),lugar)<4) ocupado=true;
        if (ocupado) continue;
        libre->aparecer(lugar);
        if (!lugarLibre(libre,lugar)) {
            libre->recibirGolpe(100);libre->cancelarCarne();libre->setActive(false);continue;
        }
        siguienteAparicion=(siguienteAparicion+i+1)%cantidad;return;
    }
}

void Partida::actualizarJefe(float segundos) {
    if (invocacion>=0) {
        invocacion-=segundos;
        if (invocacion<=0) {
            invocacion=-1;for (Model* hueso:huesos) hueso->setActive(false);
            jefe.activo=true;jefe.modelo->setActive(true);colocar(jefe.modelo,altar);
        }
    }
    if (!jefe.activo) return;
    jefe.ataque-=segundos;Model* principal=escena.getMainModel();
    glm::vec3 d=*principal->getTranslate()-*jefe.modelo->getTranslate();d.y=0;
    const float longitud=glm::length(d);
    if (longitud>2.6f&&longitud<65) {
        d/=longitud;glm::vec3 lugar=*jefe.modelo->getTranslate()+d*segundos*2.8f;
        lugar.y=escena.getTerreno()->Superficie(lugar.x,lugar.z);
        jefe.modelo->setNextTranslate(&lugar);
        jefe.modelo->setNextRotY(glm::degrees(std::atan2(d.x,d.z)));
    }
    if (longitud<3.8f&&jefe.ataque<=0&&std::abs(principal->getTranslate()->y-jefe.modelo->getTranslate()->y)<4&&
        !hayObstaculoEntre(*jefe.modelo,*principal,*escena.getLoadedModels())) {
        escena.getJugador().recibirDanio(20);jefe.ataque=1.5f;
    }
}

void Partida::actualizar(float segundos) {
    tiempoAviso=(std::max)(0.0f,tiempoAviso-segundos);
    clima.actualizar(segundos,*escena.getMainModel()->getTranslate());
    if (ganada||!escena.getJugador().estaVivo()) return;
    actualizarDefensas(segundos);actualizarCarne(segundos);actualizarApariciones(segundos);actualizarJefe(segundos);
    for (CajaLoot& caja:cajas) {
        if (caja.modelo->getActive()) {
            const float giro=std::fmod(caja.modelo->getRotY()+45.0f*segundos,360.0f);
            caja.modelo->setRotY(giro);caja.modelo->setNextRotY(giro);
            // Solo gira la apariencia: una colision estable evita empujar o encerrar al jugador.
            Model* colision=static_cast<Model*>(caja.modelo->getModelAttributes()->at(0).hitbox);
            if(colision) { colision->setRotY(0);colision->setNextRotY(0); }
            continue;
        }
        if (caja.defensa>=0&&!defensas[caja.defensa].construida) continue;
        caja.espera-=segundos;if (caja.espera<=0) reaparecer(caja);
    }
}

void Partida::dibujar() {
    const bool mezcla=glIsEnabled(GL_BLEND)!=0;
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    for (Water* tramo:agua) tramo->Draw();
    for (Defensa& defensa:defensas) if (defensa.construida&&defensa.rayo&&defensa.ataque>.5f) {
        Shader& shader=*defensa.rayo->gpuDemo;shader.use();
        shader.setMat4("view",escena.getMainModel()->cameraDetails->getView());
        shader.setMat4("projection",escena.getMainModel()->cameraDetails->getProjection());
        shader.setVec3("color",glm::vec3(1,.12f,.06f));
        defensa.rayo->Draw(shader,0);shader.desuse();
    }
    if (!mezcla) glDisable(GL_BLEND);
    clima.dibujar();
}

std::wstring Partida::objetivo() const {
    if (ganada) return L"VICTORIA: dragon derrotado. R: reiniciar";
    if (!escena.getJugador().estaVivo()) return L"Has muerto. R: reiniciar";
    if (invocacion>=0) return L"El esqueleto esta completo... El dragon esta despertando";
    if (jefe.activo) return L"Dragon: "+std::to_wstring(jefe.vida)+L" / 600";
    return std::wstring(clima.llueve()?L"LLUVIA: ":L"Seco: ")+std::to_wstring(clima.segundosCambio())+
        L"s | Altar: "+std::to_wstring(colocados)+L"/6 | (75,130)";
}

void Partida::reiniciar() {
    tiempoAviso=0;aviso.clear();siguienteCarne=0;
    for(CarneDrop& carne:carnes) { carne.vida=0;carne.modelo->setActive(false); }
    for(Enemigo* enemigo:escena.getEnemigos()) enemigo->cancelarCarne();
    clima.reiniciar();azar.seed(std::random_device{}());colocados=0;ganada=false;invocacion=-1;oleada=20;siguienteAparicion=0;
    for (Model* hueso:huesos) hueso->setActive(false);
    jefe.activo=false;jefe.vida=600;jefe.ataque=0;jefe.modelo->setActive(false);colocar(jefe.modelo,altar);
    for (Defensa& defensa:defensas) { defensa.construida=false;defensa.ataque=0;defensa.modelo->setActive(false);defensa.marca->setActive(true); }
    for (CajaLoot& caja:cajas) { caja.modelo->setRotY(0);caja.modelo->setNextRotY(0);colocar(caja.modelo,caja.lugar);caja.espera=caja.defensa<0?0:1;caja.modelo->setActive(caja.defensa<0); }
}
