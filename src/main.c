#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Define game dimensions
#define WIDTH 100
#define HEIGHT 20

// Ball properties
int ballX, ballY;
int ballDirX = 1, ballDirY = 1;

// Paddle properties
int paddleX;
int paddleWidth = 20;

// Game status
int score = 0;
int level = 1;
int gameOver = 0;
int speed = 100000; // Initial speed in microseconds

// Obstacle properties
int obstacle1X = WIDTH / 3;
int obstacle1Y = HEIGHT / 3;
int obstacle1Width = 40;
int obstacle1Height = 1;

int obstacle2X = 2 * WIDTH / 3;
int obstacle2Y = HEIGHT / 5;
int obstacle2Width = 50;
int obstacle2Height = 1;

// Function to clear the screen
void clearScreen() {
    system("clear");
}

// Function to set terminal to non-blocking mode
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

// Initialize game
void initializeGame() {
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    paddleX = (WIDTH - paddleWidth) / 2;
    score = 0;
    level = 1;
    gameOver = 0;
    speed = 100000;
}

// Draw the game frame
void drawFrame() {
    clearScreen();

    // Draw top border
    for (int i = 0; i < WIDTH; i++)
        printf("\033[1;34m_\033[0m");
    printf("\n");

    // Draw the game area
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1) {
                printf("\033[1;34m|\033[0m"); // Side borders in blue
            } else if (x == ballX && y == ballY) {
                printf("\033[1;33mO\033[0m"); // Ball in yellow
            } else if (y == HEIGHT - 1 && x >= paddleX && x < paddleX + paddleWidth) {
                printf("\033[1;31m=\033[0m"); // Paddle in red
            } else if (level >= 2 && x >= obstacle1X && x < obstacle1X + obstacle1Width &&
                       y >= obstacle1Y && y < obstacle1Y + obstacle1Height) {
                printf("\033[1;35m#\033[0m"); // Obstacle 1 in purple
            } else if (level >= 3 && x >= obstacle2X && x < obstacle2X + obstacle2Width &&
                       y >= obstacle2Y && y < obstacle2Y + obstacle2Height) {
                printf("\033[1;36m@\033[0m"); // Obstacle 2 in cyan
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Draw bottom border
    for (int i = 0; i < WIDTH; i++)
        printf("\033[1;34m*\033[0m");
    printf("\n");

    // Display score and level
    printf("Score: %d  |  Level: %d\n", score, level);
}

// Update game state
void updateGame() {
    // Move the ball
    ballX += ballDirX;
    ballY += ballDirY;

    // Check collision with walls
    if (ballX <= 1 || ballX >= WIDTH - 2) {
        ballDirX = -ballDirX;
    }
    if (ballY <= 0) {
        ballDirY = -ballDirY;
    }

    // Check collision with paddle
    if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + paddleWidth) {
        ballDirY = -ballDirY;
        score++;

        // Level up every 5 points
        if (score % 5 == 0) {
            level++;
            if (speed > 20000) { // Increase speed by reducing delay
                speed -= 20000;
            }

            // Prompt user for next action
            clearScreen();
            printf("\n");
            printf("*****************************************\n");
            printf("*                                       *\n");
            printf("*\033[1;32mLevel %d Reached!\033[0m*\n", level);
            printf("*                                       *\n");
            printf("*    Press '\033[1;33mC\033[0m' to Continue to Next Level*\n");
            printf("*    Press '\033[1;31mS\033[0m' to Stop Playing*\n");
            printf("*                                       *\n");
            printf("*****************************************\n");

            char choice;
            do {
                choice = getchar();
                if (choice == 'S' || choice == 's') {
                    gameOver = 1;
                    return;
                }
            } while (choice != 'C' && choice != 'c');
        }
    }

    // Check collision with obstacle 1 (for level 2 and above)
    if (level >= 2 && ballX >= obstacle1X && ballX < obstacle1X + obstacle1Width &&
        ballY >= obstacle1Y && ballY < obstacle1Y + obstacle1Height) {
        ballDirY = -ballDirY;
    }

    // Check collision with obstacle 2 (for level 3 and above)
    if (level >= 3 && ballX >= obstacle2X && ballX < obstacle2X + obstacle2Width &&
        ballY >= obstacle2Y && ballY < obstacle2Y + obstacle2Height) {
        ballDirY = -ballDirY;
    }

    // Check if the ball hits the bottom
    if (ballY >= HEIGHT) {
        gameOver = 1;
    }
}

// Handle user input
void handleInput() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' || ch == 'A') {
            if (paddleX > 1)
                paddleX -= 2; // Move paddle left more smoothly
        } else if (ch == 'd' || ch == 'D') {
            if (paddleX < WIDTH - paddleWidth - 1)
                paddleX += 2; // Move paddle right more smoothly
        } else if (ch == 'q' || ch == 'Q') {
            gameOver = 1;
        }
    }
}

// Main function
int main() {
    initializeGame();

    while (!gameOver) {
        drawFrame();
        handleInput();
        updateGame();
        usleep(speed); // Control game speed based on level
    }

    // Game over screen
    clearScreen();
    printf("Game Over!\n");
    printf("Final Score: %d\n", score);
    printf("Final Level: %d\n", level);
    printf("Press any key to exit...\n");  
    getchar();

    return 0;
}
  