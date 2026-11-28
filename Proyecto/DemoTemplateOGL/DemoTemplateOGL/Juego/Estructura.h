#pragma once
#include "../Base/model.h"

// La estructura visible es un modelo; sus paredes usan cajas de colision separadas.
class Estructura : public Model {
public:
    Estructura(const std::string& archivo, Camera* camara);
    int crearColisiones(const std::string& archivoCajas, std::vector<Model*>& modelos);
};
