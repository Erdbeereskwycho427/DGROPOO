#pragma once
#include "../Base/model.h"

// Un segmento a la altura del pecho evita golpear a traves de una pared.
bool hayObstaculoEntre(Model& origen, Model& destino, const std::vector<Model*>& modelos);

bool hayObstaculoEntrePuntos(glm::vec3 inicio, glm::vec3 fin, Model* origen, Model* destino, const std::vector<Model*>& modelos);
