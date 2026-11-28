#ifndef _SPRITESEC_H
#define _SPRITESEC_H

#include "Base/Utilities.h"
#include "Base/Billboard.h"
#include <vector>
#include <string>
#include <initializer_list>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Base/glext.h"
#include "Base/wglext.h"

class spritesec {
private:
    int indiceActual;               // Indice de la textura/frame actual a dibujar
    std::vector<Billboard*> frames; // Lista de frames (cada uno con su textura cargada)

public:
    // Constructor por defecto
    spritesec() : indiceActual(0) {}

    // Constructor que recibe una lista/vector de rutas de texturas en WCHAR
    spritesec(const std::vector<const wchar_t*>& rutasTexturas, float ancho, float alto, float x, float y, float z, Camera* camera) 
        : indiceActual(0) {
        for (size_t i = 0; i < rutasTexturas.size(); i++) {
            frames.push_back(new Billboard((WCHAR*)rutasTexturas[i], ancho, alto, x, y, z, camera));
        }
    }

    // Constructor que permite inicializar con una lista tipo { L"ruta1", L"ruta2", L"ruta3" }
    spritesec(std::initializer_list<const wchar_t*> rutasTexturas, float ancho, float alto, float x, float y, float z, Camera* camera)
        : indiceActual(0) {
        for (const wchar_t* ruta : rutasTexturas) {
            frames.push_back(new Billboard((WCHAR*)ruta, ancho, alto, x, y, z, camera));
        }
    }

    // Destructor para liberar memoria
    virtual ~spritesec() {
        for (size_t i = 0; i < frames.size(); i++) {
            if (frames[i] != NULL) {
                delete frames[i];
                frames[i] = NULL;
            }
        }
        frames.clear();
    }

    // Agrega manualmente un Billboard frame a la secuencia
    void pushFrame(Billboard* frame) {
        frames.push_back(frame);
    }

    // Agrega una nueva textura a la secuencia creando el Billboard internamente
    void addTexture(const wchar_t* ruta, float ancho, float alto, float x, float y, float z, Camera* camera) {
        frames.push_back(new Billboard((WCHAR*)ruta, ancho, alto, x, y, z, camera));
    }

    // Avanza al siguiente cuadro de animacion de forma circular
    void siguienteFrame() {
        if (!frames.empty()) {
            indiceActual++;
            if (indiceActual >= (int)frames.size()) {
                indiceActual = 0;
            }
        }
    }

    // Asigna directamente el indice del frame que se desea mostrar
    void setFrame(int index) {
        if (!frames.empty() && index >= 0 && index < (int)frames.size()) {
            indiceActual = index;
        }
    }

    // Obtiene el indice del frame actual
    int getIndiceActual() const {
        return indiceActual;
    }

    // Obtiene el total de frames cargados
    int getTotalFrames() const {
        return (int)frames.size();
    }

    // Obtiene el vector de frames
    std::vector<Billboard*>& getFrames() {
        return frames;
    }

    // Dibuja el frame actual
    void Draw() {
        if (!frames.empty() && indiceActual >= 0 && indiceActual < (int)frames.size()) {
            frames[indiceActual]->Draw();
        }
    }

    // Dibuja con un shader especifico
    void Draw(Shader &shader) {
        if (!frames.empty() && indiceActual >= 0 && indiceActual < (int)frames.size()) {
            frames[indiceActual]->Draw(shader);
        }
    }
};

#endif // _SPRITESEC_H
