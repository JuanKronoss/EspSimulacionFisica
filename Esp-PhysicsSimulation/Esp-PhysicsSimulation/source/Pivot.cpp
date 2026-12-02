#include "Pivot.h"

#include "RigidBodyComponent.h"
#include "Game.h"

Pivot::Pivot(WPtr<sf::RenderWindow> _pWindow, const String& _name, const Transform& _iniTransform)
  : Actor(_name, _iniTransform)
{
  if (_pWindow.expired()) {
    throw std::invalid_argument("RenderWindow pointer is expired.");
  }
  this->m_pWindow = _pWindow.lock();
}

void
Pivot::resetState()
{
  Actor::resetState();
  // Additional reset logic specific to Pivot can be added here
}

void
Pivot::update(const float deltaTime)
{
  handleInput();

  Actor::update(deltaTime);
  // Additional update logic specific to Pivot can be added here
}

void
Pivot::fixedUpdate(const float fixedDeltaTime)
{
  Actor::fixedUpdate(fixedDeltaTime);
  // Additional fixed update logic specific to Pivot can be added here
}

void
Pivot::handleInput()
{
  auto rigidBody = getComponent<RigidBodyComponent>().lock();

  if (!rigidBody) {
    return; // If the KirbyBall doesn't have a RigidBodyComponent, we can't handle input for movement
  }

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
  {
    rigidBody->applyForce(sf::Vector2f(0.0f, -1.0f) * m_moveSpeed); // Move up
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
  {
    rigidBody->applyForce(sf::Vector2f(-1.0f, 0.0f) * m_moveSpeed); // Move left
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
  {
    rigidBody->applyForce(sf::Vector2f(0.0f, 1.0f) * m_moveSpeed); // Move down
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
  {
    rigidBody->applyForce(sf::Vector2f(1.0f, 0.0f) * m_moveSpeed); // Move right
  }
}