#include "PhysicsScene.h"
#include "GameEngine/Transform.h"
#include "GameEngine/PointLight.h"
#include "GameEngine/ModelRenderer.h"
#include "GameEngine/BoxCollider.h"
#include "GameEngine/RigidBody.h"
#include <random>
#include "GameEngine/DirectionalLight.h"
#include "../Components/DemoHUD.h"

using namespace myengine;

void PhysicsScene::setup(std::shared_ptr<Core> core)
{
    // Camera
    std::shared_ptr<Camera> camera = core->getPrimaryCam();

    camera->setMouseControl(false);

    camera->getEntity()->getTransform()->setPosition(
        glm::vec3(19, 16, 26)
    );

    camera->targetPos = glm::vec3(0, 3, 0);

    //Directional Light
    std::shared_ptr<Entity> light = core->addEntity();

    std::shared_ptr<DirectionalLight> directionalLight =
        light->addComponent<DirectionalLight>();

    directionalLight->setDirection(glm::vec3(0.6f, -1.0f, -0.4f));
    directionalLight->setBrightness(1.0f);
    directionalLight->setShadowRegion(
        glm::vec3(0, 6, 0), 25.0f
    );

    // Fill light
    std::shared_ptr<Entity> fillLightEntity = core->addEntity();

    fillLightEntity->getTransform()->setPosition(
        glm::vec3(8, 6, 8)
    );

    std::shared_ptr<PointLight> fillLight =
        fillLightEntity->addComponent<PointLight>();

    fillLight->setColour(glm::vec3(0.85f, 0.92f, 1.0f));
    fillLight->setBrightness(0.8f);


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


    // Floor
    createBox(core, glm::vec3(0, -0.5f, 0),
        glm::vec3(20, 1, 20), 0.0f, "platformGrid.png");

    // Left ramp
    createBox(core, glm::vec3(-2.25f, 1.35f, 0),
        glm::vec3(5, 0.5f, 7), 0.0f, "platformGrid.png",
        glm::vec3(0, 0, 25));

    // Right ramp
    createBox(core, glm::vec3(2.25f, 1.35f, 0),
        glm::vec3(5, 0.5f, 7), 0.0f, "platformGrid.png",
        glm::vec3(0, 0, -25));

    std::mt19937 random(42);

    std::uniform_real_distribution<float> offset(-0.15f, 0.15f);
    std::uniform_real_distribution<float> heightOffset(-2.5f, 2.5f);
    std::uniform_real_distribution<float> rotation(-20.0f, 20.0f);
    std::uniform_real_distribution<float> cubeSize(0.75f, 1.0f);

    for (int layer = 0; layer < 6; layer++)
    {
        for (int x = 0; x < 5; x++)
        {
            for (int z = 0; z < 5; z++)
            {
                glm::vec3 position(
                    (x - 2) * 1.7f + offset(random),
                    7.0f + layer * 6.0f + heightOffset(random),
                    (z - 2) * 1.7f + offset(random)
                );

                glm::vec3 initialRotation(
                    rotation(random),
                    rotation(random),
                    rotation(random)
                );

                float size = cubeSize(random);

                createBox(
                    core,
                    position,
                    glm::vec3(size),
                    size * size * size,
                    (x + z + layer) % 3 == 0 ? "orange.png" : "blue.png",
                    initialRotation
                );
            }
        }
    }

    std::shared_ptr<Entity> hudEntity = core->addEntity();

    std::shared_ptr<DemoHUD> hud =
        hudEntity->addComponent<DemoHUD>();

    hud->setup(
        "Physics",
        "Rigid bodies and collision response",
        "150 cubes spawned"
    );
}

std::shared_ptr<Entity> PhysicsScene::createBox(
    std::shared_ptr<Core> core,
    glm::vec3 position,
    glm::vec3 size,
    float mass,
    const std::string& texture,
    glm::vec3 rotation)
{
    std::shared_ptr<Entity> box = core->addEntity();



    // Transform
    box->getTransform()->setPosition(position);
    box->getTransform()->setScale(size);
    box->getTransform()->setRotation(rotation);

    // Renderer
    std::shared_ptr<ModelRenderer> renderer =
        box->addComponent<ModelRenderer>();

    renderer->setModel("../resources/Models/Block/Cube/Cube.obj");
    renderer->setTexture("../resources/Textures/PhysicsDemo/" + texture);

    //Material
    Material material;

    material.ambientStrength = 0.25f;
    material.diffuseStrength = 0.7f;
    material.specularStrength = 1.0f;
    material.shininess = 64.0f;

    renderer->setMaterial(material);

    // Collider
    std::shared_ptr<BoxCollider> collider =
        box->addComponent<BoxCollider>();

    collider->setSize(size);



    // Rigid body
    std::shared_ptr<RigidBody> rigidBody =
        box->addComponent<RigidBody>();

    rigidBody->setMass(mass);
    rigidBody->init();

    return box;
}

