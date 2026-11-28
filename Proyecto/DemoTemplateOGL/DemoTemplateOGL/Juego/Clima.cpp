#include "Clima.h"
#include <cmath>

Lluvia::Lluvia(Camera* camara) {
    cameraDetails = camara;
    std::vector<Vertex> vertices(1500);
    std::vector<unsigned int> indices;
    std::vector<Texture> texturas;
    meshes.push_back(Mesh::createMesh(vertices, indices, texturas, GL_DYNAMIC_DRAW, GL_DYNAMIC_DRAW, GL_LINES));
    gpuDemo = Shader::createShader("shaders/lluvia.vs", "shaders/lluvia.fs");
}

void Lluvia::actualizar(float segundos, glm::vec3 centro) {
    tiempo += segundos;
    auto& gotas = meshes[0]->vertices;
    for (int i = 0; i < 750; ++i) {
        const float x = std::fmod(i * 7.173f, 38.0f) - 19;
        const float z = std::fmod(i * 11.331f, 38.0f) - 19;
        const float y = 17 - std::fmod(i * .817f + tiempo * (12 + i % 6), 19.0f);
        gotas[i * 2].Position = centro + glm::vec3(x, y, z);
        gotas[i * 2 + 1].Position = gotas[i * 2].Position + glm::vec3(-.05f, -.55f, 0);
    }
}

void Lluvia::Draw() {
    const bool mezcla = glIsEnabled(GL_BLEND) != 0;
    GLint origen, destino; glGetIntegerv(GL_BLEND_SRC_RGB, &origen);glGetIntegerv(GL_BLEND_DST_RGB, &destino);
    GLboolean escritura;glGetBooleanv(GL_DEPTH_WRITEMASK, &escritura);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
    gpuDemo->use();
    gpuDemo->setMat4("view", cameraDetails->getView());
    gpuDemo->setMat4("projection", cameraDetails->getProjection());
    gpuDemo->setVec3("color", glm::vec3(.65f, .78f, 1));
    Model::Draw(*gpuDemo, 0);
    gpuDemo->desuse();
    glDepthMask(escritura);glBlendFunc(origen, destino);
    if (mezcla) glEnable(GL_BLEND);else glDisable(GL_BLEND);
}
