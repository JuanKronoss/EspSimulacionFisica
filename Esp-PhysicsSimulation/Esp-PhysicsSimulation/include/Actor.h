#pragma once

/**
 * Includes
 */

#include "Prerequisites.h"
#include "Transform.h"

/**
 * Forward declarations
 */

class Component;

/**
 * @brief Base class for all actors in the game.
 */
class Actor : public std::enable_shared_from_this<Actor>
{
 public:
  
  Actor() = default;
  Actor(const String& _name);
  Actor(const Transform& _iniTransform);
  Actor(const String& _name, const Transform& _iniTransform);
  virtual ~Actor() = default;

  /**
   * @brief Resets the actor's state to its initial configuration, including position, rotation, scale, and any other relevant properties.
   * This can be used to restart the actor or return it to a known state after certain events.
   */
  virtual void
  resetState();

  /**
   * @brief Adds a tag to the actor if. Case sensitive.
   * 
   * @param tag The tag to add.
   */
  void
  addTag(const String& tag);

  /**
   * @brief Removes a tag from the actor. Case sensitive.
   * 
   * @param tag The tag to remove.
   */
  void
  removeTag(const String& tag);

  /**
   * @brief Sets the draw order of the actor. Actors with lower draw orders are drawn first.
   * @param drawOrder The new draw order for the actor.
   */
  void
  setDrawOrder(const int32 drawOrder) const;

  /**
   * @brief Checks if the actor has a specific tag. Case sensitive.
   * 
   * @param tag The tag to check for.
   * @return true if the actor has the tag, false otherwise.
   */
  bool
  hasTag(const String& tag) const;

  /**
   * @brief Updates the actor and its components.
   * 
   * @param deltaTime The time elapsed since the last update, in seconds.
   */
  virtual void update(const float deltaTime);

  /**
   * @brief Updates the actor and its components at a fixed time step.
   * 
   * @param fixedDeltaTime The fixed time step for the update, in seconds.
   */
  virtual void fixedUpdate(const float fixedDeltaTime);

  /**
   * @brief Sets the position of the actor.
   * 
   * @param x The x-coordinate of the new position.
   * @param y The y-coordinate of the new position.
   */
  void
  setPosition(const float x, const float y);

  /**
   * @brief Moves the actor by the specified amounts.
   * 
   * @param deltaX The amount to move the actor along the x-axis.
   * @param deltaY The amount to move the actor along the y-axis.
   */
  void
  move(const float deltaX, const float deltaY);

  /**
   * @brief Moves the actor by the specified vector.
   * 
   * @param delta The vector by which to move the actor.
   */
  void
  move(const sf::Vector2f& delta);

  /**
   * @brief Sets the scale of the actor.
   * 
   * @param scaleX The scale factor along the x-axis.
   * @param scaleY The scale factor along the y-axis.
   */
  void
  setScale(const float scaleX, const float scaleY);

  /**
   * @brief Scales the actor by the specified factors.
   * 
   * @param scaleX The scale factor along the x-axis.
   * @param scaleY The scale factor along the y-axis.
   */
  void
  scale(const float scaleX, const float scaleY);

  /**
   * @brief Sets the rotation of the actor.
   * 
   * @param rotation The new rotation in degrees.
   */
  void
  setRotation(const float rotation);

  /**
   * @brief Rotates the actor by the specified amount.
   * 
   * @param deltaRotation The amount to rotate the actor, in degrees.
   */
  void
  rotate(const float deltaRotation);

  /**
   * @brief Gets the global transform of the actor, which includes its position, rotation, and scale in the world space.
   * 
   * @return A reference to the actor's global transform.
   */
  Transform
  getGlobalTransform() const;

  /**
   * @brief Gets the local transform of the actor.
   * 
   * @return A reference to the actor's transform.
   */
  Transform
  getLocalTransform() const;

  /**
   * @brief Called when the actor collides with another actor.
   *
   * @param other The other actor involved in the collision.
   * @param intersection The intersection rectangle of the collision.
   */
  virtual void
  onCollisionEnter(const WPtr<Actor> other, const sf::FloatRect& intersection);

  /**
   * @brief Called when the actor continues to collide with another actor in subsequent frames.
   * 
   * @param other The other actor involved in the collision.
   * @param intersection The intersection rectangle of the collision.
   */
  virtual void
  onCollisionStay(const WPtr<Actor> other, const sf::FloatRect& intersection);

  /**
   * @brief Called when the actor stops colliding with another actor.
   * 
   * @param other The other actor involved in the collision.
   */
  virtual void
  onCollisionExit(const WPtr<Actor> other);

  /**
   * @brief Checks if the actor is currently active, meaning it should be updated and participate in the game logic.
   * 
   * @return true if the actor is active, false otherwise.
   */
  inline bool
  isActive() const
  {
    return m_isActive;
  }

  /**
   * @brief Sets whether the actor is active and should be updated and participate in the game logic.
   * 
   * @param isActive true to make the actor active, false to make it inactive.
   */
  inline void
  setActive(const bool isActive)
  {
    m_isActive = isActive;
  }

  /**
   * @brief Checks if the actor is currently visible.
   * 
   * @return true if the actor is visible, false otherwise.
   */
  bool
  isVisible() const;

  /**
   * @brief Sets the visibility of the actor.
   * 
   * @param isVisible true to make the actor visible, false to make it invisible.
   */ 
  void
  setVisible(const bool isVisible) const;
  
  /**
   * @brief Sets whether the actor's collision components are active and should participate in collision detection.
   * 
   * @param active true to make the actor's collision components active, false to make them inactive.
   */
  void
  toggleActiveCollisions(const bool active) const;

  /**
   * @brief Checks if the actor is dirty, meaning it has been modified and may need to be updated or redrawn.
   * 
   * @return true if the actor is dirty, false otherwise.
   */
  inline bool
  isDirty() const
  {
    return m_isDirty;
  }

  /**
   * @brief Marks the actor to be destroyed at the end of the current frame.
   * This allows for safe destruction of actors without immediately removing them from memory,
   * which can prevent issues with dangling pointers during updates or collisions.
   */
  inline void
  markForDestruction()
  {
    m_toBeDestroyed = true;
  }

  /**
   * @brief Checks if the actor is marked to be destroyed at the end of the current frame.
   * 
   * @return true if the actor is marked for destruction, false otherwise.
   */
  inline bool
  toBeDestroyed() const
  {
    return m_toBeDestroyed;
  }

  /**
   * @brief Adds a component to the actor.
   * 
   * @tparam T The type of the component to add.
   * @param args The arguments to forward to the component's constructor.
   * @return A weak pointer to the added component.
   */
  template <typename T = Component, typename... Args>
  WPtr<T>
  addComponent(Args&&... args)
  {
    static_assert(IsBaseOf<Component, T>::value, "T must be a subclass of Component");
    SPtr<T> component = make_shared<T>(forward<Args>(args)...);
    m_components.push_back(component);
    component->setOwner(this);
    return component;
  }

  /**
   * @brief Gets a component of the specified type.
   * 
   * @tparam T The type of the component to get.
   * @return A weak pointer to the component, or an empty weak pointer if not found.
   */
  template <typename T = Component>
  WPtr<T>
  getComponent() const
  {
    static_assert(IsBaseOf<Component, T>::value, "T must be a subclass of Component");
    for (const auto& component : m_components) {
      SPtr<T> castedComponent = dynamic_pointer_cast<T>(component);
      if (castedComponent) {
        return castedComponent;
      }
    }
    return WPtr<T>();
  }

  /**
   * @brief Gets the name of the actor.
   * 
   * @return A reference to the name of the actor.
   */
  inline const String&
  getName() const
  {
    return m_name;
  }

  /**
   * @brief Sets the parent actor of this actor, establishing a hierarchical relationship.
   * 
   * @param pParent A weak pointer to the parent actor.
   * @param addToParentChildren If true, adds this actor to the parent's list of children. Default is true.
   */
  void
  setParent(const WPtr<Actor> pParent, const bool addToParentChildren = true);

  /**
   * @brief Adds a child actor to this actor, establishing a hierarchical relationship.
   * 
   * @param pChild A weak pointer to the child actor.
   * @param setChildParent If true, sets this actor as the parent of the child. Default is true.
   */
  void
  addChild(const WPtr<Actor> pChild, const bool setChildParent = true);

  /**
   * @brief Sets the global position of the actor, taking into account its parent's transform if it has one.
   * 
   * @param position The new global position of the actor.
   */
  void
  setGlobalPosition(const sf::Vector2f& position);

  /**
   * @brief Sets the global scale of the actor, taking into account its parent's transform if it has one.
   * 
   * @param scale The new global scale of the actor.
   */
  void
  setGlobalRotation(const float rotation);
  
 protected:
  
  String m_name = "Actor"; // The name of the actor
  Transform m_initialTransform; // The initial transform of the actor, used for resetting the actor's state
  Transform m_transform;
  Vector<SPtr<Component>> m_components;
  Vector<String> m_tags;

  SPtr<Actor> m_pParent; // A shared pointer to the parent actor, if any
  Vector<SPtr<Actor>> m_pChildren; // A vector of shared pointers to the child actors, if any

  bool m_isActive = true; // Whether the actor is active and should be updated
  bool m_isDirty = false;
  bool m_toBeDestroyed = false; // Flag to indicate whether the actor should be destroyed at the end of the current frame

};
