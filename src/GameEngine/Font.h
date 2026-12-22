#pragma once

#include "Resource.h"

namespace myengine
{
    struct Font : Resource
    {
    public:
        void onLoad(std::string fontPath) override;

        int getColumns() const;
        int getRows() const;
        int getCellWidth() const;
        int getCellHeight() const;
        int getAdvance() const;

        const std::string& getAtlasPath() const;

    private:
        int m_columns = 0;
        int m_rows = 0;

        int m_cellWidth = 0;
        int m_cellHeight = 0;

        int m_advance = 0;

        std::string m_atlasPath;
    };
}