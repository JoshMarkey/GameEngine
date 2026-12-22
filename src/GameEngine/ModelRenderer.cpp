#include "ModelRenderer.h"
#include "Entity.h"
#include "Transform.h"
#include "Core.h"
#include "Enviroment.h"
#include "Camera.h"
#include "DirectionalLight.h"
#include "Graphics/ShadowMap.h"

namespace myengine
{
    void ModelRenderer::onDisplay()
    {
        std::shared_ptr<Entity> entity = getEntity();
        std::shared_ptr<Shader> shader;

        glm::mat4 modelMatrix = entity->getTransform()->getModel();

        GLuint shadowTexture = 0;

        bool wireframe =
            getCore()->isWireframe() && m_allowWireframe;

        std::shared_ptr<DirectionalLight> directionalLight =
            getCore()->getDirectionalLight();

        const std::vector<std::shared_ptr<PointLight>>& pointLights =
            getCore()->m_lights;

        // Wireframe shader
        if (wireframe)
        {
            shader = getCore()->getResources()->load<Shader>(
                "../resources/Shaders/Wireframe/FragShader.txt",
                "../resources/Shaders/Default/VertShader.txt"
            );

            shader->m_shader.get()->bindVec3(
                "u_WireframeColour",
                glm::vec3(0.65f, 0.88f, 1.0f)
            );
        }

        // Lighting shader
        else if (m_useLighting && (directionalLight || !pointLights.empty()))
        {
            shader = getCore()->getResources()->load<Shader>(
                m_lightFragPath, m_lightVertPath
            );

            // Directional light
            shader->m_shader.get()->bindFloat(
                "u_HasDirectional", directionalLight ? 1.0f : 0.0f);

            if (directionalLight)
            {
                shader->m_shader.get()->bindVec3(
                    "u_LightDirection", directionalLight->getDirection());

                shader->m_shader.get()->bindFloat(
                    "u_Brightness", directionalLight->getBrightness());
            }

            // Point lights
            int pointLightCount = 0;
            const int maxPointLights = 4;

            for (const std::shared_ptr<PointLight>& light : pointLights)
            {
                if (pointLightCount >= maxPointLights)
                {
                    break;
                }

                if (!light || !light->getEntity() ||
                    !light->getEntity()->alive())
                {
                    continue;
                }

                std::string index =
                    "[" + std::to_string(pointLightCount) + "]";

                shader->m_shader.get()->bindVec3(
                    ("u_PointLightPositions" + index).c_str(),
                    light->getPosition());

                shader->m_shader.get()->bindVec3(
                    ("u_PointLightColours" + index).c_str(),
                    light->getColour());

                shader->m_shader.get()->bindFloat(
                    ("u_PointLightBrightness" + index).c_str(),
                    light->getBrightness());

                shader->m_shader.get()->bindVec3(
                    ("u_PointLightAttenuation" + index).c_str(),
                    light->getAttenuation());

                pointLightCount++;
            }

            shader->m_shader.get()->bindFloat(
                "u_PointLightCount", (float)pointLightCount);

            // Camera and normal matrix
            shader->m_shader.get()->bindVec3(
                "u_ViewPos", getCore()->getPrimaryCam()->getPosition());

            shader->m_shader.get()->bindMatrix(
                "u_NormalMatrix",
                glm::transpose(glm::inverse(modelMatrix)));

            // Material properties
            shader->m_shader.get()->bindFloat(
                "u_AmbientStrength", m_material.ambientStrength);

            shader->m_shader.get()->bindFloat(
                "u_DiffuseStrength", m_material.diffuseStrength);

            shader->m_shader.get()->bindFloat(
                "u_SpecularStrength", m_material.specularStrength);

            shader->m_shader.get()->bindFloat(
                "u_Shininess", m_material.shininess);

            // Shadows
            if (directionalLight && getCore()->m_shadowMap)
            {
                shadowTexture = getCore()->m_shadowMap->getTexture();

                shader->m_shader.get()->bindFloat(
                    "u_UseShadows", 1.0f);

                shader->m_shader.get()->bindMatrix(
                    "u_LightSpaceMatrix", getCore()->m_lightSpaceMatrix);

                shader->m_shader.get()->bindFloat(
                    "u_ShadowTexelSize",
                    1.0f / getCore()->m_shadowMap->getResolution());
            }
            else
            {
                shader->m_shader.get()->bindFloat(
                    "u_UseShadows", 0.0f);
            }
        }

        // Default unlit shader
        else
        {
            shader = getCore()->getResources()->load<Shader>(
                m_defaultFragPath, m_defaultVertPath);
        }

        // Load model and texture
        std::shared_ptr<Model> model =
            getCore()->getResources()->load<Model>(m_modelPath);

        std::shared_ptr<Texture> tex =
            getCore()->getResources()->load<Texture>(m_texPath);

        // Bind matrices
        shader->m_shader.get()->bindMatrix(
            "u_Projection", getCore()->getPrimaryCam()->getProjection());

        shader->m_shader.get()->bindMatrix(
            "u_Viewing", getCore()->getPrimaryCam()->getView());

        shader->m_shader.get()->bindMatrix(
            "u_Model", modelMatrix);

        // Enable wireframe mode
        if (wireframe)
        {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }

        // Render model
        shader->m_shader.get()->render(
            model->getModel().get(),
            tex->getTexture().get(),
            backface,
            shadowTexture
        );

        // Restore solid rendering
        if (wireframe)
        {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
    }

	void ModelRenderer::onInitialise()
	{
		//Default paths to start with. Should limit errors.
		m_modelPath = "../resources/Models/Block/Cube/Cube.obj";
		m_texPath = "../resources/Textures/PhysicsDemo/blue.png";
		m_lightFragPath = "../resources/Shaders/Light/FragShader.txt";
		m_lightVertPath = "../resources/Shaders/Light/VertShader.txt";
		m_defaultFragPath = "../resources/Shaders/Default/FragShader.txt";
		m_defaultVertPath = "../resources/Shaders/Default/VertShader.txt";

		std::shared_ptr<Model> mod = getCore()->getResources()->load<Model>(m_modelPath);
		backface = true;
	}

	void ModelRenderer::setFrag(std::string p)
	{
		m_defaultFragPath = p;
	}

	void ModelRenderer::setVert(std::string p)
	{
		m_defaultVertPath = p;
	}

	void ModelRenderer::setModel(std::string p)
	{
		m_modelPath = p;
	}

	void ModelRenderer::setTexture(std::string p)
	{
		m_texPath = p;
	}
	std::vector<bu::Face> ModelRenderer::getFaces()
	{
		std::shared_ptr<Model> model = getCore()->getResources()->load<Model>(m_modelPath);
		model->getModel()->getId();
		return model->getFaces();
	}
	void ModelRenderer::setBackFace(bool b)
	{
		backface = b;
	}

	void ModelRenderer::setMaterial(const Material& material)
	{
		m_material = material;
	}

	void ModelRenderer::setCastShadows(bool enabled)
	{
		m_castShadows = enabled;
	}

	void ModelRenderer::renderShadowDepth(
		const std::shared_ptr<Shader>& shader)
	{
		if (!m_castShadows || !getEntity()->alive())
		{
			return;
		}

		std::shared_ptr<Model> model =
			getCore()->getResources()->load<Model>(m_modelPath);

		shader->m_shader.get()->bindMatrix(
			"u_Model",
			getEntity()->getTransform()->getModel()
		);

		shader->m_shader.get()->renderDepth(model->getModel().get());
	}

    void ModelRenderer::setAllowWireframe(bool enabled)
    {
        m_allowWireframe = enabled;
    }
}