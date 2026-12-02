#pragma once

/**
 * Includes
 */

#include "Component.h"

#include <SFML/Graphics.hpp>

/**
 * Forward declarations
 */

//class ColliderComponent

/**
 * @brief A component that represents a rigid body for an actor, used for physics simulations.
 */
class RigidBodyComponent : public Component
{
 public:

  /**
   * Default constructor and destructor for the RigidBodyComponent class.
   */

  RigidBodyComponent() = default;
  ~RigidBodyComponent() = default;

  /**
   * Methods
   */

  /**
   * @brief Updates the rigid body component.
   * @param deltaTime The time elapsed since the last update, in seconds.
   */
  void
  update(const float /*deltaTime*/) override {};

  /**
   * @brief Updates the rigid body component at a fixed time step.
   * @param fixedDeltaTime The fixed time step for the update, in seconds.
   */
  void
  fixedUpdate(const float fixedDeltaTime) override;

  /**
   * @brief Performs Euler integration to update the position and velocity of the rigid body based on its current state and the elapsed time.
   * @param fixedDeltaTime The fixed time step for the update, in seconds.
   */
  void
  eulerLinearIntegration(float fixedDeltaTime);

  /**
   * @brief Performs Verlet integration to update the position and velocity of the rigid body based on its current state and the elapsed time.
   */
  void
  verletLinearIntegration();

  /**
   * @brief Applies a force to the rigid body, affecting its acceleration and velocity.
   * @param force The force vector to apply to the rigid body.
   */
  void
  applyForce(const sf::Vector2f& force);

  /**
   * Members
   */

  MOVEMENT_MODE m_moveMode = kEULER; // The movement integration mode used for updating the rigid body's position and velocity

  sf::Vector2f m_linearVelocity = { 0.0f, 0.0f }; // The linear velocity of the rigid body, representing its speed and direction of movement
  sf::Vector2f m_linearAcceleration = { 0.0f, 0.0f }; // The linear acceleration of the rigid body, representing the rate of change of its velocity
  sf::Vector2f m_accumulatedForce = { 0.0f, 0.0f }; // The accumulated force applied to the rigid body, which will be used to calculate its acceleration

  float m_gravityScale = 981.0f; // The scale of gravity applied to the rigid body, allowing for different gravitational effects
  float m_mass = 1.0f; // The mass of the rigid body, which affects how it responds to forces and collisions

  float m_speed = 1.0f; // The speed of the rigid body, which can be used to control its movement
  //float m_drag = 0.98f; // The drag coefficient of the rigid body, which affects how quickly it slows down due to air resistance
  float m_linearDamping = 0.5f; // Higher values stop movement faster

};
