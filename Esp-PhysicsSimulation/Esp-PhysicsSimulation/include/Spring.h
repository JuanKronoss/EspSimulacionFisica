#pragma once

/**
 * Includes
 */

#include "Actor.h"

#include <SFML/Graphics.hpp>

class Spring : public Actor
{
 public:

  Spring(const float springConstant = 100.0f,
         const float dampingFactor = 3.0f,
         const float restLength = 200.0f,
         const float minLength = 5.0f,
         const float maxLength = 400.0f,
         const String& _name = "Spring",
         const Transform& _iniTransform = Transform());

  ~Spring() override = default;

  /**
   * @brief Resets the state of the Spring actor to its initial configuration.
   */
  void
  resetState() override;

  void
  update(const float deltaTime) override;

  void
  fixedUpdate(const float fixedDeltaTime) override;

  sf::Vector2f
  getForce(const sf::Vector2f& pointA,
           const sf::Vector2f& pointB,
           const sf::Vector2f& velocityA,
           const sf::Vector2f& velocityB) const;

private:

  /**
   * Members
   */

  float m_springConstant; // The spring constant (k) that determines the stiffness of the spring
  float m_dampingFactor; // The damping factor that reduces oscillations over time
  float m_restLength; // The rest length of the spring when no forces are applied
  float m_minLength; // The minimum length the spring can be compressed to
  float m_maxLength; // The maximum length the spring can be stretched to
};
