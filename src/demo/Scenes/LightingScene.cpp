#include "LightingScene.h"

#include "GameEngine/Transform.h"
#include "GameEngine/ModelRenderer.h"
#include "GameEngine/DirectionalLight.h"
#include "GameEngine/PointLight.h"
#include "../Components/OrbitMovement.h"
#include "../Components/DirectionalLightOrbit.h"
#include "../Components/DemoHUD.h"

using namespace myengine;

void LightingScene::setup(std::shared_ptr<Core> core)
{
    // Camera
    std::shared_ptr<Camera> camera = core->getPrimaryCam();

    camera->setMouseControl(false);
    camera->getEntity()->getTransform()->setPosition(
        glm::vec3(6, 13, 22));

    camera->targetPos = glm::vec3(0, 1, 0);

    // Skybox
    std::shared_ptr<Entity> skybox = core->addEntity();
    skybox->getTransform()->setScale(glm::vec3(100));

    std::shared_ptr<ModelRenderer> skyboxRenderer =
        skybox->addComponent<ModelRenderer>();

    skyboxRenderer->setModel(
        "../resources/Models/SkyBox/Cube.obj");

    skyboxRenderer->setTexture(
        "../resources/Textures/PhysicsDemo/studioSky.png");

    skyboxRenderer->setBackFace(false);
    skyboxRenderer->setUseLighting(false);
    skyboxRenderer->setCastShadows(false);
    skyboxRenderer->setAllowWireframe(false);

    // Directional light
    std::shared_ptr<Entity> light = core->addEntity();

    std::shared_ptr<DirectionalLight> directionalLight =
        light->addComponent<DirectionalLight>();

    directionalLight->setDirection(glm::vec3(0.5f, -1, -0.4f));
    directionalLight->setBrightness(0.65f);
    directionalLight->setShadowRegion(glm::vec3(0, 1.5f, 0), 12.0f);

    std::shared_ptr<DirectionalLightOrbit> directionalOrbit =
        light->addComponent<DirectionalLightOrbit>();

    directionalOrbit->setup(25.0f, 321.0f);

    // Warm point light
    std::shared_ptr<Entity> warmLightEntity = core->addEntity();

    warmLightEntity->getTransform()->setPosition(
        glm::vec3(-5, 5, 3));

    std::shared_ptr<PointLight> warmLight =
        warmLightEntity->addComponent<PointLight>();

    warmLight->setColour(glm::vec3(1.0f, 0.65f, 0.35f));
    warmLight->setBrightness(0.8f);

    std::shared_ptr<OrbitMovement> warmOrbit =
        warmLightEntity->addComponent<OrbitMovement>();

    warmOrbit->setup(glm::vec3(0, 5, 0), 6.0f, 25.0f, 150.0f);

    // Cool point light
    std::shared_ptr<Entity> coolLightEntity = core->addEntity();

    coolLightEntity->getTransform()->setPosition(
        glm::vec3(5, 5, -3));

    std::shared_ptr<PointLight> coolLight =
        coolLightEntity->addComponent<PointLight>();

    coolLight->setColour(glm::vec3(0.35f, 0.65f, 1.0f));
    coolLight->setBrightness(0.8f);

    std::shared_ptr<OrbitMovement> coolOrbit =
        coolLightEntity->addComponent<OrbitMovement>();

    coolOrbit->setup(glm::vec3(0, 5, 0), 6.0f, 25.0f, 330.0f);

    // Platform
    Material platformMaterial;
    platformMaterial.specularStrength = 0.04f;

    createModel(
        core,
        "../resources/Models/Block/Cube/Cube.obj",
        "../resources/Textures/LightingDemo/stage.png",
        glm::vec3(0, -0.4f, 0),
        glm::vec3(13, 0.8f, 13),
        platformMaterial
    );

    // Material definitions
    Material matte;
    matte.specularStrength = 0.02f;
    matte.shininess = 8.0f;

    Material satin;
    satin.specularStrength = 0.3f;
    satin.shininess = 24.0f;

    Material glossy;
    glossy.specularStrength = 0.9f;
    glossy.shininess = 64.0f;

    Material materials[3] = { matte, satin, glossy };

    // Sphere colours
    std::string textures[3] =
    {
        "white.png",
        "blue.png",
        "orange.png"
    };

    // Create a 3x3 sphere grid
    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            glm::vec3 position(
                (column - 1) * 3.6f,
                1.2f,
                (row - 1) * 3.6f
            );

            createModel(
                core,
                "../resources/Models/Sphere/Sphere.obj",
                "../resources/Textures/LightingDemo/" + textures[row],
                position,
                glm::vec3(2.4f),
                materials[column]
            );
        }
    }

    std::shared_ptr<Entity> hudEntity = core->addEntity();

    std::shared_ptr<DemoHUD> hud =
        hudEntity->addComponent<DemoHUD>();

    hud->setup(
        "Lighting",
        "Dynamic lighting and shadows",
        "Matte | Satin | Glossy"
    );
}

std::shared_ptr<Entity> LightingScene::createModel(
    std::shared_ptr<Core> core,
    const std::string& modelPath,
    const std::string& texturePath,
    glm::vec3 position,
    glm::vec3 scale,
    const Material& material)
{
    std::shared_ptr<Entity> entity = core->addEntity();

    entity->getTransform()->setPosition(position);
    entity->getTransform()->setScale(scale);

    std::shared_ptr<ModelRenderer> renderer =
        entity->addComponent<ModelRenderer>();

    renderer->setModel(modelPath);
    renderer->setTexture(texturePath);
    renderer->setMaterial(material);

    return entity;
}