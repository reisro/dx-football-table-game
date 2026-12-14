#include "YEPhysX.h"
#include <dinput.h>

YEPhysX* YEPhysX::_instance = nullptr;
//PxFoundation* YEPhysX::_foundation = nullptr;
//PxDefaultAllocator YEPhysX::_allocator;
//PxDefaultErrorCallback YEPhysX::_errorCallback;
//PxDefaultCpuDispatcher* YEPhysX::_dispatcher = nullptr;
//PxPhysics* YEPhysX::_physics = nullptr;
//PxScene* YEPhysX::_scene = nullptr;
//PxMaterial* YEPhysX::_material = nullptr;
//PxPvd* YEPhysX::_pvd = nullptr;
//PxPvdTransport* YEPhysX::_transport = nullptr;

#define PVD_HOST "127.0.0.1"

//PxFilterData CreateFilterData(uint32_t layerMask);

//PxFilterData CreateFilterData(uint32_t layerMask)
//{
//	PxFilterData fd;
//	fd.word0 = layerMask;
//	fd.word1 = 0,
//	fd.word2 = 0;
//	fd.word3 = 0;
//
//	return fd;
//}

YEPhysX::YEPhysX()
{
	YELog("\nCreated Physics instance....");

	actorGlobalPoses = std::vector<XMMATRIX>();
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());
	actorGlobalPoses.push_back(XMMatrixIdentity());

	pulleyJointsList = std::vector<PulleyJoint*>();

	_input = YEInput::GetInstance();

	_collision_listeners = std::list<YEPhysicsColliderListener*>();
}

YEPhysX::~YEPhysX()
{
	//_scene->release();
	//_physics->release();
	//_dispatcher->release();
	//_pvd->release();
	//_transport->release();
	//_foundation->release();
}

void YEPhysX::CreateDefaultPlane()
{
	
}

void YEPhysX::CreateStaticBox(const char* name, YEVector3* pos, YEVector3* size)
{
	
}

void YEPhysX::CreateDynamicSphere(const char* name, YEVector3* pos, yeFloat radius)
{
	
}

void YEPhysX::CreateCustomRigidBody()
{
}

void YEPhysX::AddForceToDynamicRigidBody(const YEVector3& force)
{
}

void YEPhysX::CreateJoint(const YEVector3& pos, const YEVector3& pos1, int numberOfAttached, bool inputPlayer)
{
	
}

void YEPhysX::RotateJointBody()
{
	cpuRot -= 0.03f; cpuRotInc += 0.45; if (cpuRot > 0.95f) cpuRot = 0.95f; if (cpuRotInc > 26.0f) cpuRotInc = 0.0f;
}

bool YEPhysX::MoveJointBody(int dir, yeFloat left, yeFloat right)
{
	yeFloat limitLeft = left;
	yeFloat limitRight = right;

	if (dir == 1) 
		cpuRightDir += 0.03; 
	if (dir == -1)
		cpuRightDir -= 0.03;

	if (cpuRightDir < limitLeft)
	{
		cpuRightDir = limitLeft;

		return true;
	}
	if (cpuRightDir > limitRight)
	{
		cpuRightDir = limitRight;

		return true;
	}

	return false;
}

void YEPhysX::MoveJointBodyToPosition(int dir)
{
	if (dir == 1)
		cpuRightDir += 0.03;
	if (dir == -1)
		cpuRightDir -= 0.03;

	if (cpuRightDir < -2.4f)
		cpuRightDir = -2.4f;
	if (cpuRightDir > 5.0f)
		cpuRightDir = 5.0f;
}

void YEPhysX::MoveKinematicPulleyJointBody(int id, int dir, yeFloat left, yeFloat right)
{
	yeFloat limitLeft = left;
	yeFloat limitRight = right;

	if (dir == 1)
		pulleyJointAttachedBodiesMap[id].rightMoveDir += .05f;
	if (dir == -1)
		pulleyJointAttachedBodiesMap[id].rightMoveDir -= .05f;

	if (pulleyJointAttachedBodiesMap[id].rightMoveDir < limitLeft)
		pulleyJointAttachedBodiesMap[id].rightMoveDir = limitLeft;
	if (pulleyJointAttachedBodiesMap[id].rightMoveDir > limitRight)
		pulleyJointAttachedBodiesMap[id].rightMoveDir = limitRight;
}

void YEPhysX::RotatePulleyJointBody(int id, yeFloat rot, yeFloat rotInc, yeFloat limitRot, yeFloat limitRotInc, yeFloat restart)
{
	pulleyJointAttachedBodiesMap[id].cpuRot += rot; 
	pulleyJointAttachedBodiesMap[id].cpuRotInc += rotInc;

	if (pulleyJointAttachedBodiesMap[id].cpuRot > limitRot) 
		pulleyJointAttachedBodiesMap[id].cpuRot = restart; 

	if(pulleyJointAttachedBodiesMap[id].cpuRotInc > limitRotInc)
		pulleyJointAttachedBodiesMap[id].cpuRotInc = 0.0f;
}

void YEPhysX::ResetRotatePulleyJointBody(int id)
{
	pulleyJointAttachedBodiesMap[id].cpuRot += 0.03f;
	pulleyJointAttachedBodiesMap[id].cpuRotInc -= 0.05f;

	if (pulleyJointAttachedBodiesMap[id].cpuRot > 0.0)
		pulleyJointAttachedBodiesMap[id].cpuRot = 0.0;

	if (pulleyJointAttachedBodiesMap[id].cpuRotInc < 0.0)
		pulleyJointAttachedBodiesMap[id].cpuRotInc = 0.0;
}

void YEPhysX::ResetMovePulleyJointBody(int id)
{
	if (pulleyJointAttachedBodiesMap[id].rightMoveDir > 0.0f)
		pulleyJointAttachedBodiesMap[id].rightMoveDir -= .03f;
	else
		pulleyJointAttachedBodiesMap[id].rightMoveDir += .03f;

	if (pulleyJointAttachedBodiesMap[id].rightMoveDir < 0.0f ||
		pulleyJointAttachedBodiesMap[id].rightMoveDir > 0.0f)
		pulleyJointAttachedBodiesMap[id].rightMoveDir = 0.0f;
}

void YEPhysX::ResetDynamicSphere()
{
}

void YEPhysX::Setup()
{
}

bool YEPhysX::Init()
{
	

	return true;
}

void YEPhysX::PostInit()
{
}

void YEPhysX::Clean()
{
}

void YEPhysX::Simulate(dxDouble deltaTime)
{
	
}


void YEPhysX::RenderCallback()
{
	
}

void YEPhysX::SetKinematicPulleyJointBody(int id)
{
	
}

XMMATRIX YEPhysX::GetGlobalPose(UINT actorID)
{
	return actorGlobalPoses[actorID];
}

void YEPhysX::Attach(YEPhysicsColliderListener* observer)
{
	_collision_listeners.push_back(observer);
}

void YEPhysX::NotifyCollision(const char* actorName)
{
	for (auto& listener : _collision_listeners)
	{
		listener->OnNotify(actorName);
	}
}