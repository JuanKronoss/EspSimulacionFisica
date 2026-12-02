#include "Articulation.h"

#include "SpriteRendererComponent.h"

#include <cmath>

Articulation::Articulation(WPtr<sf::RenderWindow> _pWindow, const String& _name, const Transform& _iniTransform)
  : Actor(_name, _iniTransform)
{
  if (_pWindow.expired()) {
    throw std::invalid_argument("RenderWindow pointer is expired.");
  }
  this->m_pWindow = _pWindow.lock();
}

Articulation::~Articulation()
{
  if (s_pDraggedArticulation == this) {
    s_pDraggedArticulation = nullptr;
  }
}

void
Articulation::resetState()
{
  Actor::resetState();

  m_isDragging = false;
  m_dragOffset = sf::Vector2f(0.0f, 0.0f);

  if (s_pDraggedArticulation == this) {
    s_pDraggedArticulation = nullptr;
  }
}

sf::Vector2f
Articulation::normalizeOr(const sf::Vector2f& vector,
                          const sf::Vector2f& fallback)
{
  const float length = vector.length();

  if (length <= 0.0001f) {
    return fallback;
  }

  return vector / length;
}

void
Articulation::setChain(const Vector<SPtr<Articulation>>& chain)
{
  m_chain.clear();
  m_segmentLengths.clear();

  for (const auto& actor : chain) {
    if (actor) {
      m_chain.push_back(actor);
    }
  }

  if (m_chain.size() < 2) {
    m_chain.clear();
    return;
  }

  m_segmentLengths.reserve(m_chain.size() - 1);

  for (size_t index = 0; index + 1 < m_chain.size(); ++index) {
    const sf::Vector2f currentPosition =
      m_chain[index]->getGlobalTransform().getPosition();

    const sf::Vector2f nextPosition =
      m_chain[index + 1]->getGlobalTransform().getPosition();

    const float length =
      (nextPosition - currentPosition).length();

    m_segmentLengths.push_back(length);
  }
}

void
Articulation::solveFABRIK(const sf::Vector2f& target)
{
  if (m_chain.size() < 2 ||
      m_segmentLengths.size() != m_chain.size() - 1)
  {
    return;
  }

  Vector<sf::Vector2f> positions;
  positions.reserve(m_chain.size());

  for (const auto& actor : m_chain) {
    positions.push_back(
      actor->getGlobalTransform().getPosition());
  }

  const sf::Vector2f rootPosition = positions.front();

  float totalLength = 0.0f;

  for (const float length : m_segmentLengths) {
    totalLength += length;
  }

  const float targetDistance =
    (target - rootPosition).length();

  // The target cannot be reached because it is outside
  // the total length of the chain.
  if (targetDistance >= totalLength) {
    const sf::Vector2f direction =
      normalizeOr(target - rootPosition, sf::Vector2f(1.0f, 0.0f));

    positions[0] = rootPosition;

    for (size_t index = 1; index < positions.size(); ++index) {
      positions[index] =
        positions[index - 1] +
        direction * m_segmentLengths[index - 1];
    }
  }
  else {
    for (uint32 iteration = 0;
         iteration < m_fabrikIterations;
         ++iteration)
    {
      // Backward reaching: place the end effector at the target.
      positions.back() = target;

      for (size_t index = positions.size() - 1;
           index > 0;
           --index)
      {
        const size_t parentIndex = index - 1;

        const sf::Vector2f direction = normalizeOr(
          positions[parentIndex] - positions[index],
          sf::Vector2f(1.0f, 0.0f));

        positions[parentIndex] =
          positions[index] +
          direction * m_segmentLengths[parentIndex];
      }

      // Forward reaching: restore the root position.
      positions.front() = rootPosition;

      for (size_t index = 1;
           index < positions.size();
           ++index)
      {
        const size_t parentIndex = index - 1;

        const sf::Vector2f direction = normalizeOr(
          positions[index] - positions[parentIndex],
          sf::Vector2f(1.0f, 0.0f));

        positions[index] =
          positions[parentIndex] +
          direction * m_segmentLengths[parentIndex];
      }

      const float endEffectorError =
        (positions.back() - target).length();

      if (endEffectorError <= m_fabrikTolerance) {
        break;
      }
    }
  }

  for (size_t index = 0; index < m_chain.size(); ++index) {
    m_chain[index]->setGlobalPosition(positions[index]);
  }

  updateChainRotations();
}

void
Articulation::updateChainRotations()
{
  if (m_chain.size() < 2) {
    return;
  }

  for (size_t index = 0;
       index + 1 < m_chain.size();
       ++index)
  {
    const sf::Vector2f currentPosition =
      m_chain[index]->getGlobalTransform().getPosition();

    const sf::Vector2f nextPosition =
      m_chain[index + 1]->getGlobalTransform().getPosition();

    const sf::Vector2f delta =
      nextPosition - currentPosition;

    if (delta.length() <= 0.0001f) {
      continue;
    }

    const float angle =
      std::atan2(delta.y, delta.x) *
      180.0f /
      3.14159265358979323846f;

    m_chain[index]->setGlobalRotation(angle);
  }
}

void
Articulation::handleInput()
{
  if (!m_pWindow) {
    return;
  }

  const bool leftButtonPressed =
    sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

  if (!leftButtonPressed) {
    if (s_pDraggedArticulation == this) {
      s_pDraggedArticulation = nullptr;
    }

    m_isDragging = false;
    return;
  }

  if (s_pDraggedArticulation != nullptr &&
      s_pDraggedArticulation != this)
  {
    return;
  }

  const sf::Vector2i pixelPosition =
    sf::Mouse::getPosition(*m_pWindow);

  const sf::Vector2f worldMousePosition =
    m_pWindow->mapPixelToCoords(pixelPosition);

  auto spriteRenderer =
    getComponent<SpriteRendererComponent>().lock();

  if (!spriteRenderer) {
    return;
  }

  if (!m_isDragging) {
    const sf::FloatRect bounds =
      spriteRenderer->getSprite().getGlobalBounds();

    if (!bounds.contains(worldMousePosition)) {
      return;
    }

    s_pDraggedArticulation = this;
    m_isDragging = true;

    m_dragOffset =
      worldMousePosition -
      getGlobalTransform().getPosition();
  }

  const sf::Vector2f target =
    worldMousePosition - m_dragOffset;

  if (m_chain.size() >= 2) {
    solveFABRIK(target);
  }
  else {
    setGlobalPosition(target);
  }
}

void
Articulation::update(const float deltaTime)
{
  handleInput();
  Actor::update(deltaTime);
}

void
Articulation::fixedUpdate(const float fixedDeltaTime)
{
  Actor::fixedUpdate(fixedDeltaTime);
}

