#pragma once

/**
 * Includes
 */

#include "Actor.h"

#include <SFML/Graphics.hpp>

class Articulation : public Actor
{
 public:

  Articulation(WPtr<sf::RenderWindow> _pWindow,
               const String& _name = "Articulation",
               const Transform& _iniTransform = Transform());

  ~Articulation() override;

  /**
   * @brief Resets the state of the Articulation actor to its initial configuration.
   */
  void
  resetState() override;

  void
  update(const float deltaTime) override;

  void
  fixedUpdate(const float fixedDeltaTime) override;

  void
  setChain(const Vector<SPtr<Articulation>>& chain);

  void
  solveFABRIK(const sf::Vector2f& target);

 private:

  void
  handleInput();

  static sf::Vector2f
  normalizeOr(const sf::Vector2f& vector,
              const sf::Vector2f& fallback);

  void
  updateChainRotations();

  /**
   * Members
   */

  SPtr<sf::RenderWindow> m_pWindow;

  bool m_isDragging = false;

  sf::Vector2f m_dragOffset;

  Vector<SPtr<Actor>> m_chain;

  Vector<float> m_segmentLengths;

  float m_fabrikTolerance = 0.5f;

  uint32 m_fabrikIterations = 10;

  inline static Articulation* s_pDraggedArticulation = nullptr; // Static pointer to the currently dragged articulation
};
