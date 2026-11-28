#include "Estructura.h"
#include "../CollitionBox.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

// Una caja invisible y estatica. Con C se puede mostrar su contorno para revisarla.
class CajaEstructura : public CollitionBox {
public:
    CajaEstructura(glm::vec3 centro, glm::vec3 mitad, Camera* camara, bool piso)
        : CollitionBox(centro, mitad, camara) {
        setNextTranslate(getTranslate());
        walkeable = piso; // Un piso permite apoyarse; una pared detiene el paso.
    }

    void Draw() override {
        if (showHitbox)
            Model::Draw();
    }
};

Estructura::Estructura(const std::string& archivo, Camera* camara)
    : Model(archivo, camara) {
    // La caja general llenaba toda la casa/cueva, incluso su interior vacio.
    ModelAttributes& datos = getModelAttributes()->at(0);
    delete static_cast<Model*>(datos.hitbox);
    datos.hitbox = nullptr;
}

int Estructura::crearColisiones(const std::string& archivoCajas, std::vector<Model*>& modelos) {
    std::ifstream archivo(archivoCajas);
    if (!archivo)
        throw std::runtime_error("No se encontro el archivo de colisiones: " + archivoCajas);

    int cantidad = 0;
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::istringstream valores(linea);
        std::string tipo;
        glm::vec3 centro, mitad;
        if (!(valores >> tipo >> centro.x >> centro.y >> centro.z >> mitad.x >> mitad.y >> mitad.z))
            continue;

        // El archivo contiene posiciones locales; sumamos la posicion del edificio.
        centro *= *getScale();
        mitad *= glm::abs(*getScale());
        centro += *getTranslate();
        CajaEstructura* caja = new CajaEstructura(centro, mitad, cameraDetails, tipo == "piso");
        caja->name = name + "_colision_" + std::to_string(cantidad);
        modelos.push_back(caja); // La lista general se encarga de eliminarlas una sola vez.
        ++cantidad;
    }
    return cantidad;
}
