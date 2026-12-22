#include "DemoHUD.h"

#include "GameEngine/Core.h"
#include "GameEngine/Gui.h"

#include <sstream>
#include <iomanip>

using namespace myengine;

void DemoHUD::setup(
    const std::string& title,
    const std::string& description,
    const std::string& detail,
    const std::string& wireframeDetail)
{
    m_title = title;
    m_description = description;
    m_detail = detail;
    m_wireframeDetail = wireframeDetail;
}

void DemoHUD::onGui()
{
    std::shared_ptr<Gui> gui = getGui();

    glm::vec2 windowSize = getCore()->getWindowSize();

    gui->setFont("DejaVuSansMono");

    glm::vec3 white(0.95f, 0.97f, 1.0f);
    glm::vec3 muted(0.65f, 0.72f, 0.8f);
    glm::vec3 accent(0.45f, 0.8f, 1.0f);

    // Scene title
    gui->text(
        m_title,
        glm::vec2(30, 25),
        48.0f,
        white
    );

    // Scene description
    gui->text(
        m_description,
        glm::vec2(30, 78),
        30.0f,
        muted
    );

    // Scene-specific information
    std::string detail = m_detail;

    if (getCore()->isWireframe() &&
        !m_wireframeDetail.empty())
    {
        detail = m_wireframeDetail;
    }

    gui->text(
        detail,
        glm::vec2(30, 115),
        28.0f,
        accent
    );

    // Performance statistics
    double fps = getCore()->getFPS();

    std::ostringstream frameTime;
    frameTime << std::fixed << std::setprecision(2)
        << getCore()->getFrameTimeMs();

    float statsX = windowSize.x - 240.0f;

    gui->text(
        "FPS: " + std::to_string((int)fps),
        glm::vec2(statsX, 25),
        36.0f,
        white
    );

    gui->text(
        frameTime.str() + " ms",
        glm::vec2(statsX, 68),
        28.0f,
        muted
    );

    // Controls
    if (m_showControls)
    {
        gui->text(
            "1 Physics   2 Lighting   3 Rendering   F Wireframe   R Reset   P Play   4 Preview",
            glm::vec2(30, windowSize.y - 50),
            26.0f,
            muted
        );
    }
}