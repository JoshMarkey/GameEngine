#include "Font.h"

#include <fstream>
#include <stdexcept>

namespace myengine
{
    void Font::onLoad(std::string fontPath)
    {
        path = fontPath;
        timer = 0;
        maxTime = 20;

        std::ifstream file(fontPath);

        if (!file.is_open())
        {
            throw std::runtime_error(
                "Failed to load font: " + fontPath);
        }

        std::string label;

        file >> label >> m_columns;
        file >> label >> m_rows;
        file >> label >> m_cellWidth;
        file >> label >> m_cellHeight;
        file >> label >> m_advance;

        if (!file || m_columns <= 0 || m_rows <= 0 ||
            m_cellWidth <= 0 || m_cellHeight <= 0 ||
            m_advance <= 0 || m_columns * m_rows < 95)
        {
            throw std::runtime_error(
                "Invalid font metadata: " + fontPath);
        }

        size_t lastSlash = fontPath.find_last_of("/\\");

        m_atlasPath =
            fontPath.substr(0, lastSlash + 1) + "atlas.png";
    }

    int Font::getColumns() const
    {
        return m_columns;
    }

    int Font::getRows() const
    {
        return m_rows;
    }

    int Font::getCellWidth() const
    {
        return m_cellWidth;
    }

    int Font::getCellHeight() const
    {
        return m_cellHeight;
    }

    const std::string& Font::getAtlasPath() const
    {
        return m_atlasPath;
    }

    int Font::getAdvance() const
    {
        return m_advance;
    }
}