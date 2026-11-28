#pragma once
#include "Base/model.h"
#include "SkyDome.h"
#include "Terreno.h"
#include "Billboard.h"
#include "BillboardAnimation.h"
#include "Billboard2D.h"
#include "Texto.h"
#include "Water.h"
#include "Animator.h"
#include "Animation.h"

class Scene {
	public:
		virtual float getAngulo() = 0;
		virtual void setAngulo(float angulo) = 0;
		virtual Model* getMainModel() = 0;
		virtual void setMainModel(Model* mainModel) = 0;
		virtual Scene* Render() = 0;
		virtual SkyDome* getSky() = 0;
		virtual Terreno* getTerreno() = 0;
		virtual std::vector<Model*> *getLoadedModels() = 0;
		virtual std::vector<Billboard*> *getLoadedBillboards() = 0;
		virtual std::vector<BillboardAnimation*> *getLoadedBillboardsAnimation() = 0;
		virtual std::vector<Billboard2D*> *getLoadedBillboards2D() = 0;
		virtual std::vector<Texto*> *getLoadedText() = 0;
		virtual ~Scene(){
		};

        virtual int update() {
            float angulo = getAngulo() + 1.5f * static_cast<float>(gameTime.deltaTime / 100.0);
            if (angulo >= 360.0f) angulo -= 360.0f;
            setAngulo(angulo);
            getSky()->setRotY(angulo);
            Model* jugador = getMainModel();
            for (Model* modelo : *getLoadedModels()) {
                for (int j = 0; j < static_cast<int>(modelo->getModelAttributes()->size()); ++j) {
                    const bool principal = modelo == jugador;
                    const bool cambia = *modelo->getNextTranslate(j) != *modelo->getTranslate(j)
                        || modelo->getNextRotX(j) != modelo->getRotX(j)
                        || modelo->getNextRotY(j) != modelo->getRotY(j)
                        || modelo->getNextRotZ(j) != modelo->getRotZ(j);
                    // Las paredes y pisos fijos no necesitan resolver movimiento cada cuadro.
                    if (!principal && !cambia) continue;
                    const glm::vec3 posicion = *modelo->getNextTranslate(j);
                    glm::vec3 eje(0);
                    modelo->update(getTerreno()->Superficie(posicion.x, posicion.z),
                                   *getLoadedModels(), eje, principal, j);
                    // Se retiro el ejemplo que eliminaba objetos al pisarlos: un piso debe permanecer.
                }
            }
            jugador->cameraDetails->CamaraUpdate(jugador->getRotY(), jugador->getTranslate());
            return -1;
        }

		virtual bool removeCollideModel(Model* collider, int idxCollider){
			auto it = std::find(getLoadedModels()->begin(), getLoadedModels()->end(), collider);
			if (idxCollider == 0){
				collider->setActive(false);
				Model* AABB = (Model*)collider->getModelAttributes()->at(0).hitbox;
				if (AABB)
					delete AABB;
				collider->getModelAttributes()->at(0).hitbox = NULL;
			} else {
				ModelAttributes &attr = collider->getModelAttributes()->at(idxCollider);
				Model *AABB = (Model*)attr.hitbox;
				if (AABB)
					delete AABB;
				collider->getModelAttributes()->erase(collider->getModelAttributes()->begin() + idxCollider);
			}
			if (collider->getModelAttributes()->size() == 1 && !collider->getActive()){
				it = std::find(getLoadedModels()->begin(), getLoadedModels()->end(), collider);
				it = getLoadedModels()->erase(it);
				delete collider;
				return true;
			}
			return false;
		}

		virtual Model* lookForCollition(glm::vec3 &yPos, bool collitionMovement = false) {
			std::vector<Model*> *ourModel = getLoadedModels();
			Model *camara = getMainModel();
			for (int i = 0; i < ourModel->size(); i++) {
				Model *model = (*ourModel)[i];
				if (model != camara) {
					if (camara->colisionaCon(model->getModelAttributes()->at(0), yPos, collitionMovement)) {
						return model;
					}
				}
			}
			return NULL;
		}
};