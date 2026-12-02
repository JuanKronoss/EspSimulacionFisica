/**
 * Includes
 */

#include "Actor.h"
#include "Component.h"
#include "SpriteRendererComponent.h"
#include "BoxColliderComponent.h"

#include <SFML/Graphics.hpp>

Actor::Actor(const String& _name)
  : m_name(_name)
{}

Actor::Actor(const Transform& _iniTransform)
  : m_transform(_iniTransform)
{
  m_isDirty = true; // Mark the actor as dirty to ensure it gets updated in the first frame
}

Actor::Actor(const String& _name, const Transform& _iniTransform)
  : m_name(_name), m_transform(_iniTransform)
{
  m_isDirty = true; // Mark the actor as dirty to ensure it gets updated in the first frame
}

void
Actor::resetState()
{
  m_transform = m_initialTransform;
  m_isDirty = true; // Mark the actor as dirty to ensure it gets updated in the next frame
  for (const auto& component : m_components) {
    component->setActive(true); // Reactivate all components when resetting the actor's state
  }
}

void
Actor::addTag(const String& tag)
{
  // Check if the tag already exists before adding it
  if (find(m_tags.begin(), m_tags.end(), tag) != m_tags.end()) {
    return; // Tag already exists, do not add it again
  }
  m_tags.push_back(tag);
}

void
Actor::removeTag(const String& tag)
{
  auto it = find(m_tags.begin(), m_tags.end(), tag);
  if (it != m_tags.end()) {
    m_tags.erase(it);
  }
}

void
Actor::setDrawOrder(const int32 drawOrder) const
{
  // Get the SpriteRendererComponent of the actor and set its draw order
  WPtr<SpriteRendererComponent> spriteRenderer = getComponent<SpriteRendererComponent>();
  if (!spriteRenderer.expired()) {
    spriteRenderer.lock()->setDrawOrder(drawOrder);
  }
}

bool
Actor::hasTag(const String& tag) const
{
  return find(m_tags.begin(), m_tags.end(), tag) != m_tags.end();
}

void
Actor::update(const float deltaTime)
{
  // If the actor is not dirty, we can skip the update to save performance
  if (!m_isDirty) {
    return;
  }

  // Update all components of the actor
  for (const auto& component : m_components) {
    component->update(deltaTime);
  }

  //m_isDirty = false;
}

void
Actor::fixedUpdate(const float fixedDeltaTime)
{
  // If the actor is not dirty, we can skip the fixed update to save performance
  if (!m_isDirty) {
    return;
  }
  // Update all components of the actor at a fixed time step
  for (const auto& component : m_components) {
    component->fixedUpdate(fixedDeltaTime);
  }
  //m_isDirty = false;
}

void
Actor::setPosition(const float x, const float y)
{
  m_transform.setPosition(x, y);
  m_isDirty = true;
}

void
Actor::move(const float deltaX, const float deltaY)
{
  m_transform.move(deltaX, deltaY);
  m_isDirty = true;
}

void
Actor::move(const sf::Vector2f& delta)
{
  m_transform.move(delta);
  m_isDirty = true;
}

void
Actor::setScale(const float scaleX, const float scaleY)
{
  m_transform.setScale(scaleX, scaleY);
  m_isDirty = true;
}

void
Actor::scale(const float scaleX, const float scaleY)
{
  m_transform.scale(scaleX, scaleY);
  m_isDirty = true;
}

void
Actor::setRotation(const float rotation)
{
  m_transform.setRotation(rotation);
  m_isDirty = true;
}

void
Actor::rotate(const float deltaRotation)
{
  m_transform.rotate(deltaRotation);
  m_isDirty = true;
}

Transform
Actor::getGlobalTransform() const
{
  if(!m_pParent) {
    return m_transform; // If the actor has no parent, its global transform is its local transform
  }
  // If the actor has a parent, its global transform is the combination of its local transform and its parent's global transform
  Transform globalTransform = m_pParent->getGlobalTransform();
  globalTransform.move(m_transform.getPosition());
  globalTransform.rotate(m_transform.getRotation());
  globalTransform.scale(m_transform.getScale().x, m_transform.getScale().y);
  return globalTransform;
}

Transform
Actor::getLocalTransform() const
{
  return m_transform; // The local transform is simply the actor's own transform
}

void
Actor::onCollisionEnter(const WPtr<Actor> other, const sf::FloatRect& intersection)
{
  if (other.expired()) {
    return; // Do not handle collision with expired actors
  }  
}

void
Actor::onCollisionStay(const WPtr<Actor> other, const sf::FloatRect& intersection)
{
  if (other.expired()) {
    return; // Do not handle collision with expired actors
  }
}

void
Actor::onCollisionExit(const WPtr<Actor> other)
{
  if (other.expired()) {
    return; // Do not handle collision with expired actors
  }
}

bool
Actor::isVisible() const
{
  auto spriteRenderer = getComponent<SpriteRendererComponent>();
  if (!spriteRenderer.expired()) {
    return spriteRenderer.lock()->isActive();
  }
  return false; // If the actor doesn't have a SpriteRendererComponent, we consider it invisible
}

void
Actor::setVisible(const bool isVisible) const
{
  auto spriteRenderer = getComponent<SpriteRendererComponent>();
  if (!spriteRenderer.expired()) {
    spriteRenderer.lock()->setActive(isVisible);
  }
}

void
Actor::toggleActiveCollisions(const bool active) const
{
  auto boxCollider = getComponent<BoxColliderComponent>();
  if (!boxCollider.expired()) {
    boxCollider.lock()->setActive(active);
  }
}

void
Actor::setParent(const WPtr<Actor> pParent, const bool addToParentChildren)
{
  if (pParent.expired()) {
    m_pParent.reset(); // Clear the parent if the provided pointer is expired
    return;
  }
  SPtr<Actor> pParentShared = pParent.lock();
  if (pParentShared.get() == this) {
    throw std::invalid_argument("An actor cannot be its own parent.");
  }
  m_pParent = pParentShared; // Set the new parent
  if (addToParentChildren) {
    pParentShared->addChild(shared_from_this(), false); // Add this actor to the parent's children without setting the parent again
  }
}

void
Actor::addChild(const WPtr<Actor> pChild, const bool setChildParent)
{
  if (pChild.expired()) {
    return; // Do not add expired children
  }
  SPtr<Actor> pChildShared = pChild.lock();
  if (pChildShared.get() == this) {
    throw std::invalid_argument("An actor cannot be its own child.");
  }
  m_pChildren.push_back(pChildShared); // Add the child to the list of children
  if (setChildParent) {
    pChildShared->setParent(shared_from_this(), false); // Set this actor as the parent of the child without adding it again to the children
  }
}

void
Actor::setGlobalPosition(const sf::Vector2f& position)
{
  if (!m_pParent) {
    setPosition(position.x, position.y);
    return;
  }

  const sf::Vector2f parentPosition =
    m_pParent->getGlobalTransform().getPosition();

  setPosition(
    position.x - parentPosition.x,
    position.y - parentPosition.y);
}

void
Actor::setGlobalRotation(const float rotation)
{
  if (!m_pParent) {
    setRotation(rotation);
    return;
  }

  const float parentRotation =
    m_pParent->getGlobalTransform().getRotation();

  setRotation(rotation - parentRotation);
}

