#include "Spring.h"

Spring::Spring(const float springConstant,
               const float dampingFactor,
               const float restLength,
               const float minLength,
               const float maxLength,
               const String& _name,
               const Transform& _iniTransform)
  : Actor(_name, _iniTransform),
          m_springConstant(springConstant),
          m_dampingFactor(dampingFactor),
          m_restLength(restLength),
          m_minLength(minLength),
          m_maxLength(maxLength)
{}

void
Spring::resetState()
{
  Actor::resetState();
  // Additional reset logic specific to Spring can be added here
}

void
Spring::update(const float deltaTime)
{
  Actor::update(deltaTime);
  // Additional update logic specific to Spring can be added here 
}

void
Spring::fixedUpdate(const float fixedDeltaTime)
{
  Actor::fixedUpdate(fixedDeltaTime);
  // Additional fixed update logic specific to Spring can be added here
}

sf::Vector2f
Spring::getForce(const sf::Vector2f& pointA,
                 const sf::Vector2f& pointB,
                 const sf::Vector2f& velocityA,
                 const sf::Vector2f& velocityB) const
{
  const sf::Vector2f delta = pointB - pointA;
  const float currentLength = delta.length();

  if (currentLength <= 0.0001f) {
    return sf::Vector2f();
  }
  const sf::Vector2f direction = delta / currentLength;

  float displacement = currentLength - m_restLength;
  // Clamp the displacement to the min and max lengths
  if (currentLength < m_minLength) {
    displacement = m_minLength - m_restLength;
  }
  else if (currentLength > m_maxLength) {
    displacement = m_maxLength - m_restLength;
  }
  //// Calculate the spring force using Hooke's law
  sf::Vector2f force = -m_springConstant * displacement * (direction);
  // Apply damping based on the relative velocity of the two points
  // For simplicity, we assume a relative velocity of zero in this example
  sf::Vector2f relativeVelocity(0.0f, 0.0f); // This should be calculated based on actual velocities
  sf::Vector2f dampingForce = -m_dampingFactor * relativeVelocity;
  return force + dampingForce;

  // Calculate the relative velocity along the spring direction
  //const sf::Vector2f relativeVelocity = velocityB - velocityA;
  //const float velocityAlongSpring = relativeVelocity.dot(direction);

  //const float forceMagnitude = -m_springConstant * displacement -
  //                              m_dampingFactor * velocityAlongSpring;

  //return direction * forceMagnitude;
}
