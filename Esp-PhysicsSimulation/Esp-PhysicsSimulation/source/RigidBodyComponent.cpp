/**
 * Includes
 */

#include "RigidBodyComponent.h"
#include "Actor.h"
#include <cmath>

void
RigidBodyComponent::fixedUpdate(const float fixedDeltaTime)
{
  if (m_pOwner && m_pOwner->isDirty()) {
    // Update the rigid body's position and velocity based on its movement mode
    switch (m_moveMode)
    {
    case MOVEMENT_MODE::kEULER:
    {
      eulerLinearIntegration(fixedDeltaTime);
      break;
    }
    case MOVEMENT_MODE::kVERLET:
    {
      verletLinearIntegration();
      break;
    }
    default:
    {
      eulerLinearIntegration(fixedDeltaTime);
    }
    break;
    }
    m_linearAcceleration = sf::Vector2f();
    m_accumulatedForce = sf::Vector2f();
  }
}

void
RigidBodyComponent::eulerLinearIntegration(float fixedDeltaTime)
{
  const sf::Vector2f gravityForce(0.0f, m_gravityScale * m_mass);

  // Calculate the total force acting on the rigid body
  sf::Vector2f totalForce = m_accumulatedForce + gravityForce;

  // Calculate the linear acceleration based on the total force and mass
  m_linearAcceleration = totalForce / m_mass;

  m_linearVelocity += m_linearAcceleration * fixedDeltaTime;

  // Apply drag
  const float dampingFactor = std::exp(-m_linearDamping * fixedDeltaTime);
  m_linearVelocity *= dampingFactor;
  //m_linearVelocity *= std::pow(m_drag, fixedDeltaTime);

  // Integrate position
  m_pOwner->move(m_linearVelocity * fixedDeltaTime);
}

void
RigidBodyComponent::verletLinearIntegration()
{
}

void
RigidBodyComponent::applyForce(const sf::Vector2f& force)
{
  m_accumulatedForce += force;
}

