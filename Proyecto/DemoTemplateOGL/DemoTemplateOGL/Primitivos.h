#ifndef _PRIMITIVOS_H
#define _PRIMITIVOS_H

#include "Base/Utilities.h"
#include "Base/model.h"
#include <vector>

// Clase Primitivos para la creacion procedural de figuras geometricas (Esfera, etc.)
// utilizando las utilidades matematicas de la plantilla sin depender de modelos externos.
class Primitivos : public Model {
public:
	// Constructor que genera una esfera completa (inicio = 0.0, final = 1.0)
	Primitivos(int stacks, int slices, float radio, Camera* camera, const wchar_t* textura = nullptr) {
		name = "Esfera";
		cameraDetails = camera;
		std::vector<unsigned int> indices;
		std::vector<Texture> textures;
		std::vector<Vertex> vertices;
		std::vector<Material> materials;

		if (this->getModelAttributes()->size() == 0) {
			ModelAttributes attr;
			attr.active = 1.0f;
			this->getModelAttributes()->push_back(attr);
		} else {
			this->setActive(true);
		}

		// Generamos la esfera utilizando la funcion matematica en Utilities
		UTILITIES_OGL::Maya cuadro = UTILITIES_OGL::Esfera(stacks, slices, radio, 0.0f, 1.0f);
		UTILITIES_OGL::vectoresEsfera(cuadro, vertices, indices, stacks * slices * 3, (stacks - 1) * (slices - 1) * 6);
		delete[] cuadro.maya;
		delete[] cuadro.indices;

		// Si se especifica una textura opcional, intentamos cargarla
		if (textura != nullptr) {
			char stext[1024];
			Texture t;
#ifdef _WIN32
			wcstombs_s(NULL, stext, 1024, (wchar_t*)textura, 1024);
			strcpy_s(t.type, 255, "texture_diffuse");
			strcpy_s(t.path, 1024, stext);
#else
			wcstombs(stext, (wchar_t*)textura, 1024);
			strcpy(t.type, "texture_diffuse");
			strcpy(t.path, stext);
#endif
			if (TextureFromFile(t, stext, this->directory)) {
				textures.emplace_back(t);
			}
		}

		// Definimos un material visible (cian/azul claro) para que resalte sin necesidad de textura
		Material mat;
		mat.hasAmbient = true;
		mat.Ambient = glm::vec3(0.2f, 0.7f, 0.9f);
		mat.hasDiffuse = true;
		mat.Diffuse = glm::vec3(0.2f, 0.7f, 0.9f);
		mat.hasSpecular = true;
		mat.Specular = glm::vec3(0.8f, 0.8f, 0.8f);
		mat.Shininess = 32.0f;
		materials.emplace_back(mat);

		meshes.emplace_back(Mesh::createMesh(vertices, indices, textures, materials));
		if (!textures.empty()) {
			textures_loaded.emplace_back(&this->meshes[0]->textures.data()[0]);
		}
		this->setActive(true);
		setDefaultShader(false);
	}

	virtual ~Primitivos() {
	}

	// Metodo Draw para renderizar la esfera con el shader de materiales e iluminacion
	virtual void Draw() {
		if (gpuDemo == NULL) {
			gpuDemo = Shader::createShader("shaders/models/1.model_material_loading.vs", "shaders/models/1.model_material_loading.fs");
			setDefaultShader(true);
		}
		if (getDefaultShader()) {
			gpuDemo->use();
			prepShader(*gpuDemo, (*getModelAttributes())[0]);
			glDisable(GL_CULL_FACE);
			Draw(*gpuDemo, 0);
			glEnable(GL_CULL_FACE);
			gpuDemo->desuse();
		} else {
			glDisable(GL_CULL_FACE);
			Draw(*gpuDemo, 0);
			glEnable(GL_CULL_FACE);
		}
	}

	virtual void Draw(Shader& shader, int idxAttribute = 0) {
		Model::Draw(shader, idxAttribute);
	}
};

#endif
