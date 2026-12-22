#include "Shader.h"
#include "Model.h"
#include "Texture.h"
#include "Vao.h"
#include <stdexcept>

namespace graphics {
	Shader::Shader(std::string fragment, std::string vertex)
	{
		try
		{
			m_id = glCreateProgram();

			if (!m_id)
			{
				throw std::runtime_error("Failed to create shader program");
			}

			m_vertShader = createShader(vertex, GL_VERTEX_SHADER);
			m_fragShader = createShader(fragment, GL_FRAGMENT_SHADER);

			link();
		}
		catch (...)
		{
			releaseGPU();
			throw;
		}
	}

	Shader::Shader()
	{
	}

	GLuint Shader::createShader(std::string filename, GLuint shader)
	{
		//import shader code using a text file
		std::string line;
		std::string String = "";
		std::ifstream myfile(filename);
		if (myfile.is_open())
		{
			while (getline(myfile, line))
			{
				String += line + "\n";
			}
			myfile.close();
		}

		const GLchar* vertexShaderSrc = String.c_str();
		// Create a new vertex shader, attach source code, compile it and
		// check for errors.
		GLuint shaderId = glCreateShader(shader);
		glShaderSource(shaderId, 1, &vertexShaderSrc, NULL);
		glCompileShader(shaderId);
		GLint success = 0;
		glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			GLint maxLength = 0;
			glGetShaderiv(shaderId, GL_INFO_LOG_LENGTH,
				&maxLength);
			std::vector<GLchar> errorLog(maxLength);
			glGetShaderInfoLog(shaderId, maxLength, +
				&maxLength, &errorLog[0]);
			std::cout << &errorLog.at(0) << std::endl;
			glDeleteShader(shaderId);
			throw std::exception();
		}
		glAttachShader(m_id, shaderId);
		return shaderId;
	}


	void Shader::attrib(const GLchar* _name, int position)
	{
		glBindAttribLocation(m_id, position, _name);
	}

	Shader::~Shader()
	{
		releaseGPU();
	}

	void Shader::releaseGPU()
	{
		if (m_id != 0)
		{
			glDeleteProgram(m_id);
			m_id = 0;
		}

		if (m_vertShader != 0)
		{
			glDeleteShader(m_vertShader);
			m_vertShader = 0;
		}

		if (m_fragShader != 0)
		{
			glDeleteShader(m_fragShader);
			m_fragShader = 0;
		}
	}

	void Shader::link()
	{
		// Ensure the VAO "position" attribute stream gets set as the first position
		// during the link.
		glBindAttribLocation(m_id, 0, "a_Position");
		glBindAttribLocation(m_id, 1, "a_TexCoord");
		glBindAttribLocation(m_id, 2, "a_Normal");

		// Perform the link and check for failure
		GLint success = 1;
		glLinkProgram(m_id);
		glGetProgramiv(m_id, GL_LINK_STATUS, &success);

		if (!success)
		{
			// get link status
			throw std::exception();
		}

	}

	GLuint Shader::getId()
	{
		return m_id;
	}

	void Shader::bindFloat(const char* _name, float _val)
	{
		glUseProgram(getId());
		glUniform1f(glGetUniformLocation(m_id, _name), _val);
		glUseProgram(0);
	}

	void Shader::bindMatrix(const char* _name, glm::mat4 _mat)
	{
		glUseProgram(getId());
		glUniformMatrix4fv(glGetUniformLocation(m_id, _name), 1, GL_FALSE, glm::value_ptr(_mat));
		glUseProgram(0);
	}
	void Shader::bindVec3(const char* _name, glm::vec3 _vec3)
	{
		glUseProgram(getId());
		glUniform3f(glGetUniformLocation(m_id, _name), _vec3.x, _vec3.y, _vec3.z);
		//glUniform3fv(glGenLists)
		glUseProgram(0);
	}

	void Shader::bindOrthoMatrix(glm::mat4 projection, glm::mat4 model)
	{
		//glProgramUniformMatrix4fv(m_id, glGetUniformLocation(m_id, "u_Projection"), 1, GL_FALSE, glm::value_ptr(projection));
		//glProgramUniformMatrix4fv(m_id, glGetUniformLocation(m_id, "u_Model"), 1, GL_FALSE, glm::value_ptr(model));

		glUseProgram(getId());
		glUniformMatrix4fv(glGetUniformLocation(m_id, "u_Projection"), 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(glGetUniformLocation(m_id, "u_Model"), 1, GL_FALSE, glm::value_ptr(model));
		glUseProgram(0);
	}

	void Shader::render2Textures(Vao* mesh, const char* _name1, GLuint tex1, const char* _name2, GLuint tex2)
	{
		// Instruct OpenGL to use our shader program and our VAO
		glUseProgram(getId());

		glUniform1i(glGetUniformLocation(m_id, _name1), 0);
		glUniform1i(glGetUniformLocation(m_id, _name2), 1);
		//Bind 2 textures simultaniously so the can be added together in the frag shader
		glActiveTexture(GL_TEXTURE0 + 0);
		glBindTexture(GL_TEXTURE_2D, tex1);

		glActiveTexture(GL_TEXTURE0 + 1);
		glBindTexture(GL_TEXTURE_2D, tex2);


		glEnable(GL_BLEND);
		glBindVertexArray(mesh->getId());

		glDrawArrays(GL_TRIANGLES, 0, 6);
		glDisable(GL_BLEND);

		glActiveTexture(GL_TEXTURE0);


		// Reset the state
		glBindVertexArray(0);
		glUseProgram(0);
		//glBindTexture(GL_TEXTURE_2D, 0);
	}



	void Shader::renderOrtho(Vao* mesh, Texture* tex)
	{
		// Instruct OpenGL to use our shader program and our VAO
		glUseProgram(getId());
		glBindVertexArray(mesh->getId());
		glBindTexture(GL_TEXTURE_2D, tex->getID());
		//glEnable(GL_CULL_FACE);
		//glEnable(GL_DEPTH_TEST);
		//glEnable(GL_BLEND);
		//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		//glDisable(GL_CULL_FACE);
		//glDisable(GL_DEPTH_TEST);
		//glDisable(GL_BLEND);


		// Reset the state
		glBindVertexArray(0);
		glUseProgram(0);
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	void Shader::render(Model* mesh, Texture* tex,
		bool backface, GLuint shadowTexture)
	{
		glUseProgram(getId());

		glBindVertexArray(mesh->getId());

		// Model texture
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, tex->getID());

		glUniform1i(glGetUniformLocation(m_id, "u_Texture"), 0);

		// Shadow texture
		if (shadowTexture != 0)
		{
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, shadowTexture);

			glUniform1i(glGetUniformLocation(m_id, "u_ShadowMap"), 1);

			glActiveTexture(GL_TEXTURE0);
		}

		if (backface)
		{
			glEnable(GL_CULL_FACE);
			glEnable(GL_DEPTH_TEST);
		}

		glDrawArrays(GL_TRIANGLES, 0, mesh->getVerts());

		if (backface)
		{
			glDisable(GL_CULL_FACE);
			glDisable(GL_DEPTH_TEST);
		}

		// Unbind textures
		if (shadowTexture != 0)
		{
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, 0);
		}

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, 0);

		glBindVertexArray(0);
		glUseProgram(0);
	}


	void Shader::renderRT(Vao* mesh, GLuint _id)
	{
		// Instruct OpenGL to use our shader program and our VAO
		glUseProgram(getId());
		//glBindVertexArray(vaoId);                             
		glBindVertexArray(mesh->getId());
		//Draw Tex
		glBindTexture(GL_TEXTURE_2D, _id);

		glDrawArrays(GL_TRIANGLES, 0, 6);


		// Reset the state
		glBindVertexArray(0);
		glUseProgram(0);
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	//clear shader
	void Shader::clear()
	{
		glClearColor(0.5, 0, 1, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Shader::renderDepth(Model* mesh)
	{
		glUseProgram(getId());

		glBindVertexArray(mesh->getId());

		glDrawArrays(GL_TRIANGLES, 0, mesh->getVerts());

		glBindVertexArray(0);

		glUseProgram(0);
	}
}