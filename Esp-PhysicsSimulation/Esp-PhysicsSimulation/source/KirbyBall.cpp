#include "KirbyBall.h"

#include "RigidBodyComponent.h"
#include "Pivot.h"
#include "Spring.h"

#include <SFML/Graphics.hpp>

KirbyBall::KirbyBall(WPtr<Pivot> _pPivot, WPtr<Spring> _pSpring, const String& _name, const Transform& _iniTransform)
  : Actor(_name, _iniTransform)
{
  if (_pPivot.expired() || _pSpring.expired()) {
    throw std::invalid_argument("Pivot or Spring pointer is expired.");
  }
  m_pPivot = _pPivot.lock();
  m_pSpring = _pSpring.lock();
}

void
KirbyBall::resetState()
{
  // Reset the position, rotation, scale, and any other relevant properties of the KirbyBall actor
  Actor::resetState();
  // Additional reset logic specific to KirbyBall can be added here
}

void
KirbyBall::update(const float deltaTime)
{
  // Handle player input for movement
  handleInput();
  // Call the base class update to update all components
  Actor::update(deltaTime);
}

void
KirbyBall::fixedUpdate(const float fixedDeltaTime)
{
  auto kirbyRigidBody = getComponent<RigidBodyComponent>().lock();
  // Apply Hooke's law to calculate the spring force and apply it to the KirbyBall actor
  if (kirbyRigidBody && m_pPivot && m_pSpring) {
    const auto& pivotRigidBody = m_pPivot->getComponent<RigidBodyComponent>().lock();
    const sf::Vector2f pivotVelocity = pivotRigidBody ? pivotRigidBody->m_linearVelocity : sf::Vector2f(0.0f, 0.0f);

    const sf::Vector2f pivotPosition = m_pPivot->getTransform().getPosition();
    const sf::Vector2f kirbyPosition = getTransform().getPosition();
    const sf::Vector2f springForce = m_pSpring->getForce(pivotPosition, kirbyPosition, pivotVelocity, kirbyRigidBody->m_linearVelocity);
    // Apply the spring force to the KirbyBall actor's RigidBodyComponent
    kirbyRigidBody->applyForce(springForce);
  }

  // Call the base class fixedUpdate to update all components at a fixed time step
  Actor::fixedUpdate(fixedDeltaTime);
}

void
KirbyBall::handleInput()
{
  //auto rigidBody = getComponent<RigidBodyComponent>().lock();

  //if (!rigidBody) {
  //  return; // If the KirbyBall doesn't have a RigidBodyComponent, we can't handle input for movement
  //}

  //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
  //  sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
  //{
  //  rigidBody->m_linearVelocity.y -= 1.0f * m_moveSpeed; // Move up
  //}
  //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
  //  sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
  //{
  //  rigidBody->m_linearVelocity.x -= 1.0f * m_moveSpeed; // Move left
  //}
  //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
  //  sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
  //{
  //  rigidBody->m_linearVelocity.y += 1.0f * m_moveSpeed; // Move down
  //}
  //if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
  //  sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
  //{
  //  rigidBody->m_linearVelocity.x += 1.0f * m_moveSpeed; // Move right
  //}
}

