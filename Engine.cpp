/** \file Engine.cpp*/
#include "Engine.h"



void BitmapHandler::createBlock(int size, sf::Color color) {
    sf::Image img;

    img.resize({ (unsigned)size, (unsigned)size }, color);

    ///a little border effect
    for (unsigned int i = 0; i < (unsigned)size; i++) {
        img.setPixel({ i, 0 }, sf::Color::Black);
        img.setPixel({ 0, i }, sf::Color::Black);
    }

    if (texture.getSize().x == 0) texture.resize({ (unsigned)size, (unsigned)size });
    texture.update(img);
}


/// player (snake) logic
Player::Player(const sf::Texture& tex, int grid) : spriteBlock(tex) {
    gridSize = grid;
    moveTimer = 0.0f;
    timePerStep = 0.15f; // Speed of snake (Lower is faster)
    isGameOver = false;
    direction = { 1, 0 };  // Moving Right

    /// Snake body with a head and two parts
    body.push_back({ 10, 10 }); // Head
    body.push_back({ 9, 10 });
    body.push_back({ 8, 10 });
}

void Player::spawnFood(int w, int h) {
    /// Random grid position
    int cols = w / gridSize;
    int rows = h / gridSize;
    foodPos = { rand() % cols, rand() % rows };
}

void Player::handleInput() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && direction.y == 0) direction = { 0, -1 };
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && direction.y == 0) direction = { 0, 1 };
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && direction.x == 0) direction = { -1, 0 };
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && direction.x == 0) direction = { 1, 0 };
}

void Player::update(float deltaTime) {
    if (isGameOver) return;

    handleInput();

    moveTimer += deltaTime;
    if (moveTimer >= timePerStep) {
        moveTimer = 0.0f;

        /// new Head Position
        sf::Vector2i newHead = body[0] + direction;

        /// Checking Wall Collision
        if (newHead.x < 0 || newHead.x >= 32 || newHead.y < 0 || newHead.y >= 24) {
            isGameOver = true;
            std::cout << "GAME OVER: Hit Wall!" << std::endl;
            return;
        }

        /// Check Self Collision (Game Over)
        for (const auto& part : body) {
            if (part == newHead) {
                isGameOver = true;
                std::cout << "GAME OVER: Bit yourself!" << std::endl;
                return;
            }
        }

        /// Move Snake
        /// Add new head to front
        body.insert(body.begin(), newHead);

        /// Check Food
        if (newHead == foodPos) {
            /// Don't remove tail (so we grow)
            spawnFood(800, 600);
            std::cout << "Score is : " << body.size() << std::endl;
        }
        else {
            /// remove tail to maintain length
            body.pop_back();
        }
    }
}

void Player::draw(sf::RenderWindow& window) {
    /// Draw Food (Red)
    spriteBlock.setColor(sf::Color::Red);
    spriteBlock.setPosition({ (float)foodPos.x * gridSize, (float)foodPos.y * gridSize });
    window.draw(spriteBlock);

    /// Draw Snake Body (Green)
    spriteBlock.setColor(sf::Color::Green);
    for (const auto& part : body) {
        spriteBlock.setPosition({ (float)part.x * gridSize, (float)part.y * gridSize });
        window.draw(spriteBlock);
    }

    /// Draw Dead Snake (Gray) if game over
    if (isGameOver) {
        spriteBlock.setColor(sf::Color(100, 100, 100)); // Gray
        spriteBlock.setPosition({ (float)body[0].x * gridSize, (float)body[0].y * gridSize });
        window.draw(spriteBlock);
    }
}

/// ENGINE IMPLEMENTATION
Engine::Engine() {
    windowWidth = 800;
    windowHeight = 600;
    windowTitle = "Snake Game";
    frameRateLimit = 60;
}

Engine::~Engine() {
    if (mySnake) delete mySnake;
}

void Engine::init() {
    window.create(sf::VideoMode({ (unsigned)windowWidth, (unsigned)windowHeight }), windowTitle);
    window.setFramerateLimit(frameRateLimit);

    /// A texture of size 25 with white color.
    textureManager.createBlock(25, sf::Color::White);

    /// snake player
    mySnake = new Player(textureManager.texture, 25);
    mySnake->spawnFood(windowWidth, windowHeight);

    std::cout << "Snake initialized. Use The arrow keys to move." << std::endl;
}

void Engine::run() {
    while (window.isOpen()) {
        float deltaTime = gameClock.restart().asSeconds();
        handleInput();
        update(deltaTime);
        render();
    }
}

void Engine::handleInput() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) window.close();
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) window.close();

            /// Restart Game logic on 'R'
            if (key->code == sf::Keyboard::Key::R && mySnake) {
                delete mySnake;
                mySnake = new Player(textureManager.texture, 25);
                mySnake->spawnFood(windowWidth, windowHeight);
            }
        }
    }
}

void Engine::update(float deltaTime) {
    if (mySnake) mySnake->update(deltaTime);
}

void Engine::render() {
    window.clear(sf::Color::Black);

    /// Colorful Checkerboard Background
    int gridSize = 25;
    int cols = windowWidth / gridSize;
    int rows = windowHeight / gridSize;

    sf::RectangleShape tile({ (float)gridSize, (float)gridSize });

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            tile.setPosition({ (float)x * gridSize, (float)y * gridSize });

            /// Alternating colors (dark and light blue)
            if ((x + y) % 2 == 0)
                tile.setFillColor(sf::Color(20, 20, 40)); /// Dark
            else
                tile.setFillColor(sf::Color(30, 30, 60)); /// Lighter

            window.draw(tile);
        }
    }

    /// To draw Snake and food
    if (mySnake) mySnake->draw(window);

    window.display();
}