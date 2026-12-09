#include "engine/physics/PhysicsWorld.h"

#include <algorithm>
#include <thread>

#include <Jolt/Jolt.h>

#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayerInterfaceTable.h>
#include <Jolt/Physics/Collision/BroadPhase/ObjectVsBroadPhaseLayerFilterTable.h>
#include <Jolt/Physics/Collision/ObjectLayerPairFilterTable.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/RotatedTranslatedShape.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>

namespace hw {
namespace {

namespace Layers {
constexpr JPH::ObjectLayer Static = 0;
constexpr JPH::ObjectLayer Moving = 1;
constexpr JPH::uint Count = 2;
} // namespace Layers

JPH::Vec3 toJolt(glm::vec3 v) { return {v.x, v.y, v.z}; }
glm::vec3 toGlm(JPH::Vec3 v) { return {v.GetX(), v.GetY(), v.GetZ()}; }

// Jolt's allocator, factory and type registry are process-wide.
class JoltRuntime {
public:
    JoltRuntime() {
        if (users_++ == 0) {
            JPH::RegisterDefaultAllocator();
            JPH::Factory::sInstance = new JPH::Factory();
            JPH::RegisterTypes();
        }
    }
    ~JoltRuntime() {
        if (--users_ == 0) {
            JPH::UnregisterTypes();
            delete JPH::Factory::sInstance;
            JPH::Factory::sInstance = nullptr;
        }
    }
    JoltRuntime(const JoltRuntime&) = delete;
    JoltRuntime& operator=(const JoltRuntime&) = delete;

private:
    static inline int users_ = 0;
};

} // namespace

struct PhysicsWorld::Impl {
    // Declaration order is construction order; destruction runs in reverse.
    JoltRuntime runtime;
    std::unique_ptr<JPH::TempAllocatorImpl> tempAllocator;
    std::unique_ptr<JPH::JobSystemThreadPool> jobSystem;
    std::unique_ptr<JPH::ObjectLayerPairFilterTable> pairFilter;
    std::unique_ptr<JPH::BroadPhaseLayerInterfaceTable> broadPhaseLayers;
    std::unique_ptr<JPH::ObjectVsBroadPhaseLayerFilterTable> objectVsBroadPhase;
    std::unique_ptr<JPH::PhysicsSystem> system;
    JPH::Ref<JPH::CharacterVirtual> character;

    Impl() {
        tempAllocator = std::make_unique<JPH::TempAllocatorImpl>(10 * 1024 * 1024);
        const int workers = std::max(1, static_cast<int>(std::thread::hardware_concurrency()) - 1);
        jobSystem = std::make_unique<JPH::JobSystemThreadPool>(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, workers);

        pairFilter = std::make_unique<JPH::ObjectLayerPairFilterTable>(Layers::Count);
        pairFilter->EnableCollision(Layers::Moving, Layers::Static);
        pairFilter->EnableCollision(Layers::Moving, Layers::Moving);

        broadPhaseLayers = std::make_unique<JPH::BroadPhaseLayerInterfaceTable>(Layers::Count, Layers::Count);
        broadPhaseLayers->MapObjectToBroadPhaseLayer(Layers::Static, JPH::BroadPhaseLayer(0));
        broadPhaseLayers->MapObjectToBroadPhaseLayer(Layers::Moving, JPH::BroadPhaseLayer(1));

        objectVsBroadPhase = std::make_unique<JPH::ObjectVsBroadPhaseLayerFilterTable>(*broadPhaseLayers, Layers::Count,
                                                                                      *pairFilter, Layers::Count);

        system = std::make_unique<JPH::PhysicsSystem>();
        system->Init(4096, 0, 4096, 4096, *broadPhaseLayers, *objectVsBroadPhase, *pairFilter);
    }
};

PhysicsWorld::PhysicsWorld() : impl_(std::make_unique<Impl>()) {}

PhysicsWorld::~PhysicsWorld() = default;

void PhysicsWorld::addStaticBox(glm::vec3 center, glm::vec3 halfExtents) {
    JPH::BodyCreationSettings settings(new JPH::BoxShape(toJolt(halfExtents)), JPH::RVec3(toJolt(center)),
                                       JPH::Quat::sIdentity(), JPH::EMotionType::Static, Layers::Static);
    impl_->system->GetBodyInterface().CreateAndAddBody(settings, JPH::EActivation::DontActivate);
}

void PhysicsWorld::createCharacter(glm::vec3 feetPosition, float radius, float height) {
    const float cylinderHalfHeight = 0.5f * height - radius;
    JPH::RefConst<JPH::Shape> shape =
        JPH::RotatedTranslatedShapeSettings(JPH::Vec3(0.0f, 0.5f * height, 0.0f), JPH::Quat::sIdentity(),
                                            new JPH::CapsuleShape(cylinderHalfHeight, radius))
            .Create()
            .Get();

    JPH::CharacterVirtualSettings settings;
    settings.mShape = shape;
    settings.mMaxSlopeAngle = JPH::DegreesToRadians(45.0f);
    settings.mSupportingVolume = JPH::Plane(JPH::Vec3::sAxisY(), -radius);
    impl_->character = new JPH::CharacterVirtual(&settings, JPH::RVec3(toJolt(feetPosition)), JPH::Quat::sIdentity(),
                                                 0, impl_->system.get());
}

void PhysicsWorld::step(float dt, const CharacterInput& input) {
    JPH::PhysicsSystem& system = *impl_->system;
    if (JPH::CharacterVirtual* character = impl_->character.GetPtr()) {
        character->UpdateGroundVelocity();
        const JPH::Vec3 up = character->GetUp();
        const JPH::Vec3 groundVelocity = character->GetGroundVelocity();
        const JPH::Vec3 verticalVelocity = up * character->GetLinearVelocity().Dot(up);
        const bool movingTowardGround = (verticalVelocity.GetY() - groundVelocity.GetY()) < 0.1f;

        JPH::Vec3 velocity;
        if (character->GetGroundState() == JPH::CharacterVirtual::EGroundState::OnGround && movingTowardGround) {
            velocity = groundVelocity;
            if (input.jumpSpeed > 0.0f) {
                velocity += up * input.jumpSpeed;
            }
        } else {
            velocity = verticalVelocity;
        }
        velocity += system.GetGravity() * dt;
        velocity += JPH::Vec3(input.horizontalVelocity.x, 0.0f, input.horizontalVelocity.z);
        character->SetLinearVelocity(velocity);

        JPH::CharacterVirtual::ExtendedUpdateSettings updateSettings;
        character->ExtendedUpdate(dt, system.GetGravity(), updateSettings,
                                  system.GetDefaultBroadPhaseLayerFilter(Layers::Moving),
                                  system.GetDefaultLayerFilter(Layers::Moving), {}, {}, *impl_->tempAllocator);
    }
    system.Update(dt, 1, impl_->tempAllocator.get(), impl_->jobSystem.get());
}

glm::vec3 PhysicsWorld::characterPosition() const {
    return impl_->character ? toGlm(JPH::Vec3(impl_->character->GetPosition())) : glm::vec3(0.0f);
}

bool PhysicsWorld::characterOnGround() const {
    return impl_->character &&
           impl_->character->GetGroundState() == JPH::CharacterVirtual::EGroundState::OnGround;
}

} // namespace hw
