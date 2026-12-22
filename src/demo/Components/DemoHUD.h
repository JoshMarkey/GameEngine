#pragma once

#include "GameEngine/Component.h"
#include <string>

class DemoHUD : public myengine::Component
{
public:
    void setup(
        const std::string& title,const std::string& description,const std::string& detail = "",const std::string& wireframeDetail = "");

    void onGui() override;

    void setShowControls(bool enabled){m_showControls = enabled;}

private:
    std::string m_title;
    std::string m_description;
    std::string m_detail;
    std::string m_wireframeDetail;
    bool m_showControls = true;
};