#include "Resources.h"
#include "Enviroment.h"
#include <algorithm>

#include "Core.h"
myengine::Resources::Resources()
{
}
void myengine::Resources::deleteResource(std::string _path)
{
	m_dirtyFlags.push_back(_path);
}

void myengine::Resources::checkDelete()
{
    float dt = m_core->getEnviroment()->DT();

    // Check for expired resources
    for (const auto& resource : m_resources)
    {
        if (resource->addTimer(dt))
        {
            m_dirtyFlags.push_back(resource->getPath());
        }
    }

    // Remove resources flagged for deletion
    for (const std::string& path : m_dirtyFlags)
    {
        m_resources.erase(
            std::remove_if(
                m_resources.begin(),
                m_resources.end(),
                [&path](const std::shared_ptr<Resource>& resource)
                {
                    return resource->getPath() == path;
                }
            ),
            m_resources.end()
        );
    }

    // Clear all processed flags
    m_dirtyFlags.clear();
}

void myengine::Resources::initialise(std::shared_ptr<Core> _core)
{
	m_core = _core;
}


