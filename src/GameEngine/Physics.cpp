#include "Physics.h"
#include "Core.h"
#include "Enviroment.h"

namespace myengine
{
	void Physics::initialise(std::shared_ptr<Core> core)
	{
		m_core = core;

		m_collisionConfiguration = new btDefaultCollisionConfiguration();

		///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
		m_dispatcher = new btCollisionDispatcher(m_collisionConfiguration);

		///btDbvtBroadphase is a good general purpose broadphase. You can also try out btAxis3Sweep.
		m_overlappingPairCache = new btDbvtBroadphase();

		///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
		m_solver = new btSequentialImpulseConstraintSolver;

		m_dynamicsWorld = new btDiscreteDynamicsWorld(m_dispatcher, m_overlappingPairCache, m_solver, m_collisionConfiguration);

		m_dynamicsWorld->setGravity(btVector3(0, GRAVITY, 0));

	}


	Physics::~Physics()
	{
		if (m_dynamicsWorld)
		{
			while (m_dynamicsWorld->getNumCollisionObjects() > 0)
			{
				btCollisionObject* object =
					m_dynamicsWorld->getCollisionObjectArray()[0];

				m_dynamicsWorld->removeCollisionObject(object);
			}
		}

		delete m_dynamicsWorld;
		delete m_solver;
		delete m_overlappingPairCache;
		delete m_dispatcher;
		delete m_collisionConfiguration;
	}

	void Physics::addObject(btRigidBody* body)
	{
		m_dynamicsWorld->addRigidBody(body);
	}

	void Physics::onTick()
	{
		m_dynamicsWorld->stepSimulation(
			m_core.lock()->getEnviroment()->DT(),
			8,
			1.0f / 60.0f
		);
	}

	btTransform Physics::getTransform(btRigidBody* body)
	{
		btTransform rtn;
		body->getMotionState()->getWorldTransform(rtn);
		return rtn;
	}

	void Physics::setTransform(btRigidBody* body, btTransform trans)
	{
		body->getMotionState()->setWorldTransform(trans);
	}

	void Physics::removeObject(btRigidBody* _body)
	{
		if (m_dynamicsWorld && _body)
		{
			m_dynamicsWorld->removeRigidBody(_body);
		}
	}

	int Physics::getBodyCount() const
	{
		if (!m_dynamicsWorld)
		{
			return 0;
		}

		return m_dynamicsWorld->getNumCollisionObjects();
	}
}