#include "RenderingScene.h"

#include "GameEngine/Transform.h"
#include "GameEngine/ModelRenderer.h"
#include "GameEngine/DirectionalLight.h"
#include "GameEngine/PointLight.h"
#include "../Components/DragonMeshSwitcher.h"
#include "../Components/DemoHUD.h"
#include "../Components/CameraOrbit.h"

using namespace myengine;

void RenderingScene::setup(std::shared_ptr<Core> core)
{
    // Camera
    std::shared_ptr<Camera> camera = core->getPrimaryCam();

    camera->setMouseControl(false);

    // Camera orbit controller
    std::shared_ptr<Entity> cameraController = core->addEntity();

    std::shared_ptr<CameraOrbit> cameraOrbit =
        cameraController->addComponent<CameraOrbit>();

    cameraOrbit->setup(
        glm::vec3(0, 5.5f, 0),
        glm::vec3(0, 1.1f, 0),
        14.3f,
        12.0f,
        78.0f
    );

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

    directionalLight->setDirection(
        glm::vec3(0.65f, -1.0f, -0.65f));

    directionalLight->setBrightness(0.6f);

    directionalLight->setShadowRegion(
        glm::vec3(0, 2, 0), 8.0f);

    // Fill light
    std::shared_ptr<Entity> fillLightEntity = core->addEntity();

    std::shared_ptr<PointLight> fillLight =
        fillLightEntity->addComponent<PointLight>();

    fillLightEntity->getTransform()->setPosition(
        glm::vec3(4, 4, -4));

    fillLight->setColour(glm::vec3(0.35f, 0.6f, 1.0f));
    fillLight->setBrightness(0.45f);

    // Warm light
    std::shared_ptr<Entity> warmLightEntity = core->addEntity();

    warmLightEntity->getTransform()->setPosition(
        glm::vec3(-4, 5, 4));

    std::shared_ptr<PointLight> warmLight =
        warmLightEntity->addComponent<PointLight>();

    warmLight->setColour(glm::vec3(1.0f, 0.7f, 0.4f));
    warmLight->setBrightness(0.55f);

    // Materials
    Material matte;
    matte.specularStrength = 0.03f;
    matte.shininess = 8.0f;

    Material satin;
    satin.specularStrength = 0.3f;
    satin.shininess = 24.0f;


    Material dragonMaterial;
    dragonMaterial.ambientStrength = 0.2f;
    dragonMaterial.diffuseStrength = 0.8f;
    dragonMaterial.specularStrength = 0.65f;
    dragonMaterial.shininess = 32.0f;

    // Pedestal base
    createModel(
        core,
        "Models/Cylinder/Cylinder.obj",
        "Textures/DragonDemo/charcoal.png",
        glm::vec3(0, -0.54f, 0),
        glm::vec3(8.8f, 0.6f, 8.8f),
        matte
    )->getComponent<ModelRenderer>()->setAllowWireframe(false);

    // Pedestal top
    createModel(
        core,
        "Models/Cylinder/Cylinder.obj",
        "Textures/DragonDemo/charcoal.png",
        glm::vec3(0, -0.12f, 0),
        glm::vec3(8.2f, 0.24f, 8.2f),
        satin
    )->getComponent<ModelRenderer>()->setAllowWireframe(false);

    //Dragon
    std::shared_ptr<Entity> dragon = createModel(
        core,
        "Models/Dragon/Dragon871k.obj",
        "Textures/DragonDemo/bronze.png",
        glm::vec3(0),
        glm::vec3(7),
        dragonMaterial
    );

    std::shared_ptr<DragonMeshSwitcher> meshSwitcher =
        dragon->addComponent<DragonMeshSwitcher>();

    meshSwitcher->setup();

    // Scene HUD
    std::shared_ptr<Entity> hudEntity = core->addEntity();

    std::shared_ptr<DemoHUD> hud =
        hudEntity->addComponent<DemoHUD>();

    hud->setup(
        "Stanford Dragon",
        "Complex mesh rendering",
        "871,414 triangles | Solid",
        "47,794 triangles | Wireframe"
    );
}

std::shared_ptr<Entity> RenderingScene::createModel(
    std::shared_ptr<Core> core,
    const std::string& modelPath,
    const std::string& texturePath,
    glm::vec3 position,
    glm::vec3 scale,
    const Material& material,
    glm::vec3 rotation)
{
    std::shared_ptr<Entity> entity = core->addEntity();

    entity->getTransform()->setPosition(position);
    entity->getTransform()->setScale(scale);
    entity->getTransform()->setRotation(rotation);

    std::shared_ptr<ModelRenderer> renderer =
        entity->addComponent<ModelRenderer>();

    renderer->setModel("../resources/" + modelPath);
    renderer->setTexture("../resources/" + texturePath);
    renderer->setMaterial(material);

    return entity;
}