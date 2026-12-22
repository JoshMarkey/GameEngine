#include "Core.h"
#include "Entity.h"
#include <Graphics/rend.h>
#include "NativeWindow.h"
#include "Enviroment.h"
#include "Transform.h"
#include "Audio.h"
#include "Gui.h"
#include "Physics.h"
#include "PointLight.h"
#include "Graphics/ShadowMap.h"
#include "DirectionalLight.h"
#include "ModelRenderer.h"
#include <algorithm>

#ifdef __EMSCRIPTEN__
	#include <emscripten.h>
#endif // __EMSCRIPTEN__


namespace myengine
{
		std::shared_ptr<Core> Core::initialise()
		{
			std::shared_ptr<Core> rtn = std::make_shared<Core>();
			rtn->m_self = rtn;
			rtn->m_running = false;
			rtn->m_window = std::make_shared<NativeWindow>();
			rtn->m_resources = std::make_shared<Resources>();
			rtn->m_input = std::make_shared<Input>();
			rtn->m_audio = std::make_shared<Audio>();
			rtn->m_physics = std::make_shared<Physics>();
			rtn->m_gui = std::make_shared<Gui>();
			//sdl
			if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) < 0)
			{
				throw std::runtime_error("Failed to initialize SDL");
			}
			// Anti-aliasing
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
			SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

			SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
			rtn->m_window->m_window = SDL_CreateWindow("GameEngine",
				SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
				1920, 1080, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);

			if (!rtn->m_window->m_window)
			{
				SDL_Quit();
				throw std::runtime_error("Failed to create Window");
			}
			rtn->m_window->m_context = SDL_GL_CreateContext(rtn->m_window->m_window);
			if(!rtn->m_window->m_context)
			{
				SDL_DestroyWindow(rtn->m_window->m_window);
				SDL_Quit();
				throw std::runtime_error("Failed to create OpenGL context");
			}

			glewInit();

			glEnable(GL_MULTISAMPLE);

			rtn->m_shadowMap = std::make_shared<graphics::ShadowMap>(2048);
			//audio
			rtn->m_audio->m_device = alcOpenDevice(NULL);

			if (!rtn->m_audio->m_device)
			{
				throw std::runtime_error("Failed to open audio device");
			}

			rtn->m_audio->m_context = alcCreateContext(rtn->m_audio->m_device, NULL);

			if (!rtn->m_audio->m_context)
			{
				alcCloseDevice(rtn->m_audio->m_device);
				throw std::runtime_error("Failed to create audio context");
			}

			if (!alcMakeContextCurrent(rtn->m_audio->m_context))
			{
				alcDestroyContext(rtn->m_audio->m_context);
				alcCloseDevice(rtn->m_audio->m_device);
				throw std::runtime_error("Failed to make context current");
			}

			rtn->m_resources->initialise(rtn);
			rtn->m_input->initialise(rtn);
			rtn->m_enviroment = std::make_shared<Enviroment>();
			rtn->m_enviroment->initialise();
			rtn->m_gui->initialise(rtn);
			rtn->m_physics->initialise(rtn);
			rtn->m_cams.push_back(rtn->addEntity());
			rtn->m_cams[0]->addComponent<Camera>();
			rtn->m_lockedCam = rtn->m_cams[0]->getComponent<Camera>();
			return rtn;
		}

		static void loop(void* _userData)
		{
			Core* self = (Core*)_userData;

			if (!self->m_input->tick())
			{
				self->m_running = false;
				return;
			}

			if (self->m_input->getKeyDown(SDLK_ESCAPE))
			{
				self->m_running = false;
			}

			if (self->m_frameStartCallback)
			{
				self->m_frameStartCallback();
			}

			int width = 0;
			int height = 0;

			SDL_GL_GetDrawableSize(self->getWindow(), &width, &height);

			glViewport(0, 0, width, height);

			glClearColor(1, 0, 0, 1);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			self->m_enviroment->onTick();

			self->m_physics->onTick();
			for (int i = 0; i < self->m_entities.size(); i++)
			{
				self->m_entities[i]->onPhysicsTick();
			}
			

			for (int i = 0; i < self->m_entities.size(); i++)
			{
				try
				{
					self->m_entities[i]->tick();
				}
				catch (std::exception& e)
				{
					std::cout << "Error loading resource: " << e.what() << std::endl;
					self->m_entities[i]->setAlive(false);
					self->m_entities[i]->kill();
				}
			}

			self->m_resources->checkDelete();
			self->renderShadowPass();

			for (int x = 0; x < self->m_cams.size(); x++)
			{
				self->m_lockedCam = self->m_cams[x]->getComponent<Camera>();
				for (int i = 0; i < self->m_entities.size(); ++i)
				{

					self->m_entities[i]->display();
				}
			}

			self->m_lockedCam = self->m_cams[0]->getComponent<Camera>();

			for (int i = 0; i < self->m_entities.size(); i++)
			{
				self->m_entities[i]->onGui();
			}


			SDL_GL_SwapWindow(self->getWindow());

			static Uint64 lastSample = SDL_GetPerformanceCounter();
			static int frameCount = 0;

			frameCount++;

			Uint64 currentTime = SDL_GetPerformanceCounter();

			double elapsedTime =
				(double)(currentTime - lastSample) /
				SDL_GetPerformanceFrequency();

			if (elapsedTime >= 1.0)
			{
				self->m_fps = frameCount / elapsedTime;

				frameCount = 0;
				lastSample = currentTime;
			}

			for (int i = 0; i < self->m_entities.size(); i++)
			{
				self->m_entities[i]->onFrameEnd();
			}

			bool looping = true;

			while (looping)
			{
				looping = false;
				for (int i = 0; i < self->m_entities.size(); i++)
				{
					if (!self->m_entities[i]->alive())
					{
						self->m_entities.erase(find(self->m_entities.begin(), self->m_entities.end(), self->m_entities.at(i)));
						looping = true;
						break;
					}
				}
			}

		}

		std::shared_ptr<Entity> Core::addEntity()
		{
			std::shared_ptr<Entity> rtn = std::make_shared<Entity>();

			m_entities.push_back(rtn);

			rtn->m_core = m_self.lock();
			rtn->m_self = rtn;
			rtn->m_transform = rtn->addComponent<Transform>();

			return rtn;
		}

		void Core::run()
		{			
			m_running = true;
#ifdef __EMSCRIPTEN__
			emscripten_set_main_loop_arg(loop, (void*)this, 0, 1);
#else
			while (m_running)
			{
				loop((void*)this);
			}
#endif
		}


		void Core::stop()
		{
			m_running = false;
		}

		Core::~Core()
		{
		}
		std::shared_ptr<Enviroment> Core::getEnviroment()
		{
			return m_enviroment;
		}
		std::shared_ptr<Resources> Core::getResources()
		{
			return m_resources;
		}
		std::shared_ptr<Input> Core::getInput()
		{
			return m_input;
		}
		std::shared_ptr<Audio> Core::getAudio()
		{
			return m_audio;
		}
		std::shared_ptr<Gui> Core::getGui()
		{
			return m_gui;
		}
		std::shared_ptr<Physics> Core::getPhysics()
		{
			return m_physics;
		}
		std::shared_ptr<Camera> Core::getPrimaryCam()
		{
			return m_lockedCam;
		}
		glm::vec2 Core::getWindowSize()
		{
			return m_window->getWindowSize();
		}
		std::shared_ptr<PointLight> Core::getLight()
		{
			if(m_lights.size() > 0)
				return m_lights[0];
			return NULL;
		}
		SDL_Window* Core::getWindow()
		{
			return m_window->getWindow();
		}

		std::shared_ptr<DirectionalLight> Core::getDirectionalLight()
		{
			return m_directionalLight.lock();
		}

		void Core::renderShadowPass()
		{
			std::shared_ptr<DirectionalLight> light = getDirectionalLight();

			if (!light || !m_shadowMap)
			{
				return;
			}

			m_lightSpaceMatrix = light->getLightSpaceMatrix();

			std::shared_ptr<Shader> shader = m_resources->load<Shader>(
				"../resources/Shaders/Shadow/FragShader.txt",
				"../resources/Shaders/Shadow/VertShader.txt"
			);

			std::vector<std::shared_ptr<ModelRenderer>> renderers;
			find<ModelRenderer>(renderers);

			GLboolean previousDepthTest = glIsEnabled(GL_DEPTH_TEST);
			GLboolean previousCullFace = glIsEnabled(GL_CULL_FACE);

			GLboolean previousPolygonOffset =
				glIsEnabled(GL_POLYGON_OFFSET_FILL);

			GLfloat previousOffsetFactor;
			GLfloat previousOffsetUnits;

			glGetFloatv(GL_POLYGON_OFFSET_FACTOR, &previousOffsetFactor);
			glGetFloatv(GL_POLYGON_OFFSET_UNITS, &previousOffsetUnits);

			m_shadowMap->bind();



			glEnable(GL_DEPTH_TEST);
			glDisable(GL_CULL_FACE);

			glEnable(GL_POLYGON_OFFSET_FILL);
			glPolygonOffset(2.0f, 4.0f);

			shader->m_shader.get()->bindMatrix(
				"u_LightSpaceMatrix", m_lightSpaceMatrix
			);

			for (const std::shared_ptr<ModelRenderer>& renderer : renderers)
			{
				renderer->renderShadowDepth(shader);
			}

			m_shadowMap->unbind();

			glPolygonOffset(previousOffsetFactor, previousOffsetUnits);

			if (!previousPolygonOffset)
			{
				glDisable(GL_POLYGON_OFFSET_FILL);
			}

			if (!previousDepthTest)
			{
				glDisable(GL_DEPTH_TEST);
			}

			if (previousCullFace)
			{
				glEnable(GL_CULL_FACE);
			}
		}

		void Core::clearScene()
		{
			// Preserve the primary camera
			std::shared_ptr<Entity> primaryCamera = m_cams.front();

			m_lockedCam = primaryCamera->getComponent<Camera>();
			m_lockedCam->setTarget(nullptr);

			// Clear registered lights
			m_lights.clear();
			m_directionalLight.reset();

			// Destroy all scene entities
			for (const std::shared_ptr<Entity>& entity : m_entities)
			{
				if (entity != primaryCamera)
				{
					entity->kill();
				}
			}

			m_entities.erase(
				std::remove_if(
					m_entities.begin(),
					m_entities.end(),
					[&primaryCamera](const std::shared_ptr<Entity>& entity)
					{
						return entity != primaryCamera;
					}
				),
				m_entities.end()
			);

			// Reset camera collection
			m_cams.clear();
			m_cams.push_back(primaryCamera);

			// Reset light-space matrix
			m_lightSpaceMatrix = glm::mat4(1.0f);
		}

		void Core::setFrameStartCallback(
			const std::function<void()>& callback)
		{
			m_frameStartCallback = callback;
		}

		void Core::setWireframe(bool enabled)
		{
			m_wireframe = enabled;
		}

		bool Core::isWireframe() const
		{
			return m_wireframe;
		}

		double Core::getFPS() const
		{
			return m_fps;
		}

		double Core::getFrameTimeMs() const
		{
			return m_fps > 0.0 ? 1000.0 / m_fps : 0.0;
		}
}