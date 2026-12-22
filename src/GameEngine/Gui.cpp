#include "Gui.h"
#include "Core.h"
#include "Font.h"
namespace myengine
{
	void Gui::initialise(std::shared_ptr<Core> _core)
	{
		m_core = _core;
		//Create Vbos
		std::shared_ptr<graphics::Vbo> pos = std::make_shared<graphics::Vbo>();
		pos->add(glm::vec3(0.0f, 1.0f, 0.0f));
		pos->add(glm::vec3(0.0f, 0.0f, 0.0f));
		pos->add(glm::vec3(1.0f, 0.0f, 0.0f));
		pos->add(glm::vec3(1.0f, 0.0f, 0.0f));
		pos->add(glm::vec3(1.0f, 1.0f, 0.0f));
		pos->add(glm::vec3(0.0f, 1.0f, 0.0f));


		std::shared_ptr<graphics::Vbo> coords = std::make_shared<graphics::Vbo>();
		coords->add(glm::vec2(0.0f, 0.0f));
		coords->add(glm::vec2(0.0f, 1.0f));
		coords->add(glm::vec2(1.0f, 1.0f));
		coords->add(glm::vec2(1.0f, 1.0f));
		coords->add(glm::vec2(1.0f, 0.0f));
		coords->add(glm::vec2(0.0f, 0.0f));
		//Create quad VAO
		m_Quad.addVbo(pos);
		m_Quad.addVbo(coords);

		m_fragPath = "../resources/Shaders/GUI/FragShader.txt";
		m_vertPath = "../resources/Shaders/GUI/VertShader.txt";
	}

	std::shared_ptr<Shader> Gui::getShader()
	{
		return m_core->getResources()->load<Shader>(m_fragPath, m_vertPath);
	}

	glm::mat4 Gui::getProjection()
	{
		return glm::ortho(0.0f,1000.0f,0.0f,800.0f, -1.0f, 1.0f);
	}
	void Gui::image(myengine::Rect _rect, std::string _texPath)
	{
		draw(_rect, _texPath);
	}
	int Gui::button(myengine::Rect rect, std::string texPath)
	{
		image(rect, texPath);

		glm::vec2 winSize = m_core->getWindowSize();
		glm::vec2 mousePos = m_core->getInput()->m_mousePos;
		//Button->mouse collision
		if (mousePos.x >= rect.x && mousePos.x <= rect.x + rect.w && winSize.y - mousePos.y >= rect.y && winSize.y - mousePos.y <= rect.y + rect.h)
		{
			if (m_core->getInput()->getKeyUp(KeyCodes::leftMouse))
			{
				return 2;
			}
			else
			{
				return 1;
			}
		}

		return 0;
	}
	//Draw specified rect with texture
	void Gui::draw(myengine::Rect _rect, std::string _texPath)
	{
		std::shared_ptr<Texture> tex = m_core->getResources()->load<Texture>(_texPath);
		std::shared_ptr<Shader> guiShader = getShader();

		glm::mat4 model = glm::mat4(1);
		glm::vec3 pos{ -1 };
		glm::vec2 winSize = m_core->getWindowSize();
		pos.x = convertCoords(_rect.x,0,winSize.x, 0, 1);
		pos.y = convertCoords(_rect.y, 0, winSize.y, 0, 1);

		model = glm::translate(model, glm::vec3(_rect.x, _rect.y, -1));
		model = glm::scale(model, glm::vec3(_rect.w, _rect.h, 1));

		guiShader->m_shader->bindOrthoMatrix(getProjection(), model);
		guiShader->m_shader->renderOrtho(&m_Quad, tex->getTexture().get());
	}
	
	float Gui::convertCoords(float inputPixel, float winStart, float winEnd, float rangeLow, float rangeHigh)
	{
		return(inputPixel - winStart) * ((rangeHigh - rangeLow) / (winEnd - winStart)) + rangeLow;
	}

    void Gui::text(
        const std::string& value,
        glm::vec2 position,
        float size,
        glm::vec3 colour)
    {
        if (value.empty() || size <= 0)
        {
            return;
        }

        glm::vec2 windowSize = m_core->getWindowSize();

        if (windowSize.x <= 0 || windowSize.y <= 0)
        {
            return;
        }

        // Load selected font
        std::shared_ptr<Font> font =
            m_core->getResources()->load<Font>(
                "../resources/fonts/" + m_fontName + "/font.txt");

        const int columns = font->getColumns();
        const int rows = font->getRows();

        const float characterWidth =
            size * ((float)font->getCellWidth() / font->getCellHeight());

        const float characterHeight = size;

        const float characterAdvance =
            size * ((float)font->getAdvance() / font->getCellHeight());

        float x = position.x;
        float y = position.y;

        // Each vertex contains X, Y, U, V
        std::vector<float> vertices;
        vertices.reserve(value.size() * 24);

        for (unsigned char character : value)
        {
            if (character == '\n')
            {
                x = position.x;
                y += characterHeight;
                continue;
            }

            if (character == '\r')
            {
                continue;
            }

            if (character == ' ')
            {
                x += characterAdvance;
                continue;
            }

            // Replace unsupported characters
            if (character < 32 || character > 126)
            {
                character = '?';
            }

            // Find character in atlas
            int index = character - 32;

            int column = index % columns;
            int row = index / columns;

            float u0 = (float)column / columns;
            float v0 = (float)row / rows;

            float u1 = (float)(column + 1) / columns;
            float v1 = (float)(row + 1) / rows;

            float right = x + characterWidth;
            float bottom = y + characterHeight;

            // Two triangles per character
            vertices.insert(vertices.end(),
                {
                    x,     y,      u0, v0,
                    x,     bottom, u0, v1,
                    right, bottom, u1, v1,

                    right, bottom, u1, v1,
                    right, y,      u1, v0,
                    x,     y,      u0, v0
                });

            x += characterAdvance;
        }

        if (vertices.empty())
        {
            return;
        }

        // Create reusable text buffers
        if (m_textVao == 0)
        {
            glGenVertexArrays(1, &m_textVao);
            glGenBuffers(1, &m_textVbo);

            glBindVertexArray(m_textVao);
            glBindBuffer(GL_ARRAY_BUFFER, m_textVbo);

            // Position
            glVertexAttribPointer(
                0, 2, GL_FLOAT, GL_FALSE,
                4 * sizeof(float), nullptr);

            glEnableVertexAttribArray(0);

            // Texture coordinates
            glVertexAttribPointer(
                1, 2, GL_FLOAT, GL_FALSE,
                4 * sizeof(float),
                (void*)(2 * sizeof(float)));

            glEnableVertexAttribArray(1);

            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        }

        // Load font texture and shader
        std::shared_ptr<Texture> texture =
            m_core->getResources()->load<Texture>(
                font->getAtlasPath());

        std::shared_ptr<Shader> shader =
            m_core->getResources()->load<Shader>(
                "../resources/Shaders/Text/FragShader.txt",
                "../resources/Shaders/Text/VertShader.txt");

        // Pixel coordinates, starting from the top-left
        glm::mat4 projection = glm::ortho(
            0.0f, windowSize.x,
            windowSize.y, 0.0f,
            -1.0f, 1.0f
        );

        shader->m_shader->bindMatrix("u_Projection", projection);
        shader->m_shader->bindVec3("u_TextColour", colour);

        // Save rendering state
        GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
        GLboolean cullingEnabled = glIsEnabled(GL_CULL_FACE);
        GLboolean blendingEnabled = glIsEnabled(GL_BLEND);

        GLint srcRGB, dstRGB, srcAlpha, dstAlpha;

        glGetIntegerv(GL_BLEND_SRC_RGB, &srcRGB);
        glGetIntegerv(GL_BLEND_DST_RGB, &dstRGB);
        glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcAlpha);
        glGetIntegerv(GL_BLEND_DST_ALPHA, &dstAlpha);

        // Enable transparent text rendering
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        GLuint shaderId = shader->m_shader->getId();

        glUseProgram(shaderId);

        glActiveTexture(GL_TEXTURE0);

        glBindTexture(
            GL_TEXTURE_2D, texture->getTexture()->getID());

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glUniform1i(
            glGetUniformLocation(shaderId, "u_Texture"), 0);

        // Upload all characters together
        glBindVertexArray(m_textVao);
        glBindBuffer(GL_ARRAY_BUFFER, m_textVbo);

        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(float),
            vertices.data(),
            GL_STREAM_DRAW
        );

        // Draw the entire string in one call
        glDrawArrays(
            GL_TRIANGLES,
            0,
            (GLsizei)(vertices.size() / 4)
        );

        // Reset rendering state
        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glUseProgram(0);

        glBlendFuncSeparate(
            srcRGB, dstRGB, srcAlpha, dstAlpha);

        if (depthEnabled)
            glEnable(GL_DEPTH_TEST);

        if (cullingEnabled)
            glEnable(GL_CULL_FACE);

        if (!blendingEnabled)
            glDisable(GL_BLEND);
    }

    Gui::~Gui()
    {
        if (SDL_GL_GetCurrentContext())
        {
            glDeleteBuffers(1, &m_textVbo);
            glDeleteVertexArrays(1, &m_textVao);
        }
    }

    void Gui::setFont(const std::string& fontName)
    {
        m_fontName = fontName;
    }
}