#include "Scenario.h"
#include "Juego/Partida.h"
#include "Juego/Mapa.h"
#include <cmath>
#include "Juego/Estructura.h"
#include "Juego/Combate.h"
#include "InputDevices/KeyboardInput.h"
#ifdef __linux__ 
#define ZeroMemory(x,y) memset(x,0,y)
#define wcscpy_s(x,y,z) wcscpy(x,z)
#define wcscat_s(x,y,z) wcscat(x,z)
#endif

Scenario::Scenario(Camera *cam) {
    glm::vec3 translate;
	glm::vec3 scale;
    Model* model = new Model("models/Cube/Cube.obj", cam);
	translate = glm::vec3(0.0f, 0.0f, 3.0f);
	scale = glm::vec3(0.25f, 0.25f, 0.25f);	// it's a bit too big for our scene, so scale it down
	model->setScale(&scale);
	model->setTranslate(&translate);
	model->setNextTranslate(&translate);
	InitGraph(model);
}
Scenario::Scenario(Model *camIni) {
    InitGraph(camIni);
}
void Scenario::InitGraph(Model *main) {
    angulo = 0;
    camara = main;
    sky = new SkyDome(32, 32, 20, (WCHAR*)L"skydome/cielo_atardecer.jpg", main->cameraDetails);
    terreno = new Terreno((WCHAR*)L"skydome/terreno_estructuras.png", (WCHAR*)L"skydome/grass1.jpg", 400, 400, main->cameraDetails);
    water = nullptr; // El agua del ritual pertenece a Partida.
    ourModel.emplace_back(main);

    cargarModelosMojo();
    inicializarEnemigos();
    textoVida = new Texto((WCHAR*)L"Vida: 100", 0.30f, 0, 0, 80, 0, camara->cameraDetails);
    textoVida->name = "VidaJugador";
    ourText.push_back(textoVida);
    actualizarTextoVida();
    mano = new ManoPrimeraPersona(camara->cameraDetails);
    inicializarRecoleccion();
    textoInventario = new Texto((WCHAR*)L"Inventario", .22f, 0, 0, 120, 0, camara->cameraDetails);
    textoInteraccion = new Texto((WCHAR*)L" ", .25f, 0, 0, 155, 0, camara->cameraDetails);
    ourText.push_back(textoInventario); ourText.push_back(textoInteraccion);
    partida = new Partida(*this);
    textoObjetivo = new Texto((WCHAR*)L" ",.18f,0,0,190,0,camara->cameraDetails);
    ourText.push_back(textoObjetivo);
    actualizarTextoInventario();
    // Los ejemplos de peces/bailarines/billboards estan en el respaldo.
    // Cielo de atardecer y textura de pasto; el primer argumento del terreno controla el relieve.
}

void Scenario::cargarModelosMojo() {
    struct RecursoMojo {
        const char* archivo;
        const char* nombre;
        int casilla; // Conserva el lugar original aunque se retiren otros modelos.
    };
    const RecursoMojo recursos[] = {
        {"arbol_low_poly_mi_primer_blender.glb", "Arbol", 1},
        {"knuckle_dusters.glb", "Manoplas", 4},
        {"knuckles.glb", "Knuckles", 5},
        {"lamppost_-_poste_de_luz.glb", "Poste de luz", 6},
        {"portal_turret.glb", "Torreta", 9},
        {"question_block_mario_bros.glb", "Caja de recursos", 10},
        {"cueva.glb", "Cueva", 14},
        {"dragon_parte_01.glb", "Dragon: parte 1", 16},
        {"dragon_parte_02.glb", "Dragon: parte 2", 17},
        {"dragon_parte_03.glb", "Dragon: parte 3", 18},
        {"dragon_parte_04.glb", "Dragon: parte 4", 19},
        {"dragon_parte_05.glb", "Dragon: parte 5", 20},
        {"dragon_parte_06.glb", "Dragon: parte 6", 21},
        {"dojohaus.glb", "Casa Dojo Haus", 22},
        {"dragon_boss.glb", "Dragon completo - jefe final", 23},
    };
    const int columnas = 4;
    const float separacionX = 36.0f;
    const float separacionZ = 28.0f;
    const int total = static_cast<int>(sizeof(recursos) / sizeof(recursos[0]));
    int cargados = 0;
    std::ofstream registro("mojo_carga.log", std::ios::trunc);
    for (int i = 0; i < total; ++i) {
        const RecursoMojo& recurso = recursos[i];
        const std::string ruta = std::string("models/mojo/") + recurso.archivo;
        try {
            const bool esCasa = std::string(recurso.archivo) == "dojohaus.glb";
            const bool esCueva = std::string(recurso.archivo) == "cueva.glb";
            Model* modelo;
            if (esCasa || esCueva)
                modelo = new Estructura(ruta, camara->cameraDetails);
            else
                modelo = new Model(ruta, camara->cameraDetails);
            modelo->name = std::string("Mojo_") + recurso.nombre;
            if (std::string(recurso.archivo) == "cueva.glb" || std::string(recurso.archivo) == "roca.glb") {
                // El GLB si conserva el cafe de Blender. Este shader sencillo necesita
                // ese color tambien en la luz ambiental, sin el brillo blanco por defecto.
                // Se convierte el factor lineal original a sRGB para esta salida sin gamma.
                const glm::vec3 cafe(0.27919112f, 0.18994166f, 0.15583851f);
                for (Mesh* malla : modelo->meshes) {
                    if (malla->materials.empty())
                        malla->materials.emplace_back(Material{});
                    for (Material& material : malla->materials) {
                        material.hasAmbient = material.hasDiffuse = material.hasSpecular = material.hasShininess = true;
                        material.Ambient = cafe;
                        material.Diffuse = cafe;
                        material.Specular = glm::vec3(0.01f);
                        material.Shininess = 32.0f;
                    }
                }
                registro << "MATERIAL_CAFE " << recurso.archivo << " | rgb="
                         << cafe.r << "," << cafe.g << "," << cafe.b << std::endl;
            }
            // Los GLB de exposicion ya tienen el tamano ajustado y el origen en la base.
            float x = -54.0f + (recurso.casilla % columnas) * separacionX;
            float z = 30.0f + (recurso.casilla / columnas) * separacionZ;
            if (std::string(recurso.archivo).find("dragon_parte_") == 0) {
                // Las seis piezas comparten escala, origen y altura para formar el esqueleto.
                // Son objetos independientes para poder recolectarlos en una etapa posterior.
                x = -43.0f;
                z = 145.0f;
            } else if (std::string(recurso.archivo) == "dragon_boss.glb") {
                // Modelo completo de referencia, separado del grupo de piezas.
                x = -8.0f;
                z = 145.0f;
            }
            if (esCasa) { x=Mapa::Casa.x;z=Mapa::Casa.y; }
            if (esCueva) { x=Mapa::Cueva.x;z=Mapa::Cueva.y; }
            float altura = terreno->Superficie(x, z) + 0.1f;
            if (esCasa)
                altura = terreno->Superficie(x, z) - 0.172013f; // Piso de la casa al ras del terreno.
            else if (esCueva)
                altura = terreno->Superficie(x, z)-Mapa::HundimientoCueva;
            glm::vec3 posicion(x, altura, z);
            glm::vec3 escala(esCueva?Mapa::EscalaCueva:1.0f);
            modelo->setScale(&escala);
            modelo->setTranslate(&posicion);
            modelo->setNextTranslate(&posicion);
            modelo->setRotY(0.0f);
            modelo->setNextRotY(0.0f);
            // Evita que la logica de ejemplo los elimine al saltar encima.
            modelo->walkeable = false;
            ourModel.emplace_back(modelo);
            if (esCasa || esCueva) {
                Estructura* estructura = static_cast<Estructura*>(modelo);
                const std::string archivoCajas = esCasa ? "models/mojo/casa_colisiones.txt" : "models/mojo/cueva_colisiones.txt";
                const int cajas = estructura->crearColisiones(archivoCajas, ourModel);
                registro << "COLISIONES " << recurso.archivo << " | cajas=" << cajas << std::endl;
            }
            ++cargados;
            registro << "CARGADO " << recurso.archivo << " | x=" << x << " z=" << z << std::endl;
        } catch (...) {
            registro << "ERROR: no se pudo cargar " << ruta << std::endl;
        }
    }
    const std::string resumen = "Modelos Mojo: " + std::to_string(cargados) + "/" + std::to_string(total);
    registro << resumen << std::endl;

}

// PASO 1: crear los enemigos una sola vez al cargar el escenario.
void Scenario::inicializarEnemigos() {
    std::ofstream registro("enemigos.log", std::ios::trunc);
    std::ofstream rendimiento("rendimiento_enemigos.log", std::ios::trunc);

    // X y Z de cada zombi. Cambia estos numeros para elegir donde aparecen.
    const glm::vec2 posiciones[] = {
        Mapa::InicioZombi(0),
        Mapa::InicioZombi(1)
    };
    for (int i = 0; i < 6; ++i) {
        const float x = posiciones[i % 2].x;
        const float z = posiciones[i % 2].y;
        glm::vec3 posicion(x, terreno->Superficie(x, z), z);
        try {
            Enemigo* zombi = new Enemigo(camara->cameraDetails, posicion, "Zombi_" + std::to_string(i + 1));
            if (i>=2) { zombi->recibirGolpe(100);zombi->setActive(false); }
            enemigos.push_back(zombi);
            ourModel.push_back(zombi); // La plantilla lo dibuja y revisa sus colisiones.
            registro << "CREADO " << zombi->name << " | x=" << x << " z=" << z << std::endl;
        } catch (...) {
            registro << "ERROR al crear Zombi_" << i + 1 << std::endl;
        }
    }
    registro << "Enemigos: " << enemigos.size() << "/6" << std::endl;
}

// PASO 2: se ejecuta cada cuadro, despues del teclado y antes de dibujar.
int Scenario::update() {
    const float segundos = glm::clamp(static_cast<float>(gameTime.deltaTime / 1000.0), 0.0f, 0.05f);
    jugador.actualizar(segundos);
    if (KEYS[input.R] && !rAnterior) reiniciarCombate();
    if (KEYS[input.One]) equiparArma(Arma::Puno);
    if (KEYS[input.Two]) equiparArma(Arma::Bate);
    if (KEYS[input.Three]) equiparArma(Arma::Knuckles);
    if (KEYS[input.E] && !eAnterior && jugador.estaVivo() && !mano->estaGolpeando()) {
        if (!partida || !partida->interactuar()) recogerCercano();
    }
    if ((KEYS[input.F] && !fAnterior) || cDelta.getLbtn()) intentarGolpe();
    fAnterior = KEYS[input.F]; rAnterior = KEYS[input.R]; eAnterior = KEYS[input.E];
    // El balanceo depende del desplazamiento real, no de mantener W contra una pared.
    const glm::vec3 anterior = *camara->getTranslate();
    const int resultado = Scene::update();
    const glm::vec3 cambio = *camara->getTranslate() - anterior;
    const bool caminando = jugador.estaVivo() && glm::length(glm::vec2(cambio.x, cambio.z)) > .0001f;
    if (mano && mano->actualizar(segundos, caminando) && jugador.estaVivo()) aplicarGolpe();
    if (!partida || !partida->victoria()) {
        for (Enemigo* enemigo : enemigos) enemigo->actualizar(*camara, jugador, terreno, ourModel, segundos);
    }
    for (Recolectable& objeto:recogibles) objeto.actualizar(segundos,jugador.getInventario(),camara);
    if (partida) partida->actualizar(segundos);
    if (!jugador.estaVivo() && mano) { mano->reiniciar(); danioPendiente = 0; }
    actualizarTextoVida();
    actualizarTextoInventario();
    return resultado;
}

bool Scenario::intentarGolpe() {
    if (!mano || mano->estaGolpeando() || !jugador.intentarGolpe()) return false;
    danioPendiente = jugador.getInventario().getDanio();
    mano->golpear();
    return true;
}

bool Scenario::aplicarGolpe() {
    const int danio = danioPendiente;
    danioPendiente = 0; // El contacto nunca se procesa dos veces.
    if (danio <= 0) return false;
    Enemigo* objetivo = nullptr;
    float distanciaMenor = 3.2f;
    const float angulo = glm::radians(camara->getRotY());
    const glm::vec3 frente(std::sin(angulo), 0, std::cos(angulo));
    for (Enemigo* enemigo : enemigos) {
        if (!enemigo->estaVivo()) continue;
        glm::vec3 direccion = *enemigo->getTranslate() - *camara->getTranslate();
        if (std::abs(direccion.y) >= 3.0f) continue;
        direccion.y = 0;
        const float distancia = glm::length(direccion);
        if (distancia >= distanciaMenor) continue;
        if (distancia > 0.01f && glm::dot(frente, direccion / distancia) < 0.5f) continue;
        if (hayObstaculoEntre(*camara, *enemigo, ourModel)) continue;
        objetivo = enemigo;
        distanciaMenor = distancia;
    }
    if (partida && partida->golpear(danio, distanciaMenor)) return true;
    if (!objetivo) return false; // Golpe al aire: tambien consume su espera.
    objetivo->recibirGolpe(danio);
    return true;
}

void Scenario::reiniciarCombate() {
    jugador.reiniciar();
    danioPendiente = 0;
    if (mano) mano->reiniciar();
    for (Recolectable& objeto : recogibles) objeto.reiniciar();
    glm::vec3 inicio(5, terreno->Superficie(5, -5), -5), cero(0);
    camara->setTranslate(&inicio); camara->setNextTranslate(&inicio);
    camara->setVelocity(&cero);
    camara->setRotY(0); camara->setNextRotY(0);
    for (size_t i=0;i<enemigos.size();++i) {
        if (i<2) {
            const glm::vec2 p=Mapa::InicioZombi(static_cast<int>(i));
            enemigos[i]->aparecer(glm::vec3(p.x,terreno->Superficie(p.x,p.y),p.y));
        } else enemigos[i]->reiniciar();
        if (i>=2) { enemigos[i]->recibirGolpe(100);enemigos[i]->setActive(false); }
    }
    if (partida) partida->reiniciar();
    actualizarTextoVida();
    actualizarTextoInventario();
}

void Scenario::actualizarTextoVida() {
    if (!textoVida || vidaMostrada == jugador.getVida()) return;
    vidaMostrada = jugador.getVida();
    std::wstring texto = L"Vida: " + std::to_wstring(vidaMostrada);
    if (!jugador.estaVivo()) texto += L" | Has muerto. R: reiniciar";
    textoVida->initTexto(texto);
}



void Scenario::inicializarRecoleccion() {
    // Los materiales y el bate se obtienen en las cajas. Knuckles es exclusivo de la cueva.
    for (Model* modelo:ourModel) if (modelo->name=="Mojo_Knuckles") {
        recogibles.emplace_back(modelo,Recurso::Knuckles,L"Knuckles");
        const glm::vec2 lugar=Mapa::PosicionKnuckles();glm::vec3 escala(.22f);
        modelo->setScale(&escala);
        glm::vec3 posicion(lugar.x,terreno->Superficie(lugar.x,lugar.y)+.1f,lugar.y);
        modelo->setTranslate(&posicion);modelo->setNextTranslate(&posicion);
    }
}

Recolectable* Scenario::buscarRecogible() {
    if (!jugador.estaVivo()) return nullptr;
    Recolectable* mejor = nullptr;
    float distanciaMenor = 4.0f;
    std::vector<Model*> obstaculos;
    for (Model* modelo : ourModel) {
        bool esRecogible = false;
        for (const Recolectable& objeto : recogibles) if (objeto.getModelo() == modelo) esRecogible = true;
        if (!esRecogible) obstaculos.push_back(modelo);
    }
    const glm::vec3 pecho = *camara->getTranslate() + glm::vec3(0, 2, 0);
    const float giro = glm::radians(camara->getRotY());
    const glm::vec3 frente(std::sin(giro), 0, std::cos(giro));
    for (Recolectable& objeto : recogibles) {
        Model* modelo = objeto.getModelo();
        if (!modelo->getActive()) continue;
        const glm::vec3 punto = objeto.puntoCercano(pecho);
        glm::vec3 direccion = punto - pecho;
        if (std::abs(direccion.y) > 5) continue;
        direccion.y = 0;
        const float distancia = glm::length(direccion);
        if (distancia >= distanciaMenor) continue;
        if (distancia > .01f && glm::dot(frente, direccion / distancia) < .25f) continue;
        if (hayObstaculoEntrePuntos(pecho, punto, camara, modelo, obstaculos)) continue;
        mejor = &objeto; distanciaMenor = distancia;
    }
    return mejor;
}

bool Scenario::recogerCercano() {
    if (!mano || mano->estaGolpeando()) return false;
    Recolectable* objeto = buscarRecogible();
    if (!objeto) return false;
    const bool recogido = objeto->recoger(jugador.getInventario());
    if (recogido && objeto->getTipo()==Recurso::Comida) {
        jugador.curar(5);
        jugador.getInventario().gastar(Recurso::Comida,1);
        actualizarTextoVida();
    }
    actualizarTextoInventario();
    return recogido;
}

bool Scenario::equiparArma(Arma arma) {
    if (!jugador.estaVivo() || (mano && mano->estaGolpeando())) return false;
    return jugador.getInventario().equipar(arma);
}

void Scenario::actualizarTextoInventario() {
    if (!textoInventario || !textoInteraccion) return;
    Inventario& inventario = jugador.getInventario();
    std::wstring texto = L"Madera: " + std::to_wstring(inventario.cantidad(Recurso::Madera));
    texto += L"   Metal: " + std::to_wstring(inventario.cantidad(Recurso::Metal));
    if (texto != inventarioMostrado) { textoInventario->initTexto(texto); inventarioMostrado = texto; }
    Recolectable* objeto = buscarRecogible();
    std::wstring ayuda = objeto ? L"E: recoger " + std::wstring(objeto->getNombre()) : L" ";
    if (partida) {
        const std::wstring especial=partida->ayuda();
        if (!especial.empty()) ayuda=especial;
        std::wstring objetivo=partida->objetivo();
        if (partida->huesosColocados()<6) objetivo+=L" | Huesos: "+std::to_wstring(inventario.cantidad(Recurso::Hueso));
        if (textoObjetivo && objetivo!=objetivoMostrado) { textoObjetivo->initTexto(objetivo);objetivoMostrado=objetivo; }
    }
    if (ayuda != interaccionMostrada) { textoInteraccion->initTexto(ayuda); interaccionMostrada = ayuda; }
}


void Scenario::inicializaBillboards() {
	float ye = terreno->Superficie(0, 0) + 3;
	Billboard *arbol = new Billboard((WCHAR*)L"billboards/Arbol.png", 6, 6, 0, ye, 0, camara->cameraDetails);
	billBoard.emplace_back(arbol);
	ModelAttributes mAttr;
	glm::vec3 pos(5, ye, 0);
	mAttr.setTranslate(&pos);
	arbol->getModelAttributes()->push_back(mAttr);
	pos = glm::vec3(10, ye, 0);
	mAttr.setTranslate(&pos);
	arbol->getModelAttributes()->push_back(mAttr);
	pos = glm::vec3(-10, ye, 0);
	mAttr.setTranslate(&pos);
	arbol->getModelAttributes()->push_back(mAttr);

	ye = terreno->Superficie(-9, -15) + 4;
	billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/Arbol3.png", 8, 8, -9, ye, -15, camara->cameraDetails));

	BillboardAnimation *billBoardAnimated = new BillboardAnimation();
	ye = terreno->Superficie(5, -5) + 3;
	for (int frameArbol = 1; frameArbol < 4; frameArbol++){
		wchar_t textura[50] = {L"billboards/Arbol"};
		if (frameArbol != 1){
			wchar_t convert[25];
			swprintf(convert, 25, L"%d", frameArbol);
			wcscat_s(textura, 50, convert);
		}
		wcscat_s(textura, 50, L".png");
		billBoardAnimated->pushFrame(new Billboard((WCHAR*)textura, 6, 6, 5, ye, -5, camara->cameraDetails));		
	}
	billBoardAnim.emplace_back(billBoardAnimated);

	// =========================================================================
	// EJEMPLO CON spritesec: Animacion con multiples texturas manuales
	// =========================================================================
	// Ejemplo 1: Pasando directamente la lista de texturas en el constructor
	ye = terreno->Superficie(15, -10) + 4;
	spritesec* spriteSecArbol = new spritesec({
		(const wchar_t*)L"billboards/Moniyo/0001.png",
	

	}, 8, 8, 15, ye, -10, camara->cameraDetails);
	spriteSec.emplace_back(spriteSecArbol);
}

	//el metodo render toma el dispositivo sobre el cual va a dibujar
	//y hace su tarea ya conocida
Scene* Scenario::Render() {
	clearScreen();

	if (this->animacion > 1) { // Timer se ejecuta cada 1000/30 = 33.333 ms
		for (BillboardAnimation *b : billBoardAnim){
			b->nextAnimation();
		}
		// Avanzamos el frame en cada objeto spritesec
		for (spritesec *s : spriteSec){
			s->siguienteFrame();
		}
		this->animacion = 0;
	} else {
		animacion = animacion + (1 * gameTime.deltaTime/100);
	}

	// Dibujamos el cielo
	sky->Draw();
	// Ahora el terreno
	terreno->Draw();
	// El canal y la lluvia se dibujan despues de los modelos.
	// Dibujamos cada billboard que este cargado en el arreglo de billboards.
	for (int i = 0; i < billBoard.size(); i++)
		billBoard[i]->Draw();
	for (int i = 0; i < billBoardAnim.size(); i++)
		billBoardAnim[i]->Draw();
	for (int i = 0; i < billBoard2D.size(); i++)
		billBoard2D[i]->Draw();
	// Dibujamos cada spritesec que este cargado
	for (size_t i = 0; i < spriteSec.size(); i++)
		spriteSec[i]->Draw();
	// Dibujamos cada modelo que este cargado en nuestro arreglo de modelos
	for (int i = 0; i < ourModel.size(); i++) {
        // En esta plantilla false significa primera persona: no dibujar la cabeza delante de la camara.
        // Solo se omite el dibujo; el jugador conserva sus controles y colisiones.
        if (ourModel[i] == camara && !camara->cameraDetails->getFirstPerson())
            continue;
		ourModel[i]->Draw();
	}
    if (partida) partida->dibujar();
    if (mano && jugador.estaVivo()) mano->dibujar(jugador.getInventario().getArma());
	for (int i = 0; i < ourText.size(); i++) {
		ourText[i]->Draw();
	}
		// Le decimos a winapi que haga el update en la ventana
	return this;
}
	
std::vector<Model*> *Scenario::getLoadedModels() {
	return &ourModel;
}
std::vector<Billboard*> *Scenario::getLoadedBillboards() {
	return &billBoard;
}
std::vector<Billboard2D*> *Scenario::getLoadedBillboards2D(){
	return &billBoard2D;
}
std::vector<spritesec*> *Scenario::getLoadedSpriteSec(){
	return &spriteSec;
}
std::vector<Texto*> *Scenario::getLoadedText(){
	return &ourText;
}
std::vector<BillboardAnimation*> *Scenario::getLoadedBillboardsAnimation(){
	return &billBoardAnim;
}

Model* Scenario::getMainModel() {
	return this->camara;
}
void Scenario::setMainModel(Model* mainModel){
	this->camara = mainModel;
}
float Scenario::getAngulo() {
	return this->angulo;
}
void Scenario::setAngulo(float angulo) {
	this->angulo = angulo;
}
SkyDome* Scenario::getSky() {
	return sky;
}
Terreno* Scenario::getTerreno() {
	return terreno;
}
Model* Scenario::getEsfera() {
	return this->esfera;
}

Scenario::~Scenario() {
    delete partida;partida=nullptr;
    delete mano; mano = nullptr;
    enemigos.clear(); // No hacemos delete aqui: ya se hace una vez en ourModel.
	if (this->sky != NULL) {
		delete this->sky;
		this->sky = NULL;
	}
	if (this->terreno != NULL) {
		delete this->terreno;
		this->terreno = NULL;
	}
	if (this->water != NULL) {
		delete this->water;
		this->water = NULL;
	}
	if (billBoard.size() > 0)
		for (int i = 0; i < billBoard.size(); i++)
			delete billBoard[i];
	this->billBoard.clear();
	if (billBoardAnim.size() > 0)
		for (int i = 0; i < billBoardAnim.size(); i++)
			delete billBoardAnim[i];
	this->billBoardAnim.clear();
	if (billBoard2D.size() > 0)
		for (int i = 0; i < billBoard2D.size(); i++)
			delete billBoard2D[i];
	this->billBoard2D.clear();
	if (spriteSec.size() > 0)
		for (size_t i = 0; i < spriteSec.size(); i++)
			delete spriteSec[i];
	this->spriteSec.clear();
	if (ourText.size() > 0)
		for (int i = 0; i < ourText.size(); i++)
			if (!(ourText[i]->name.compare("FPSCounter") == 0 || ourText[i]->name.compare("Coordenadas") == 0))
				delete ourText[i];
	this->ourText.clear();
	if (ourModel.size() > 0)
		for (int i = 0; i < ourModel.size(); i++)
			if (ourModel[i] != camara)
			delete ourModel[i];
	this->ourModel.clear();
}
