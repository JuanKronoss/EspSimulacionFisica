/**
 * Includes
 */

#include "Game.h"

#include "ResourceManager.h"
#include "PhysicsManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Actor.h"
#include "Pivot.h"
#include "Articulation.h"
#include "Spring.h"
#include "KirbyBall.h"
#include "RigidBodyComponent.h"
#include "SpriteRendererComponent.h"
#include "BoxColliderComponent.h"

Game::Game(const String& title, uint16 windowWidth, uint16 windowHeight, int16 posX, int16 posY)
{
  uint32 style = sf::Style::Titlebar | sf::Style::Close; // Create a window with a title bar and close button, but no resize option
  m_pWindow = make_shared<sf::RenderWindow>(sf::VideoMode({ windowWidth, windowHeight }), title, style);
  //m_pWindow->setPosition({ posX, posY });
  initSystems();
  loadResources();
  loadActors();
}

void
Game::initSystems()
{
  float windowWidth = static_cast<float>(m_pWindow->getSize().x);
  float windowHeight = static_cast<float>(m_pWindow->getSize().y);

  ResourceManager::startUp(); // Start up the ResourceManager module to manage game resources such as textures and sounds
  PhysicsManager::startUp(); // Start up the PhysicsManager module to handle physics calculations and collision detection
  SceneManager::startUp(); // Start up the SceneManager module to manage game scenes and transitions
}

void
Game::shutDownSystems()
{
  ResourceManager::shutDown(); // Shut down the ResourceManager module and free any resources it is using
  PhysicsManager::shutDown(); // Shut down the PhysicsManager module and free any resources it is using
  SceneManager::shutDown(); // Shut down the SceneManager module and free any resources it is using
}

void
Game::loadResources()
{
  // Load textures
  ResourceManager& resMan = ResourceManager::instance();
  resMan.loadTexture("KirbyBall", TEXTURES_PATH + "KirbyBall.png");
  resMan.loadTexture("BlackBall", TEXTURES_PATH + "BlackBall.png");
  resMan.loadTexture("GrayBall", TEXTURES_PATH + "GrayBall.png");
  resMan.loadTexture("Crate", TEXTURES_PATH + "Crate.png");
  resMan.loadTexture("Spring", TEXTURES_PATH + "Spring.png");

}

void
Game::loadActors()
{
  ResourceManager& resMan = ResourceManager::instance();
  SceneManager& sceneMan = SceneManager::instance();
  sceneMan.createScene("TestScene");
  Scene& scene = *sceneMan.getActiveScene();

  // Create and add actors to the scene

  /**Pivot**/
  auto pivotActor = make_shared<Pivot>(m_pWindow, "Pivot");
  // Set the position of the actor to the top center of the window
  float xPos = static_cast<float>(m_pWindow->getSize().x) * 0.5f;
  float yPos = static_cast<float>(m_pWindow->getSize().y) * 0.1f;
  pivotActor->setPosition(xPos, yPos);
  // Set the scale of the actor so it is 55x55 pixels in size
  auto& pivotTexture = resMan.getTexture("BlackBall");
  float scaleX = 55.0f / pivotTexture.getSize().x;
  float scaleY = 55.0f / pivotTexture.getSize().y;
  pivotActor->setScale(scaleX, scaleY);
  // Add a SpriteRendererComponent and RigidBodyComponent to the Pivot actor
  pivotActor->addComponent<SpriteRendererComponent>(pivotTexture);
  pivotActor->addComponent<RigidBodyComponent>();
  auto pivotRigidBody = pivotActor->getComponent<RigidBodyComponent>().lock();
  pivotRigidBody->m_gravityScale = 0.0f;
  pivotRigidBody->m_linearDamping = 2.5f; // Set a high linear damping to reduce movement
  // Add the Pivot actor to the scene
  scene.addActor(pivotActor);

  /**Articulations**/
  auto articulationActor1 = make_shared<Articulation>(m_pWindow,"Articulation1");
  // Set the Pivot actor as the parent of the Articulation actor
  articulationActor1->setParent(pivotActor);
  // Set the position of the actor relative to its parent (Pivot)
  articulationActor1->setPosition(100.0f, 0.0f);
  // Set the scale of the actor so it is 40x40 pixels in size, considering thr parent's scale
  auto& articulationTexture = resMan.getTexture("GrayBall");
  scaleX = 40.0f / articulationTexture.getSize().x;
  scaleY = 40.0f / articulationTexture.getSize().y;
  articulationActor1->setScale(scaleX / pivotActor->getGlobalTransform().getScale().x, scaleY / pivotActor->getGlobalTransform().getScale().y);
  // Add a SpriteRendererComponent to the Articulation actor
  articulationActor1->addComponent<SpriteRendererComponent>(articulationTexture);
  // Add the Articulation actor to the scene
  scene.addActor(articulationActor1);

  auto articulationActor2 = make_shared<Articulation>(m_pWindow, "Articulation2");
  // Set the first Articulation actor as the parent of the second Articulation actor
  articulationActor2->setParent(articulationActor1);
  // Set the position of the actor relative to its parent (Articulation1)
  articulationActor2->setPosition(100.0f, 0.0f);
  // Set the scale of the actor so it is 40x40 pixels in size, considering the parent's scale
  articulationActor2->setScale(scaleX / articulationActor1->getGlobalTransform().getScale().x, scaleY / articulationActor1->getGlobalTransform().getScale().y);
  // Add a SpriteRendererComponent to the second Articulation actor
  articulationActor2->addComponent<SpriteRendererComponent>(articulationTexture);
  // Add the second Articulation actor to the scene
  scene.addActor(articulationActor2);

  auto articulationActor3 = make_shared<Articulation>(m_pWindow, "Articulation3");
  // Set the second Articulation actor as the parent of the third Articulation actor
  articulationActor3->setParent(articulationActor2);
  // Set the position of the actor relative to its parent (Articulation2)
  articulationActor3->setPosition(100.0f, 0.0f);
  // Set the scale of the actor so it is 40x40 pixels in size, considering the parent's scale
  articulationActor3->setScale(scaleX / articulationActor2->getGlobalTransform().getScale().x, scaleY / articulationActor2->getGlobalTransform().getScale().y);
  // Add a SpriteRendererComponent to the third Articulation actor
  articulationActor3->addComponent<SpriteRendererComponent>(articulationTexture);
  // Add the third Articulation actor to the scene
  scene.addActor(articulationActor3);

  auto articulationActor4 = make_shared<Articulation>(m_pWindow, "Articulation4");
  // Set the third Articulation actor as the parent of the fourth Articulation actor
  articulationActor4->setParent(articulationActor3);
  // Set the position of the actor relative to its parent (Articulation3)
  articulationActor4->setPosition(100.0f, 0.0f);
  // Set the scale of the actor so it is 40x40 pixels in size, considering the parent's scale
  articulationActor4->setScale(scaleX / articulationActor3->getGlobalTransform().getScale().x, scaleY / articulationActor3->getGlobalTransform().getScale().y);
  // Add a SpriteRendererComponent to the fourth Articulation actor
  articulationActor4->addComponent<SpriteRendererComponent>(articulationTexture);
  // Add the fourth Articulation actor to the scene
  scene.addActor(articulationActor4);

  auto articulationActor5 = make_shared<Articulation>(m_pWindow, "Articulation5");
  // Set the fourth Articulation actor as the parent of the fifth Articulation actor
  articulationActor5->setParent(articulationActor4);
  // Set the position of the actor relative to its parent (Articulation4)
  articulationActor5->setPosition(100.0f, 0.0f);
  // Set the scale of the actor so it is 40x40 pixels in size, considering the parent's scale
  articulationActor5->setScale(scaleX / articulationActor4->getGlobalTransform().getScale().x, scaleY / articulationActor4->getGlobalTransform().getScale().y);
  // Add a SpriteRendererComponent to the fifth Articulation actor
  articulationActor5->addComponent<SpriteRendererComponent>(articulationTexture);
  // Add the fifth Articulation actor to the scene
  scene.addActor(articulationActor5);

  Vector<SPtr<Articulation>> articulationChain = {
    articulationActor1,
    articulationActor2,
    articulationActor3,
    articulationActor4,
    articulationActor5
  };

  for (const auto& articulation : articulationChain) {
    articulation->setChain(articulationChain);
  }

  /**Spring**/
  auto springActor = make_shared<Spring>();
  // Set the position of the actor to the center of the window
  //xPos = static_cast<float>(m_pWindow->getSize().x) * 0.5f;
  //yPos = static_cast<float>(m_pWindow->getSize().y) * 0.5f;
  //springActor->setPosition(xPos, yPos);
  //// Set the scale of the actor so it is 50x50 pixels in size
  //auto& springTexture = resMan.getTexture("Spring");
  //scaleX = 50.0f / springTexture.getSize().x;
  //scaleY = 50.0f / springTexture.getSize().y;
  //springActor->setScale(scaleX, scaleY);
  //// Add a SpriteRendererComponent to the Spring actor
  //springActor->addComponent<SpriteRendererComponent>(springTexture);
  // Add the Spring actor to the scene
  scene.addActor(springActor);

  /**KirbyBall**/
  // Set the position of the actor to the center of the window
  auto kirbyBallActor = make_shared<KirbyBall>(articulationActor5, springActor);
  xPos = static_cast<float>(m_pWindow->getSize().x) * 0.5f;
  yPos = static_cast<float>(m_pWindow->getSize().y) * 0.65f;
  kirbyBallActor->setPosition(xPos, yPos);
  // Set the scale of the actor so it is 50x50 pixels in size
  auto& kirbyTexture = resMan.getTexture("KirbyBall");
  scaleX = 50.0f / kirbyTexture.getSize().x;
  scaleY = 50.0f / kirbyTexture.getSize().y;
  kirbyBallActor->setScale(scaleX, scaleY);
  // Add a SpriteRendererComponent, BoxColliderComponent, and RigidBodyComponent to the KirbyBall actor
  kirbyBallActor->addComponent<SpriteRendererComponent>(kirbyTexture);
  kirbyBallActor->addComponent<BoxColliderComponent>(sf::Vector2f(0.0f, 0.0f), sf::Vector2f(50.0f, 50.0f));
  kirbyBallActor->addComponent<RigidBodyComponent>();
  auto kirbyRigidBody = kirbyBallActor->getComponent<RigidBodyComponent>().lock();
  kirbyRigidBody->m_gravityScale = 981.0f; // Set gravity scale to simulate gravity
  kirbyRigidBody->m_linearDamping = 0.5f; // Set a lower linear damping to allow for smoother movement
  // Add the KirbyBall actor to the scene
  scene.addActor(kirbyBallActor);

}

void
Game::run()
{
  sf::Clock clock;
  SceneManager& sceneMan = SceneManager::instance();
  PhysicsManager& physicsMan = PhysicsManager::instance();
  while (m_pWindow->isOpen()) {

    sf::Time elapsed = clock.restart();
    float deltaTime = elapsed.asSeconds();

    handleEventsAndInput();

    m_pWindow->clear();

    if (!m_isPaused) {
      // Normal Update
      updateScene(*sceneMan.getActiveScene(), deltaTime);
      physicsMan.handleCollisions(sceneMan.getActiveScene()->getActors());

      // Fixed Update
      static float accumulator = 0.0f;
      accumulator += deltaTime;
      while (accumulator >= FRAME_RATE) {
        fixedUpdateScene(*sceneMan.getActiveScene(), FRAME_RATE);
        physicsMan.handleCollisions(sceneMan.getActiveScene()->getActors());
        accumulator -= FRAME_RATE;
      }
    }

    renderScene(*sceneMan.getActiveScene());
    renderUI();
    sceneMan.getActiveScene()->destroyMarkedActors(); // Destroy any actors that were marked for destruction during the update or collision handling
    m_pWindow->display();

  }
}

void
Game::handleEventsAndInput()
{
  SceneManager& sceneMan = SceneManager::instance();
  while (const Optional<sf::Event> event = m_pWindow->pollEvent()) {

    if (event->is<sf::Event::Closed>()) {
      m_pWindow->close();
    }
    if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {

      if (keyPressed->code == sf::Keyboard::Key::Escape) {
        m_pWindow->close(); // Close the window when 'Escape' is pressed
      }

      if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
          m_isPaused = !m_isPaused; // Toggle pause state when 'P' is pressed
      }

    }

  }
}

void
Game::updateScene(const Scene& scene, const float deltaTime)
{
  for (const auto& actor : scene.getActors()) {
    actor->update(deltaTime);
  }
}

void
Game::fixedUpdateScene(const Scene& scene, const float fixedDeltaTime)
{
  for (const auto& actor : scene.getActors()) {
    actor->fixedUpdate(fixedDeltaTime);
  }
}

void
Game::renderScene(const Scene& scene)
{
  auto actorsInDrawingOrder = scene.getActorsInDrawingOrder();
  for (const auto& actor : actorsInDrawingOrder) {
    WPtr<SpriteRendererComponent> spriteRenderer = actor->getComponent<SpriteRendererComponent>();
    if (!spriteRenderer.expired()) {
      m_pWindow->draw(spriteRenderer.lock()->getSprite());
    }

    //Debug rendering of box colliders
    if (m_isDebugMode) {
      WPtr<BoxColliderComponent> boxCollider = actor->getComponent<BoxColliderComponent>();
      if (!boxCollider.expired()) {
        auto pBoxCollider = boxCollider.lock();
        if (!pBoxCollider->isActive()) {
          continue; // Skip rendering inactive box colliders
        }
        sf::FloatRect bounds = pBoxCollider->getBounds();
        sf::RectangleShape debugShape(sf::Vector2f(bounds.size.x, bounds.size.y));
        debugShape.setPosition(sf::Vector2f(bounds.position.x, bounds.position.y));
        debugShape.setFillColor(sf::Color::Transparent);
        debugShape.setOutlineColor(sf::Color::Green);
        debugShape.setOutlineThickness(1.0f);
        m_pWindow->draw(debugShape);
      }
    }
  }
}

