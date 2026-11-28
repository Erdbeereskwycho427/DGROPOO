#include "Combate.h"
#include <algorithm>
#include <cmath>
#include <cfloat>

bool hayObstaculoEntre(Model& origen, Model& destino, const std::vector<Model*>& modelos) {
    const glm::vec3 inicio = *origen.getTranslate() + glm::vec3(0, 2.0f, 0);
    const glm::vec3 fin = *destino.getTranslate() + glm::vec3(0, 2.0f, 0);
    return hayObstaculoEntrePuntos(inicio, fin, &origen, &destino, modelos);
}

bool hayObstaculoEntrePuntos(glm::vec3 inicio, glm::vec3 fin, Model* origen, Model* destino, const std::vector<Model*>& modelos) {
    for (Model* modelo : modelos) {
        if (modelo == origen || modelo == destino || modelo->walkeable) continue;
        for (int i = 0; i < modelo->getModelAttributes()->size(); ++i) {
            const ModelAttributes& datos = modelo->getModelAttributes()->at(i);
            Model* caja = static_cast<Model*>(datos.hitbox);
            if (!datos.active || !caja || caja->meshes.empty()) continue;
            glm::vec3 minimo(FLT_MAX), maximo(-FLT_MAX);
            for (const Vertex& vertice : caja->meshes[0]->vertices) {
                minimo = glm::min(minimo, vertice.Position);
                maximo = glm::max(maximo, vertice.Position);
            }
            const glm::mat4 inversa = glm::inverse(modelo->makeTransScale(glm::mat4(1), i));
            const glm::vec3 punto = glm::vec3(inversa * glm::vec4(inicio, 1));
            const glm::vec3 segmento = glm::vec3(inversa * glm::vec4(fin - inicio, 0));
            float entrada = 0.0f, salida = 1.0f;
            bool cruza = true;
            for (int eje = 0; eje < 3 && cruza; ++eje) {
                if (std::abs(segmento[eje]) < 0.00001f) {
                    if (punto[eje] < minimo[eje] || punto[eje] > maximo[eje]) cruza = false;
                } else {
                    float a = (minimo[eje] - punto[eje]) / segmento[eje];
                    float b = (maximo[eje] - punto[eje]) / segmento[eje];
                    if (a > b) std::swap(a, b);
                    entrada = (std::max)(entrada, a);
                    salida = (std::min)(salida, b);
                    if (entrada > salida) cruza = false;
                }
            }
            if (cruza) return true;
        }
    }
    return false;
}
