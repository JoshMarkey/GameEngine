#include "Camera.h"
#include "Entity.h"
#include "Transform.h"
#include "Core.h"
namespace myengine
{
	//Create new View and Projection matrices each time to ensure they are always up to date
	glm::mat4 Camera::getProjection()
	{
		glm::vec2 windowSize = getCore()->getWindowSize();

		if (windowSize.y > 0.0f)
		{
			m_aspect = windowSize.x / windowSize.y;
		}

		return glm::perspective(
			glm::radians(m_fov),
			m_aspect,
			m_nearPlane,
			m_farPlane
		);
	}
	
	glm::mat4 Camera::getView()
	{
		
		if (target != NULL)
		{
			targetPos = target->getPosition();
		}
		
		return glm::lookAt(getEntity()->getTransform()->getPosition(), targetPos, up);
	}

	void Camera::onInitialise()
	{
		first = true;
		m_fov = 45.0f;
		m_aspect = 1;
		m_nearPlane = 0.1;
		m_farPlane = 150;

		m_cameraAnglex = 0.0f;
		m_cameraAngley = 0.0f;

		m_speed = 5;
		m_mouseSpeed = 0.0025f;
		targetPos = glm::vec3(5, 0.0f, -30);
		up = glm::vec3(0, 1, 0);

		getEntity()->getTransform()->setPosition(glm::vec3(4,5,15));
		getEntity()->getTransform()->rotate(glm::vec3(0,0,0));
	}
	void Camera::onTick()
	{
		if (target)
		{
			getEntity()->getTransform()->setPosition(
				target->getPosition() + glm::vec3(0, 4, 15)
			);
		}

#ifdef WIN32
		if (m_mouseControlEnabled)
		{
			cameraFollowMouse();
		}
#endif
	}

	void Camera::lookAt(glm::vec3 _target)
	{
		targetPos = _target;

		glm::vec3 direction = glm::normalize(
			targetPos - getEntity()->getTransform()->getPosition()
		);

		m_cameraAnglex = atan2(direction.x, direction.z);
		m_cameraAngley = asin(direction.y);

		up = glm::vec3(0, 1, 0);
	}

	void Camera::setTarget(std::shared_ptr<Transform> _t)
	{
		target = _t;
	}

	// this is a free flying camera option the user can make use of if they like
	//Can be useful for debugging
	void Camera::cameraFollowMouse()
	{
		glm::vec2 mouseDelta = getCore()->getInput()->getMouseDelta();

		m_cameraAnglex -= mouseDelta.x * m_mouseSpeed;
		m_cameraAngley -= mouseDelta.y * m_mouseSpeed;

		//Prevent the camera from flipping upside down
		m_cameraAngley = glm::clamp(
			m_cameraAngley,
			glm::radians(-89.0f),
			glm::radians(89.0f)
		);

		glm::vec3 direction(
			cos(m_cameraAngley) * sin(m_cameraAnglex),
			sin(m_cameraAngley),
			cos(m_cameraAngley) * cos(m_cameraAnglex)
		);

		glm::vec3 right = glm::normalize(
			glm::cross(direction, glm::vec3(0, 1, 0))
		);

		up = glm::cross(right, direction);


		//Get both keyboard and controller input to control the camera

		glm::vec2 joystick = getJoystickAxis();

		// Move camera
		if (getKey(KeyCodes::w) || joystick.y < -0.1)
		{
			getEntity()->getTransform()->move(direction * m_speed * DT());

		}
		if (getKey(KeyCodes::s) || joystick.y > 0.1)
		{
			getEntity()->getTransform()->move(-direction * m_speed * DT());
		}
		if (getKey(KeyCodes::d) || joystick.x > 0.1)
		{
			getEntity()->getTransform()->move(right * m_speed * DT());

		}
		if (getKey(KeyCodes::a) || joystick.x < -0.1)
		{
			getEntity()->getTransform()->move(-right * m_speed * DT());
		}
		//update view matrix
		targetPos = getEntity()->getTransform()->getPosition() + direction;
	}


}