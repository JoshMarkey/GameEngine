#include "DragonMeshSwitcher.h"

#include "GameEngine/Core.h"
#include "GameEngine/Entity.h"
#include "GameEngine/ModelRenderer.h"
#include "GameEngine/Model.h"

using namespace myengine;

void DragonMeshSwitcher::setup()
{
    // Preload both models to avoid a delay when switching
    getCore()->getResources()->load<Model>(
        m_highDetailPath)->getModel()->getId();

    getCore()->getResources()->load<Model>(
        m_lowDetailPath)->getModel()->getId();
}

void DragonMeshSwitcher::onTick()
{
    // Keep both models in the resource cache
    getCore()->getResources()->load<Model>(
        m_highDetailPath);

    getCore()->getResources()->load<Model>(
        m_lowDetailPath);

    bool wireframe = getCore()->isWireframe();

    if (wireframe == m_wireframe && !m_firstUpdate)
    {
        return;
    }

    m_wireframe = wireframe;
    m_firstUpdate = false;

    std::shared_ptr<ModelRenderer> renderer =
        getEntity()->getComponent<ModelRenderer>();

    if (m_wireframe)
    {
        renderer->setModel(m_lowDetailPath);
    }
    else
    {
        renderer->setModel(m_highDetailPath);
    }
}