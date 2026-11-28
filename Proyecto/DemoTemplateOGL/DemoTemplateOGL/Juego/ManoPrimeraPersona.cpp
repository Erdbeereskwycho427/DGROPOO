#include "ManoPrimeraPersona.h"
#include <cmath>

ManoPrimeraPersona::ManoPrimeraPersona(Camera* camara) : camara(camara) {
    shader = Shader::createShader("shaders/models/1.model_material_loading.vs", "shaders/models/1.model_material_loading.fs");
    brazo = new Model("models/mojo/mano_negan.glb", camara);
    knuckles = new Model("models/mojo/knuckles.glb", camara);
    bate = new Model("models/mojo/nail_bat_--_nailed_nightmare.glb", camara);
}

void ManoPrimeraPersona::golpear() { tiempoGolpe = 0; }
void ManoPrimeraPersona::reiniciar() { tiempoGolpe = duracionGolpe; paso = balanceo = 0; }

bool ManoPrimeraPersona::actualizar(float segundos, bool caminando) {
    const float anterior = tiempoGolpe;
    tiempoGolpe = (std::min)(duracionGolpe, tiempoGolpe + segundos);
    if (caminando) paso += segundos * 10;
    const float objetivo = caminando ? 1.0f : 0.0f;
    balanceo += (objetivo - balanceo) * (std::min)(1.0f, segundos * 12);
    return anterior < contacto && tiempoGolpe >= contacto;
}

glm::mat4 ManoPrimeraPersona::getTransformacion() const {
    const float t = tiempoGolpe / duracionGolpe;
    const float golpe = estaGolpeando() ? std::sin(t * 3.14159265f) : 0;
    glm::vec3 lugar(.34f - .16f * golpe, -.31f + .08f * golpe, -.88f - .36f * golpe);
    lugar.x += std::sin(paso) * .012f * balanceo;
    lugar.y += std::cos(paso * 2) * .015f * balanceo;
    glm::mat4 matriz = glm::translate(glm::mat4(1), lugar);
    matriz = glm::rotate(matriz, glm::radians(-12.0f - 30 * golpe), glm::vec3(0, 1, 0));
    return glm::rotate(matriz, glm::radians(-10.0f + 22 * golpe), glm::vec3(1, 0, 0));
}

void ManoPrimeraPersona::dibujarModelo(Model* modelo, const glm::mat4& matriz) {
    shader->setMat4("model", matriz);
    modelo->Draw(*shader, 0);
}

void ManoPrimeraPersona::dibujar(Arma arma) {
    // En esta plantilla false significa primera persona. Negan ya se oculta en esa vista.
    if (camara->getFirstPerson()) return;
    GLint viewport[4]; glGetIntegerv(GL_VIEWPORT, viewport);
    const bool profundidad = glIsEnabled(GL_DEPTH_TEST) != 0;
    GLboolean escritura; glGetBooleanv(GL_DEPTH_WRITEMASK, &escritura);
    glDepthMask(GL_TRUE);
    glClear(GL_DEPTH_BUFFER_BIT); // Ya se dibujo el mundo; la mano tiene su propia profundidad.
    glEnable(GL_DEPTH_TEST);
    shader->use();
    shader->setMat4("view", glm::mat4(1));
    const float proporcion = static_cast<float>(viewport[2]) / (std::max)(1, viewport[3]);
    shader->setMat4("projection", glm::perspective(glm::radians(55.0f), proporcion, .02f, 10.0f));
    shader->setVec3("light.position", glm::vec3(-2, 3, 1));
    shader->setVec3("viewPos", glm::vec3(0));
    shader->setVec3("light.ambient", glm::vec3(.7f));
    shader->setVec3("light.diffuse", glm::vec3(.65f));
    shader->setVec3("light.specular", glm::vec3(.1f));
    const glm::mat4 base = getTransformacion();
    dibujarModelo(brazo, base);
    if (arma == Arma::Knuckles) {
        glm::mat4 matriz = glm::translate(base, glm::vec3(0, .22f, -.03f));
        matriz = glm::scale(matriz, glm::vec3(.44f / 7.0f));
        matriz = glm::translate(matriz, -glm::vec3(knuckles->AABBsize.m_center));
        dibujarModelo(knuckles, matriz);
    }
    if (arma == Arma::Bate) {
        glm::mat4 matriz = glm::translate(base, glm::vec3(0, .04f, 0));
        matriz = glm::rotate(matriz, glm::radians(-75.0f), glm::vec3(0, 0, 1));
        matriz = glm::scale(matriz, glm::vec3(.105f));
        matriz = glm::translate(matriz, glm::vec3(-3.0f, -bate->AABBsize.m_center.y, -bate->AABBsize.m_center.z));
        dibujarModelo(bate, matriz);
    }
    shader->desuse();
    glDepthMask(escritura);
    if (!profundidad) glDisable(GL_DEPTH_TEST);
}

ManoPrimeraPersona::~ManoPrimeraPersona() {
    delete brazo;
    delete knuckles; delete bate; delete shader;
}
