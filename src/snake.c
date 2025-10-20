#include "raylib.h"  
#include <stdio.h>   
#include <math.h>

#define GRID_SIZE 20     // Define the size of the game grid (20x20)
#define TILE_SIZE 20     // Define the size of each tile in pixels (20x20)
#define WINDOW_WIDTH (GRID_SIZE * TILE_SIZE)   // Window width
#define WINDOW_HEIGHT (GRID_SIZE * TILE_SIZE)  // Window height

// Game states (using integers instead of enum)
#define STATE_MENU 0
#define STATE_GAMEPLAY 1
#define STATE_GAME_OVER 2
#define STATE_PAUSE 3

// Define a struct to represent a segment of the snake
typedef struct {
    Vector2 position; // Position of the segment (x, y)
} Segment;

// Define a struct to represent the snake
typedef struct {
    Segment body[400]; // Array of segments (increased max length)
    int length;        // Current length of the snake
    Vector2 direction; // Current direction of movement (x, y)
    float speed;       // Speed of the snake
} Snake;

// Define a struct to represent the food
typedef struct {
    Vector2 position; // Position of the food (x, y)
    Color color;      // Color of the food
} Food;

// Function prototypes
void initialize_game();           // Initialize the game state
void spawn_food();                // Spawn food at a random position
void handle_input(int* gameState);// Handle player input
void update_game(int* gameState); // Update the game state
void draw_game();                 // Draw the game (snake, food, score)
void draw_menu();                 // Draw the main menu
void draw_game_over();            // Draw the game over screen
void draw_pause_menu();           // Draw the pause menu

Snake snake;           // Create a Snake object
Food food;             // Create a Food object
int score = 0;         // Score counter
int high_score = 0;    // High score tracker
int currentState = 0;  // Current game state (starts with menu)
float frameTime = 0.0f;// Time since last frame update
int soundOn = 1;       // Sound toggle (1 = on, 0 = off)

// Function to initialize the game
void initialize_game() {
    // Initialize the snake with 1 segment at the center of the grid
    snake.length = 1;
    snake.body[0].position = (Vector2){GRID_SIZE / 2, GRID_SIZE / 2};
    snake.direction = (Vector2){1, 0}; // Start moving right
    snake.speed = 0.1f;  // Initial speed (seconds per move)

    // Initialize the food at a random position
    food.color = RED;
    spawn_food();
    
    // Reset score
    score = 0;
    
    // Reset frame time
    frameTime = 0.0f;
}

// Function to spawn food at a random position
void spawn_food() {
    // Generate random coordinates for the food within the grid
    food.position = (Vector2){
        GetRandomValue(0, GRID_SIZE - 1), // Random x position
        GetRandomValue(0, GRID_SIZE - 1)  // Random y position
    };

    // Ensure food doesn't spawn on the snake
    for (int i = 0; i < snake.length; i++) {
        if (food.position.x == snake.body[i].position.x &&
            food.position.y == snake.body[i].position.y) {
            spawn_food(); // If food spawns on the snake, retry
            break;
        }
    }
    
    // Randomly change food color for visual variety
    int colorChoice = GetRandomValue(0, 4);
    switch(colorChoice) {
        case 0: food.color = RED; break;
        case 1: food.color = GOLD; break;
        case 2: food.color = ORANGE; break;
        case 3: food.color = MAROON; break;
        case 4: food.color = PINK; break;
    }
}

// Function to handle player input
void handle_input(int* gameState) {
    switch (*gameState) {
        case STATE_MENU:
            // Menu controls
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                initialize_game();
                *gameState = STATE_GAMEPLAY;
            }
            break;
            
        case STATE_GAMEPLAY:
            // Change the snake's direction based on arrow key input
            if (IsKeyPressed(KEY_UP) && snake.direction.y == 0) {
                snake.direction = (Vector2){0, -1}; // Move up
            }
            if (IsKeyPressed(KEY_DOWN) && snake.direction.y == 0) {
                snake.direction = (Vector2){0, 1}; // Move down
            }
            if (IsKeyPressed(KEY_LEFT) && snake.direction.x == 0) {
                snake.direction = (Vector2){-1, 0}; // Move left
            }
            if (IsKeyPressed(KEY_RIGHT) && snake.direction.x == 0) {
                snake.direction = (Vector2){1, 0}; // Move right
            }
            
            // Pause game
            if (IsKeyPressed(KEY_P)) {
                *gameState = STATE_PAUSE;
            }
            break;
            
        case STATE_GAME_OVER:
            // Game over controls
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                *gameState = STATE_MENU;
            }
            break;
            
        case STATE_PAUSE:
            // Pause menu controls
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_SPACE)) {
                *gameState = STATE_GAMEPLAY;
            }
            if (IsKeyPressed(KEY_M)) {
                *gameState = STATE_MENU;
            }
            if (IsKeyPressed(KEY_S)) {
                soundOn = !soundOn;
            }
            break;
    }
}

// Function to update the game state
void update_game(int* gameState) {
    if (*gameState != STATE_GAMEPLAY) return;
    
    // Time-based movement for consistent speed
    frameTime += GetFrameTime();
    if (frameTime < snake.speed) return;
    
    frameTime = 0.0f;

    // Move the snake's body segments
    for (int i = snake.length - 1; i > 0; i--) {
        snake.body[i].position = snake.body[i - 1].position; // Move each segment to the position of the previous segment
    }
    // Move the snake's head based on the current direction
    snake.body[0].position.x += snake.direction.x;
    snake.body[0].position.y += snake.direction.y;

    // Check for collisions with walls
    if (snake.body[0].position.x < 0 || snake.body[0].position.x >= GRID_SIZE ||
        snake.body[0].position.y < 0 || snake.body[0].position.y >= GRID_SIZE) {
        // Update high score if needed
        if (score > high_score) {
            high_score = score;
        }
        *gameState = STATE_GAME_OVER;
    }

    // Check for collisions with itself
    for (int i = 1; i < snake.length; i++) {
        if (snake.body[0].position.x == snake.body[i].position.x &&
            snake.body[0].position.y == snake.body[i].position.y) {
            // Update high score if needed
            if (score > high_score) {
                high_score = score;
            }
            *gameState = STATE_GAME_OVER;
            break;
        }
    }

    // Check for food collision
    if (snake.body[0].position.x == food.position.x &&
        snake.body[0].position.y == food.position.y) {
        snake.length++; // If the snake eats food, increase its length
        score++; // Increase the score
        spawn_food(); // Spawn new food
        
        // Increase speed slightly with each food eaten
        if (snake.speed > 0.05f) {
            snake.speed *= 0.95f;
        }
    }
}

// Function to draw the game
void draw_game() {
    // Draw a grid background
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            DrawRectangleLines(
                i * TILE_SIZE,
                j * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                LIGHTGRAY
            );
        }
    }

    // Draw the snake
    for (int i = 0; i < snake.length; i++) {
        Color snakeColor;
        
        if (i == 0) {
            // Head color (slightly different)
            snakeColor = GREEN;
        } else {
            // Body color
            snakeColor = DARKGREEN;
        }
        
        DrawRectangle(
            snake.body[i].position.x * TILE_SIZE,
            snake.body[i].position.y * TILE_SIZE,
            TILE_SIZE,
            TILE_SIZE,
            snakeColor
        );
        
        // Draw eyes on the head
        if (i == 0) {
            int eyeSize = TILE_SIZE / 5;
            int eyeOffset = TILE_SIZE / 4;
            
            // Determine eye positions based on direction
            int xOffset = snake.direction.x == 0 ? eyeOffset : TILE_SIZE / 2;
            int yOffset = snake.direction.y == 0 ? eyeOffset : TILE_SIZE / 2;
            
            // Left eye
            DrawCircle(
                snake.body[0].position.x * TILE_SIZE + xOffset,
                snake.body[0].position.y * TILE_SIZE + yOffset,
                eyeSize,
                BLACK
            );
            
            // Right eye
            DrawCircle(
                snake.body[0].position.x * TILE_SIZE + (TILE_SIZE - xOffset),
                snake.body[0].position.y * TILE_SIZE + yOffset,
                eyeSize,
                BLACK
            );
        }
    }

    // Draw the food
    DrawRectangle(
        food.position.x * TILE_SIZE,
        food.position.y * TILE_SIZE,
        TILE_SIZE,
        TILE_SIZE,
        food.color
    );

    // Draw the score in top-left corner
    char score_text[50];
    snprintf(score_text, sizeof(score_text), "Score: %d", score);
    DrawText(score_text, 10, 10, 20, BLACK);
    
    // Draw high score in top-right corner
    char highscore_text[50];
    snprintf(highscore_text, sizeof(highscore_text), "High Score: %d", high_score);
    DrawText(highscore_text, WINDOW_WIDTH - MeasureText(highscore_text, 20) - 10, 10, 20, BLACK);
}

// Function to draw the main menu
void draw_menu() {
    ClearBackground(RAYWHITE);
    
    // Draw title
    const char* title = "SNAKE GAME";
    int titleFontSize = 40;
    DrawText(title, (WINDOW_WIDTH - MeasureText(title, titleFontSize)) / 2, WINDOW_HEIGHT / 4, titleFontSize, GREEN);
    
    // Draw instructions
    const char* instructions = "Press ENTER or SPACE to Start";
    int instructionsFontSize = 20;
    DrawText(instructions, (WINDOW_WIDTH - MeasureText(instructions, instructionsFontSize)) / 2, WINDOW_HEIGHT / 2, instructionsFontSize, DARKGREEN);
    
    // Draw controls
    const char* controls = "Use arrow keys to move";
    int controlsFontSize = 20;
    DrawText(controls, (WINDOW_WIDTH - MeasureText(controls, controlsFontSize)) / 2, WINDOW_HEIGHT / 2 + 30, controlsFontSize, DARKGRAY);
    
    // Draw high score
    char highscore_text[50];
    snprintf(highscore_text, sizeof(highscore_text), "High Score: %d", high_score);
    int highscoreFontSize = 20;
    DrawText(highscore_text, (WINDOW_WIDTH - MeasureText(highscore_text, highscoreFontSize)) / 2, WINDOW_HEIGHT / 2 + 70, highscoreFontSize, DARKGRAY);
    
    // Draw animated snake (using sin/cos for animation)
    static float animTime = 0;
    animTime += GetFrameTime();
    
    for (int i = 0; i < 5; i++) {
        float xPos = ((float)WINDOW_WIDTH / 2) + sinf(animTime * 2 + i * 0.5f) * 30;
        float yPos = ((float)WINDOW_HEIGHT * 0.75f) + cosf(animTime * 3 + i * 0.5f) * 20;
        
        DrawRectangle(xPos - TILE_SIZE/2, yPos - TILE_SIZE/2, TILE_SIZE, TILE_SIZE, i == 0 ? GREEN : DARKGREEN);
    }
    
    // Draw footer text
    const char* author = "Created with Raylib";
    DrawText(author, 10, WINDOW_HEIGHT - 30, 15, GRAY);
}

// Function to draw the game over screen
void draw_game_over() {
    ClearBackground(RAYWHITE);
    
    // Draw game over text
    const char* gameOverText = "GAME OVER";
    int gameOverFontSize = 40;
    DrawText(gameOverText, (WINDOW_WIDTH - MeasureText(gameOverText, gameOverFontSize)) / 2, WINDOW_HEIGHT / 3, gameOverFontSize, RED);
    
    // Draw final score
    char finalScoreText[50];
    snprintf(finalScoreText, sizeof(finalScoreText), "Your Score: %d", score);
    int scoreFontSize = 30;
    DrawText(finalScoreText, (WINDOW_WIDTH - MeasureText(finalScoreText, scoreFontSize)) / 2, WINDOW_HEIGHT / 2, scoreFontSize, DARKGRAY);
    
    // Draw high score
    char highScoreText[50];
    snprintf(highScoreText, sizeof(highScoreText), "High Score: %d", high_score);
    DrawText(highScoreText, (WINDOW_WIDTH - MeasureText(highScoreText, scoreFontSize)) / 2, WINDOW_HEIGHT / 2 + 40, scoreFontSize, DARKGREEN);
    
    // Draw restart instructions
    const char* restartText = "Press ENTER to return to Menu";
    int restartFontSize = 20;
    DrawText(restartText, (WINDOW_WIDTH - MeasureText(restartText, restartFontSize)) / 2, WINDOW_HEIGHT * 3/4, restartFontSize, DARKGRAY);
}

// Function to draw the pause menu
void draw_pause_menu() {
    // Semi-transparent background (using a rectangle with color opacity)
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color){255, 255, 255, 200});
    
    // Draw pause text
    const char* pauseText = "GAME PAUSED";
    int pauseFontSize = 40;
    DrawText(pauseText, (WINDOW_WIDTH - MeasureText(pauseText, pauseFontSize)) / 2, WINDOW_HEIGHT / 3, pauseFontSize, DARKGRAY);
    
    // Draw instructions
    const char* resumeText = "Press P or SPACE to Resume";
    int instructionFontSize = 20;
    DrawText(resumeText, (WINDOW_WIDTH - MeasureText(resumeText, instructionFontSize)) / 2, WINDOW_HEIGHT / 2, instructionFontSize, DARKGRAY);
    
    const char* menuText = "Press M to Return to Menu";
    DrawText(menuText, (WINDOW_WIDTH - MeasureText(menuText, instructionFontSize)) / 2, WINDOW_HEIGHT / 2 + 30, instructionFontSize, DARKGRAY);
    
    // Draw sound toggle option
    const char* soundText = soundOn ? "Sound: ON (Press S to toggle)" : "Sound: OFF (Press S to toggle)";
    DrawText(soundText, (WINDOW_WIDTH - MeasureText(soundText, instructionFontSize)) / 2, WINDOW_HEIGHT / 2 + 60, instructionFontSize, DARKGRAY);
    
    // Draw current score
    char scoreText[50];
    snprintf(scoreText, sizeof(scoreText), "Current Score: %d", score);
    DrawText(scoreText, (WINDOW_WIDTH - MeasureText(scoreText, instructionFontSize)) / 2, WINDOW_HEIGHT / 2 + 90, instructionFontSize, DARKGRAY);
}

// Main function
int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Snake Game"); // Initialize the game window
    SetTargetFPS(60); // Set the target FPS to 60 for smoother animations
    
    // Set initial game state to menu
    currentState = STATE_MENU;
    
    // Main game loop
    while (!WindowShouldClose()) { // Continue running until the window is closed
        handle_input(&currentState); // Handle player input
        update_game(&currentState); // Update the game state

        BeginDrawing(); // Start drawing
        
        // Draw differently based on game state
        switch (currentState) {
            case STATE_MENU:
                draw_menu();
                break;
                
            case STATE_GAMEPLAY:
                ClearBackground(RAYWHITE); 
                draw_game();
                break;
                
            case STATE_GAME_OVER:
                draw_game_over();
                break;
                
            case STATE_PAUSE:
                draw_game();  // Draw the game in the background
                draw_pause_menu();  // Draw the pause menu overlay
                break;
        }
        
        EndDrawing(); // End drawing
    }

    CloseWindow(); // Close the game window
    return 0; // Exit the program
}