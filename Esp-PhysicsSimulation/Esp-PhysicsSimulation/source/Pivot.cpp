#include "Pivot.h"

#include "RigidBodyComponent.h"
#include "Game.h"

Pivot::Pivot(WPtr<sf::RenderWindow> m_pWindow, const String& _name, const Transform& _iniTransform)
  : Actor(_name, _iniTransform)
{
  if (m_pWindow.expired()) {
    throw std::invalid_argument("RenderWindow pointer is expired.");
  }
  this->m_pWindow = m_pWindow.lock();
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

  // Warp the Pivot's position to keep it within the window bounds
  sf::Vector2f position = getTransform().getPosition();
  sf::Vector2u windowSize = m_pWindow->getSize();
  
  float halfWidth = 55.0f * 0.5f; // Assuming the Pivot's width is 55 pixels
  float halfHeight = 55.0f * 0.5f; // Assuming the Pivot's height is 55 pixels
  // Check horizontal bounds
  if (position.x < -halfWidth) {
    position.x = static_cast<float>(windowSize.x) + halfWidth;
  }
  else if (position.x > static_cast<float>(windowSize.x) + halfWidth) {
    position.x = -halfWidth;
  }
  // Check vertical bounds
  if (position.y < -halfHeight) {
    position.y = static_cast<float>(windowSize.y) + halfHeight;
  }
  else if (position.y > static_cast<float>(windowSize.y) + halfHeight) {
    position.y = -halfHeight;
  }
  // Update the Pivot's position after applying the warp logic
  getTransform().setPosition(position.x, position.y);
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

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
  {
    rigidBody->m_linearVelocity.y -= 1.0f * m_moveSpeed; // Move up
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
  {
    rigidBody->m_linearVelocity.x -= 1.0f * m_moveSpeed; // Move left
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
  {
    rigidBody->m_linearVelocity.y += 1.0f * m_moveSpeed; // Move down
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
  {
    rigidBody->m_linearVelocity.x += 1.0f * m_moveSpeed; // Move right
  }
}