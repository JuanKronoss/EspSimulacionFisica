#pragma once

/**
 * Includes
 */

#include "Actor.h"

#include "Spring.h"

/**
 * Forward declarations
 */

class Spring;
class Pivot;

class KirbyBall : public Actor
{
 public:

  KirbyBall(WPtr<Pivot> _pPivot, WPtr<Spring> _pSpring, const String& _name = "KirbyBall", const Transform& _iniTransform = Transform());

  ~KirbyBall() override = default;

  /**
   * @brief Resets the state of the KirbyBall actor to its initial configuration.
   */
  void
  resetState() override;

  void
  update(const float deltaTime) override;

  void
  fixedUpdate(const float fixedDeltaTime) override;

private:

  /**
   * @brief Handles player input to move the character based on keyboard input.
   */
  void
  handleInput();

  /**
   * Members
   */

  SPtr<Pivot> m_pPivot; // A shared pointer to the Pivot actor that is attached to the KirbyBall
  SPtr<Spring> m_pSpring; // A shared pointer to the Spring actor that is attached to the KirbyBall

  float m_moveSpeed = 1.0f; // The speed at which the KirbyBall moves in response to player input

};
