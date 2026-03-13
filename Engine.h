//  Engine.h
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include <cmath>
#include <optional>

class GameObject {
public:
    virtual ~GameObject() = default;
};

class DrawableObject : public virtual GameObject {
public:
    virtual void draw(sf::RenderWindow& window) = 0;
};

class UpdatableObject : public virtual GameObject {
public:
    virtual void update(float deltaTime) = 0;
};



class BitmapHandler {
public:
    sf::Texture texture;
    void createBlock(int size, sf::Color color); /// Creates a simple block texture
};

///  Snake game logic
class Player : public DrawableObject, public UpdatableObject {
public:
    // Snake Settings
    int gridSize;           // Size of one square
    float moveTimer;        // Counts time
    float timePerStep;      // How fast the snake moves
    bool isGameOver;

    // Positions 
    sf::Vector2i direction;
    sf::Vector2i foodPos;
    std::vector<sf::Vector2i> body; // List of all body segments

    // Visuals
    sf::Sprite spriteBlock; // One sprite used to draw everything

    Player(const sf::Texture& tex, int gridSize);

    void spawnFood(int windowWidth, int windowHeight);
    void handleInput();
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;
};


//MAIN ENGINE
class Engine {
public:
    int windowWidth;
    int windowHeight;
    std::string windowTitle;
    int frameRateLimit;

    Engine();
    ~Engine();

	//initialize graphics and game settings
    void init();

	//main loop
    void run();

private:
    sf::RenderWindow window;
    sf::Clock gameClock;

    BitmapHandler textureManager;
    Player* mySnake = nullptr; // The Player is now the Snake

    void handleInput();
    void update(float deltaTime);
    void render();
};