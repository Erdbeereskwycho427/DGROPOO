#include "ValidarPartida.h"
#include "../Juego/Partida.h"
#include "../Juego/Mapa.h"
extern bool checkInput(GameActions*, Scene*);
#include "../InputDevices/KeyboardInput.h"
#include <fstream>

void validarPartida(Scenario* escena) {
    std::ofstream log("validacion_partida.log",std::ios::trunc);
    int pasa=0,falla=0;
    auto prueba=[&](bool bien,const char* nombre) { bien?++pasa:++falla;log<<(bien?"PASS ":"FAIL ")<<nombre<<std::endl; };
    Partida& partida=*escena->getPartida();Inventario& inv=escena->getJugador().getInventario();
    Model* jugador=escena->getMainModel();
    const double tiempo=gameTime.deltaTime;gameTime.deltaTime=50;
    auto colocar=[](Model* modelo,glm::vec3 p) { modelo->setTranslate(&p);modelo->setNextTranslate(&p);glm::vec3 cero(0);modelo->setVelocity(&cero); };
    auto ir=[&](glm::vec3 p) { p.y=escena->getTerreno()->Superficie(p.x,p.z);colocar(jugador,p);jugador->setRotY(0);jugador->setNextRotY(0); };
    auto reiniciar=[&]() { escena->reiniciarCombate(); };
    auto capturar=[&](const char* archivo) {
        escena->update();escena->Render();glFinish();GLint vp[4];glGetIntegerv(GL_VIEWPORT,vp);
        FIBITMAP* bitmap=FreeImage_Allocate(vp[2],vp[3],24);glPixelStorei(GL_PACK_ALIGNMENT,4);
        glReadPixels(0,0,vp[2],vp[3],GL_BGR,GL_UNSIGNED_BYTE,FreeImage_GetBits(bitmap));
        prueba(FreeImage_Save(FIF_PNG,bitmap,archivo)!=0,archivo);FreeImage_Unload(bitmap);
    };
    prueba(escena->getEnemigos().size()==6,"pool de seis enemigos");
    reiniciar();
    int vivos=0;for (Enemigo* e:escena->getEnemigos()) vivos+=e->estaVivo();
    prueba(vivos==2,"dos enemigos iniciales y cuatro reservas");
    partida.actualizar(21);
    vivos=0;for (Enemigo* e:escena->getEnemigos()) vivos+=e->estaVivo();
    prueba(vivos==3,"temporizador activa un enemigo de reserva");
    for(int i=0;i<12;++i) partida.actualizar(19);
    vivos=0;for (Enemigo* e:escena->getEnemigos()) vivos+=e->estaVivo();
    prueba(vivos<=6,"limite de enemigos simultaneos");
    reiniciar();
    const Defensa& picos=partida.getDefensas()[0];ir(*picos.modelo->getTranslate()+glm::vec3(0,0,-3));
    prueba(partida.interactuar()&&!picos.construida,"no construir sin cinco materiales");
    inv.agregar(Recurso::Madera,5);partida.interactuar();
    prueba(picos.construida&&picos.modelo->getActive()&&inv.cantidad(Recurso::Madera)==0,"picos descuentan cinco maderas y aparecen");
    prueba(!inv.gastar(Recurso::Madera,5),"no gastar por debajo de cero");
    Enemigo* e=escena->getEnemigos()[0];
    e->aparecer(*picos.modelo->getTranslate()+glm::vec3(0,0,-.9f));
    partida.actualizar(.1f);prueba(e->getVida()==65,"picos hacen dano al contacto");
    partida.actualizar(.1f);prueba(e->getVida()==65,"picos tienen espera entre danos");
    partida.actualizar(.9f);partida.actualizar(.9f);prueba(!e->estaVivo(),"picos pueden eliminar zombis");
    const Defensa& torreta=partida.getDefensas()[2];ir(*torreta.modelo->getTranslate()+glm::vec3(0,0,3));
    inv.agregar(Recurso::Metal,5);partida.interactuar();
    prueba(torreta.construida&&inv.cantidad(Recurso::Metal)==0,"torreta cuesta cinco metales");
    e->aparecer(*torreta.modelo->getTranslate()+glm::vec3(0,0,-10));
    partida.actualizar(1.1f);prueba(e->getVida()==70,"torreta ataca a un enemigo visible");
    prueba(partida.getCajas()[8].modelo->getActive(),"torreta genera una caja delante");
    size_t cajas=partida.getCajas().size();partida.actualizar(40);
    prueba(partida.getCajas().size()==cajas&&partida.getCajas()[8].modelo->getActive(),"una sola caja pendiente por torreta");
    reiniciar();
    const CajaLoot& caja=partida.getCajas()[0];ir(caja.lugar+glm::vec3(0,0,-2.8f));
    prueba(partida.golpear(25,10)&&!caja.modelo->getActive(),"romper una caja real entrega loot");
    const int premios=inv.cantidad(Recurso::Madera)+inv.cantidad(Recurso::Metal)+inv.cantidad(Recurso::Piedra)+inv.cantidad(Recurso::Bate)+inv.cantidad(Recurso::Knuckles);
    prueba(premios>0||escena->getJugador().getVida()==100,"premio de caja procesado");
    partida.actualizar(26);prueba(!caja.modelo->getActive(),"no reaparecer caja encima del jugador");
    ir(glm::vec3(5,0,-5));partida.actualizar(.1f);prueba(caja.modelo->getActive(),"caja del mapa reaparece por tiempo");
    inv.agregar(Recurso::Bate);inv.agregar(Recurso::Knuckles);
    bool armas=false,huesosSecos=false;
    partida.getClima().reiniciar();
    for(int i=0;i<10000;++i) { Recurso r=partida.premio();armas|=r==Recurso::Bate||r==Recurso::Knuckles;huesosSecos|=r==Recurso::Hueso; }
    prueba(!armas,"armas poseidas excluidas de diez mil premios");
    prueba(!huesosSecos,"cero huesos en tiempo seco");
    partida.otorgar(Recurso::Hueso);prueba(inv.cantidad(Recurso::Hueso)==0,"no otorgar hueso fuera de la lluvia");
    partida.getClima().reiniciar(60);bool huesosLluvia=false;
    for(int i=0;i<1000;++i) huesosLluvia|=partida.premio()==Recurso::Hueso;
    prueba(huesosLluvia,"lluvia habilita huesos en loot");
    for(int i=0;i<10;++i) partida.otorgar(Recurso::Hueso);
    prueba(inv.cantidad(Recurso::Hueso)==6,"no entregar mas de seis huesos");
    const glm::vec3 centro=partida.centroIsla();ir(centro);
    for(int i=0;i<6;++i) partida.interactuar();
    prueba(partida.huesosColocados()==6&&inv.cantidad(Recurso::Hueso)==0,"colocar seis piezas en el altar consume huesos");
    partida.actualizar(4.1f);prueba(partida.getJefe().activo&&partida.getJefe().modelo->getActive(),"esqueleto completo invoca jefe");
    ir(centro+glm::vec3(0,0,-2.8f));
    for(int i=0;i<6;++i) partida.golpear(100,10);
    prueba(partida.victoria()&&partida.getJefe().vida==0,"derrotar jefe produce victoria");
    capturar("victoria_mayusculas.png");
    partida.actualizar(300);vivos=0;for (Enemigo* enemigo:escena->getEnemigos()) vivos+=enemigo->estaVivo();
    prueba(vivos==0,"victoria detiene todas las apariciones");
    reiniciar();prueba(!partida.victoria()&&!partida.getJefe().activo&&partida.huesosColocados()==0,"reinicio limpia ritual y victoria");
    const float tierra=escena->getTerreno()->Superficie(75,130),canal=escena->getTerreno()->Superficie(60,130),paso=escena->getTerreno()->Superficie(75,115);
    prueba(tierra>canal+.5f&&std::abs(paso-tierra)<.2f,"isla elevada, canal somero y paso seco");
    e->aparecer(glm::vec3(95,escena->getTerreno()->Superficie(95,95),95));
    reiniciar();
    prueba(glm::length(glm::vec2(e->getTranslate()->x,e->getTranslate()->z)-Mapa::InicioZombi(0))<.01f,"reinicio restaura puntos originales de enemigos");
    // Una torreta espera a que desaparezca una pared que ocupa su punto de loot.
    const Defensa& puesto=partida.getDefensas()[2];
    ir(*puesto.modelo->getTranslate()+glm::vec3(0,0,3));inv.agregar(Recurso::Metal,5);partida.interactuar();
    glm::vec3 bloque=partida.getCajas()[8].lugar,mitad(2,3,2);bloque.y+=1;
    CollitionBox obstaculo(bloque,mitad,jugador->cameraDetails);obstaculo.walkeable=false;
    obstaculo.setNextTranslate(obstaculo.getTranslate());escena->getLoadedModels()->push_back(&obstaculo);
    partida.actualizar(2);
    prueba(!partida.getCajas()[8].modelo->getActive(),"caja de torreta no aparece dentro de una pared");
    escena->getLoadedModels()->pop_back();partida.actualizar(.1f);
    prueba(partida.getCajas()[8].modelo->getActive(),"caja aparece al liberarse su punto");
    reiniciar();
    escena->getJugador().recibirDanio(20);partida.otorgar(Recurso::Comida);
    prueba(escena->getJugador().getVida()==85&&inv.cantidad(Recurso::Comida)==0,"carne de loot cura cinco puntos");
    // Misma duracion de animacion con 30 y 60 cuadros por segundo.
    {
        Water a((WCHAR*)L"skydome/agua_plana.png",(WCHAR*)L"textures/water.bmp",2,2,jugador->cameraDetails);
        Water b((WCHAR*)L"skydome/agua_plana.png",(WCHAR*)L"textures/water.bmp",2,2,jugador->cameraDetails);
        gameTime.deltaTime=1000.0/60;for(int i=0;i<60;++i) a.Draw();
        gameTime.deltaTime=1000.0/30;for(int i=0;i<30;++i) b.Draw();
        prueba(std::abs(a.getTiempoAnimacion()-1)<.001f&&std::abs(a.getTiempoAnimacion()-b.getTiempoAnimacion())<.001f,
            "agua mantiene velocidad a 30 y 60 FPS");
        gameTime.deltaTime=50;
    }
    reiniciar();
    // Comprobar tambien el circuito usando las mismas entradas de la partida.
    while (inv.cantidad(Recurso::Madera)<5) partida.otorgar(Recurso::Madera);
    const int maderasAntes=inv.cantidad(Recurso::Madera);
    ir(*partida.getDefensas()[0].modelo->getTranslate()+glm::vec3(0,0,-3));
    KEYS[input.E]=true;escena->update();KEYS[input.E]=false;escena->update();
    prueba(partida.getDefensas()[0].construida&&inv.cantidad(Recurso::Madera)==maderasAntes-5,
        "construir con E usa cinco unidades del material de loot");
    reiniciar();
    const CajaLoot& cajaReal=partida.getCajas()[0];ir(cajaReal.lugar+glm::vec3(0,0,-2.8f));
    KEYS[input.F]=true;escena->update();KEYS[input.F]=false;
    for(int i=0;i<9;++i) escena->update();
    prueba(!cajaReal.modelo->getActive(),"animacion del golpe rompe caja al contacto usando F real");
    reiniciar();ir(glm::vec3(75,0,105));bool entrada=true;
    for(int i=1;i<=125;++i) {
        const float z=105+i*.2f;
        glm::vec3 destino(75,escena->getTerreno()->Superficie(75,z),z);
        jugador->setNextTranslate(&destino);escena->Scene::update();
        entrada &= std::abs(jugador->getTranslate()->z-z)<.02f&&jugador->getTranslate()->y>=destino.y-.05f;
    }
    prueba(entrada,"camino seco de entrada al altar transitable con colisiones reales");
    reiniciar();
    // Construir encima del punto no debe encerrar al jugador ni cobrar materiales.
    ir(*partida.getDefensas()[2].modelo->getTranslate());inv.agregar(Recurso::Metal,5);
    partida.interactuar();
    prueba(!partida.getDefensas()[2].construida&&inv.cantidad(Recurso::Metal)==5,
        "construir sobre la marca de torreta se rechaza sin cobrar");
    ir(*partida.getDefensas()[2].modelo->getTranslate()+glm::vec3(0,0,3));partida.interactuar();
    prueba(partida.getDefensas()[2].construida&&inv.cantidad(Recurso::Metal)==0,
        "apartarse permite construir la torreta");
    glm::vec3 salida=*jugador->getTranslate()+glm::vec3(0,0,1);
    jugador->setNextTranslate(&salida);escena->Scene::update();
    prueba(glm::length(glm::vec2(jugador->getTranslate()->x-salida.x,jugador->getTranslate()->z-salida.z))<.02f,
        "jugador puede salir tras construir torreta");
    reiniciar();
    // Usar checkInput real y proyectar el desplazamiento a coordenadas de pantalla.
    bool derecha=true,izquierda=true;
    for(float giro:{0.0f,90.0f}) {
        ir(glm::vec3(5,0,-5));jugador->setRotY(giro);jugador->setNextRotY(giro);
        jugador->cameraDetails->CamaraUpdate(giro,jugador->getTranslate());
        const glm::mat4 vista=jugador->cameraDetails->getView();double salto=0;
        const glm::vec4 inicio=vista*glm::vec4(*jugador->getTranslate(),1);
        { GameActions acciones;acciones.jump=&salto;KEYS[input.D]=true;checkInput(&acciones,escena);KEYS[input.D]=false;
          derecha &= (vista*glm::vec4(*jugador->getNextTranslate(),1)).x>inicio.x+.01f; }
        jugador->setNextTranslate(jugador->getTranslate());
        { GameActions acciones;acciones.jump=&salto;KEYS[input.A]=true;checkInput(&acciones,escena);KEYS[input.A]=false;
          izquierda &= (vista*glm::vec4(*jugador->getNextTranslate(),1)).x<inicio.x-.01f; }
    }
    prueba(derecha,"D desplaza hacia la derecha de pantalla en dos orientaciones");
    prueba(izquierda,"A desplaza hacia la izquierda de pantalla en dos orientaciones");
    reiniciar();bool knucklesEnLoot=false;
    for(int i=0;i<10000;++i) knucklesEnLoot|=partida.premio()==Recurso::Knuckles;
    prueba(!knucklesEnLoot,"Knuckles excluido del loot incluso sin poseerlo");
    prueba(glm::length(Mapa::Casa)<30&&Mapa::Cueva.y>150,"casa central y cueva cerca del borde");
    bool soloKnuckles=true,sueloLimpio=true;
    for(const Recolectable& objeto:escena->getRecogibles()) soloKnuckles &= objeto.getTipo()==Recurso::Knuckles;
    for(Model* modelo:*escena->getLoadedModels()) {
        sueloLimpio &= modelo->name!="Mojo_Roca"&&modelo->name!="Mojo_Tronco"&&modelo->name!="Mojo_Lingote de plata"&&modelo->name!="Mojo_Comida"&&modelo->name!="Mojo_Bate";
    }
    prueba(soloKnuckles&&sueloLimpio,"sin materiales, roca ni bate sueltos en el piso");
    bool madera=false,metal=false,comida=false,bate=false,piedra=false;
    reiniciar();
    for(int i=0;i<10000;++i) {
        Recurso r=partida.premio();madera|=r==Recurso::Madera;metal|=r==Recurso::Metal;
        comida|=r==Recurso::Comida;bate|=r==Recurso::Bate;piedra|=r==Recurso::Piedra;
    }
    prueba(madera&&metal&&comida&&bate&&!piedra,"premios aleatorios incluyen materiales, comida y bate, excluyen roca");
    int cantidades=0;bool rango=true;
    for(int i=0;i<200;++i) {
        int antes=inv.cantidad(Recurso::Madera);partida.otorgar(Recurso::Madera);
        int diferencia=inv.cantidad(Recurso::Madera)-antes;
        rango &= diferencia>=3&&diferencia<=6;cantidades|=1<<diferencia;
    }
    prueba(rango&&cantidades==120,"materiales otorgan cantidades aleatorias de tres a seis unidades");
    reiniciar();int restaurables=0,preconstruidas=0;
    for(const Defensa& defensa:partida.getDefensas()) if(defensa.originalCasa) { ++restaurables;preconstruidas+=defensa.modelo->getActive(); }
    prueba(restaurables==7&&preconstruidas==0,"siete cercas de casa empiezan sin construir");
    const Defensa& cerca=partida.getDefensas()[8];
    ir(*cerca.modelo->getTranslate()+glm::vec3(0,0,-3));inv.agregar(Recurso::Madera,5);partida.interactuar();
    prueba(cerca.construida&&inv.cantidad(Recurso::Madera)==0,"restaurar cerca original cuesta cinco maderas");
    reiniciar();
    // Balance y botin de los enemigos.
    reiniciar();ir(glm::vec3(5,0,-5));
    glm::vec3 delante=*jugador->getTranslate()+glm::vec3(0,0,2.35f);
    delante.y=escena->getTerreno()->Superficie(delante.x,delante.z);e->aparecer(delante);
    for(int i=0;i<20;++i) e->actualizar(*jugador,escena->getJugador(),escena->getTerreno(),*escena->getLoadedModels(),.05f);
    prueba(escena->getJugador().getVida()==90,"ataque de zombi resta exactamente diez");
    e->recibirGolpe(100);partida.actualizar(.01f);
    int carneActiva=0;for(const CarneDrop& c:partida.getCarnes()) carneActiva+=c.modelo->getActive();
    prueba(carneActiva==1,"zombi muerto suelta una carne");
    prueba(partida.interactuar()&&escena->getJugador().getVida()==95,"recoger carne cura exactamente cinco");
    e->recibirGolpe(100);partida.actualizar(.01f);carneActiva=0;
    for(const CarneDrop& c:partida.getCarnes()) carneActiva+=c.modelo->getActive();
    prueba(carneActiva==0,"cadaver no vuelve a soltar carne ni se recoge dos veces");
    e->aparecer(*jugador->getTranslate()+glm::vec3(0,0,12));
    e->actualizar(*jugador,escena->getJugador(),escena->getTerreno(),*escena->getLoadedModels(),.05f);
    glm::vec3 avance=*e->getNextTranslate()-*e->getTranslate();
    prueba(std::abs(glm::length(glm::vec2(avance.x,avance.z))-.21f)<.005f,"zombis avanzan a cuatro punto dos unidades por segundo");
    reiniciar();
    for(const Recolectable& item:escena->getRecogibles()) if(item.getTipo()==Recurso::Knuckles) {
        Recolectable& k=const_cast<Recolectable&>(item);
        k.recoger(inv);ir(glm::vec3(5,0,-5));k.actualizar(26,inv,jugador);
        prueba(k.getModelo()->getActive(),"Knuckles reaparece aun cuando ya se posee");
        k.recoger(inv);ir(*k.getModelo()->getTranslate());k.actualizar(26,inv,jugador);
        prueba(!k.getModelo()->getActive(),"Knuckles no reaparece encima del jugador");
        ir(*k.getModelo()->getTranslate()+glm::vec3(0,0,-3));k.actualizar(.1f,inv,jugador);
        prueba(k.getModelo()->getActive()&&inv.cantidad(Recurso::Knuckles)==1,"reaparicion conserva una sola arma en inventario");
    }
    reiniciar();int arboles=0;bool troncosFinos=true,baja=false;
    for(Model* m:*escena->getLoadedModels()) {
        if(m->name=="Mojo_Cueva") baja=std::abs(m->getTranslate()->y-(escena->getTerreno()->Superficie(Mapa::Cueva.x,Mapa::Cueva.y)-.7f))<.01f;
        if(m->name!="Bosque_Arbol"&&m->name!="Mojo_Arbol") continue;
        ++arboles;Model* caja=static_cast<Model*>(m->getModelAttributes()->at(0).hitbox);
        glm::vec3 minimo(1e6f),maximo(-1e6f);
        for(const Vertex& v:caja->meshes[0]->vertices) {
            glm::vec3 mundo=glm::vec3(caja->makeTransScale(glm::mat4(1))*glm::vec4(v.Position,1));
            minimo=glm::min(minimo,mundo);maximo=glm::max(maximo,mundo);
        }
        troncosFinos &= maximo.x-minimo.x<.61f&&maximo.z-minimo.z<.61f;
    }
    prueba(arboles>=25&&troncosFinos,"bosque con veinticinco arboles y colision solo en troncos");
    prueba(baja,"cueva hundida siete decimas en el terreno");
    prueba(partida.getCajas().size()==18,"dieciocho cajas disponibles en el mapa y torretas");
    const CajaLoot& frecuente=partida.getCajas()[0];ir(frecuente.lugar+glm::vec3(0,0,-2.8f));
    partida.golpear(25,10);prueba(frecuente.espera<=12,"cajas del mapa reaparecen en doce segundos");
    reiniciar();const Defensa& p=partida.getDefensas()[0];
    inv.agregar(Recurso::Madera,5);ir(*p.modelo->getTranslate());partida.interactuar();
    prueba(!p.construida&&inv.cantidad(Recurso::Madera)==5,"picos no se construyen dentro del jugador");
    ir(*p.modelo->getTranslate()+glm::vec3(0,0,-1.1f));partida.interactuar();
    prueba(p.construida&&inv.cantidad(Recurso::Madera)==0,"picos se construyen fuera del cuerpo sin bloquear el espacio entre apoyos");
    reiniciar();
    // Capturas del render real del ritual y lluvia.
    ir(glm::vec3(Mapa::Cueva.x-5.5f,0,Mapa::Cueva.y));
    jugador->setRotY(90);jugador->setNextRotY(90);jugador->cameraDetails->setPitch(25);
    capturar("cueva_knuckles.png");
    KEYS[input.E]=true;escena->update();KEYS[input.E]=false;escena->update();
    prueba(inv.cantidad(Recurso::Knuckles)==1,"recoger Knuckles dentro de la cueva ampliada con E");
    reiniciar();
    ir(centro+glm::vec3(0,0,-18));jugador->cameraDetails->setPitch(25);
    capturar("ritual_agua.png");
    partida.getClima().reiniciar(60);partida.actualizar(.1f);capturar("ritual_lluvia.png");
    for(int i=0;i<6;++i) partida.otorgar(Recurso::Hueso);
    ir(centro);for(int i=0;i<6;++i) partida.interactuar();
    ir(centro+glm::vec3(0,0,-18));capturar("ritual_esqueleto.png");
    reiniciar();jugador->cameraDetails->setPitch(20);
    capturar("mano_negan_puno.png");
    inv.agregar(Recurso::Knuckles);capturar("mano_negan_knuckles.png");
    inv.agregar(Recurso::Bate);capturar("mano_negan_bate.png");
    escena->getMano()->golpear();escena->getMano()->actualizar(.18f,false);capturar("mano_negan_golpe.png");
    reiniciar();gameTime.deltaTime=tiempo;
    reiniciar();
    for(int i=0;i<60;++i) partida.actualizar(1.0f/60);
    const float giro60=partida.getCajas()[0].modelo->getRotY();
    reiniciar();for(int i=0;i<30;++i) partida.actualizar(1.0f/30);
    const float giro30=partida.getCajas()[0].modelo->getRotY();
    prueba(std::abs(giro60-45)<.01f&&std::abs(giro60-giro30)<.01f,"cajas giran cuarenta y cinco grados por segundo a distintos FPS");
    Model* cajaColision=static_cast<Model*>(partida.getCajas()[0].modelo->getModelAttributes()->at(0).hitbox);
    prueba(cajaColision&&std::abs(cajaColision->getRotY())<.01f,"giro visual conserva colision estable");
    reiniciar();
    bool mayusculas=true;
    for(Texto* texto:*escena->getLoadedText()) for(const wchar_t* c=texto->getTexto();*c;++c)
        if(*c>=L'a'&&*c<=L'z') mayusculas=false;
    prueba(mayusculas,"todos los textos de pantalla se convierten a mayusculas");
    double salto=0;
    { GameActions acciones;acciones.jump=&salto;KEYS[input.Space]=true;KeysEvents(&acciones);KEYS[input.Space]=false; }
    prueba(salto==20,"salto original de la plantilla con espacio conservado");
    log<<(falla?"FAIL":"PASS")<<" TOTAL correctas="<<pasa<<" fallas="<<falla<<std::endl;
}
