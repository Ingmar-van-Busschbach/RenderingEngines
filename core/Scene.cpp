//
// Created by Gebruiker on 11/2/2026.
//

#include "Scene.h"

namespace core
{
    Scene::Scene(Texture* skybox) : skybox(skybox)
    {
        printf("Initialized Empty Scene\n");
    }
    Scene::Scene(std::vector<objects::SceneObject*> sceneObjects, std::vector<objects::Light*> lights, Texture* skybox) : skybox(skybox)
    {
        this->sceneObjects = sceneObjects;
        this->lights = lights;
        printf("Initialized Scene with %zi objects and %zi lights\n", sceneObjects.size(), lights.size());
    }

    Scene::~Scene()
    {
        this->sceneObjects.clear();
        this->lights.clear();
    }
} // core