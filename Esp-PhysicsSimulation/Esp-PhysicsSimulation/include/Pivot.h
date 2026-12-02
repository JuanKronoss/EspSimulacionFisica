#pragma once

/**
 * Includes
 */

#include "Actor.h"

#include <SFML/Graphics.hpp>

class Pivot : public Actor
{
 public:

  Pivot(WPtr<sf::RenderWindow> _pWindow, const String& _name = "Pivot", const Transform& _iniTransform = Transform());
  ~Pivot() override = default;
  
  /**
   * @brief Resets the state of the Pivot actor to its initial configuration.
   */
  void
  resetState() override;

  void
  update(const float deltaTime) override;

  void
  fixedUpdate(const float fixedDeltaTime) override;

private:

  void
  handleInput();

  float m_moveSpeed = 50.0f; // The speed at which the Pivot moves in response to player input

  SPtr<sf::RenderWindow> m_pWindow; // A shared pointer to the SFML RenderWindow, used for window bounds checking
};
