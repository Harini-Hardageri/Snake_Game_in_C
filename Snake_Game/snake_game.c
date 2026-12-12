
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

#define COLS 55
#define ROWS 25
#define FOODS 3

#define BASE_SPEED 150
#define SPEED_INCREMENT 5
#define MIN_SPEED 50
#define WINNING_SCORE 100
#define SNAKE_MAX_LEN 256

char board[COLS * ROWS];

int isGameOver = 0;
int isWon = 0;
int quitRequested = 0;
int speed = BASE_SPEED;
int score = 0;

struct SnakePart
{
    int x, y;
};

struct Snake
{
    int length;
    struct SnakePart part[SNAKE_MAX_LEN];
};

struct Snake snake;

struct Food
{
    int x, y;
    int consumed;
};

struct Food food[FOODS];

// Current movement direction
int dirX = 1;
int dirY = 0;

// --------------------------------------------------
// CONSOLE FUNCTIONS
// --------------------------------------------------

void hide_cursor()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(console, &cursorInfo);

    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(console, &cursorInfo);
}

void clear_screen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD position = {0, 0};

    SetConsoleCursorPosition(hConsole, position);
}

// --------------------------------------------------
// BOARD FUNCTIONS
// --------------------------------------------------

void fill_board()
{
    int x, y;

    for (y = 0; y < ROWS; y++)
    {

        for (x = 0; x < COLS; x++)
        {

            if (x == 0 || y == 0 ||
                x == COLS - 1 || y == ROWS - 1)
            {

                board[y * COLS + x] = '#';
            }
            else
            {
                board[y * COLS + x] = ' ';
            }
        }
    }
}

void print_board()
{
    int x, y;

    for (y = 0; y < ROWS; y++)
    {

        for (x = 0; x < COLS; x++)
        {

            putchar(board[y * COLS + x]);
        }

        putchar('\n');
    }

    fflush(stdout);
}

// --------------------------------------------------
// SNAKE FUNCTIONS
// --------------------------------------------------

void draw_snake()
{
    int i;

    for (i = snake.length - 1; i > 0; i--)
    {

        board[snake.part[i].y * COLS +
              snake.part[i].x] = '=';
    }

    board[snake.part[0].y * COLS +
          snake.part[0].x] = '0';
}

void setup_snake()
{
    snake.length = 1;

    snake.part[0].x = COLS / 2;
    snake.part[0].y = ROWS / 2;

    dirX = 1;
    dirY = 0;
}

int position_on_snake(int x, int y)
{
    int i;

    for (i = 0; i < snake.length; i++)
    {

        if (snake.part[i].x == x &&
            snake.part[i].y == y)
        {

            return 1;
        }
    }

    return 0;
}

// --------------------------------------------------
// FOOD FUNCTIONS
// --------------------------------------------------

int position_has_food(int x, int y, int current)
{
    int i;

    for (i = 0; i < FOODS; i++)
    {

        if (i != current && !food[i].consumed)
        {

            if (food[i].x == x &&
                food[i].y == y)
            {

                return 1;
            }
        }
    }

    return 0;
}

int spawn_food(int index)
{
    int x, y;
    int attempts = 0;

    int maxAttempts = (COLS - 2) * (ROWS - 2);

    while (attempts < maxAttempts)
    {

        x = 1 + rand() % (COLS - 2);
        y = 1 + rand() % (ROWS - 2);

        if (!position_on_snake(x, y) &&
            !position_has_food(x, y, index))
        {

            food[index].x = x;
            food[index].y = y;
            food[index].consumed = 0;

            return 1;
        }

        attempts++;
    }

    food[index].consumed = 1;

    return 0;
}

void setup_food()
{
    int i;

    for (i = 0; i < FOODS; i++)
    {

        food[i].consumed = 1;

        spawn_food(i);
    }
}

void draw_food()
{
    int i;

    for (i = 0; i < FOODS; i++)
    {

        if (!food[i].consumed)
        {

            board[food[i].y * COLS +
                  food[i].x] = '+';
        }
    }
}

// --------------------------------------------------
// KEYBOARD FUNCTIONS
// --------------------------------------------------

void change_direction(int dx, int dy)
{
    // Prevent reversing direction
    if (dx == -dirX && dy == -dirY)
    {
        return;
    }

    dirX = dx;
    dirY = dy;
}

// --------------------------------------------------
// PAUSE FUNCTION
// --------------------------------------------------

void pause_game()
{
    int ch;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    COORD pauseStart;

    // Save cursor position before displaying pause message
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    pauseStart = csbi.dwCursorPosition;

    printf("\n\n");
    printf("=======================================================\n");
    printf("                       GAME PAUSED\n");
    printf("=======================================================\n\n");
    printf("                 CURRENT SCORE: %d\n", score);
    printf("                 CURRENT SPEED: %d ms\n\n", speed);
    printf("-------------------------------------------------------\n");
    printf("                 P  -  RESUME GAME\n");
    printf("                 Q  -  QUIT GAME\n");
    printf("-------------------------------------------------------\n");

    fflush(stdout);

    while (1)
    {
        if (kbhit())
        {
            ch = getch();

            if (ch == 'p' || ch == 'P')
            {
                // Return to pause message starting position
                SetConsoleCursorPosition(hConsole, pauseStart);

                // Clear pause message without clearing the board
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");
                printf("                                                        \n");

                fflush(stdout);

                SetConsoleCursorPosition(hConsole, pauseStart);

                return;
            }

            if (ch == 'q' || ch == 'Q')
            {
                quitRequested = 1;
                isGameOver = 1;
                return;
            }
        }

        Sleep(50);
    }
}

// --------------------------------------------------
// READ KEYBOARD INPUT
// --------------------------------------------------

void read_keyboard()
{
    int ch;

    while (kbhit())
    {

        ch = getch();

        // Arrow key handling
        if (ch == 224 || ch == 0)
        {

            ch = getch();

            switch (ch)
            {

            case 72: // Up
                change_direction(0, -1);
                break;

            case 80: // Down
                change_direction(0, 1);
                break;

            case 75: // Left
                change_direction(-1, 0);
                break;

            case 77: // Right
                change_direction(1, 0);
                break;
            }
        }

        else
        {

            switch (ch)
            {

            // UP
            case 'w':
            case 'W':
            case 'u':
            case 'U':
                change_direction(0, -1);
                break;

            // DOWN
            case 's':
            case 'S':
            case 'd':
            case 'D':
                change_direction(0, 1);
                break;

            // LEFT
            case 'a':
            case 'A':
            case 'l':
            case 'L':
                change_direction(-1, 0);
                break;

            // RIGHT
            case 'r':
            case 'R':
                change_direction(1, 0);
                break;

            // PAUSE
            case 'p':
            case 'P':
                pause_game();
                break;

            // QUIT
            case 'q':
            case 'Q':
                quitRequested = 1;
                isGameOver = 1;
                break;
            }
        }

        if (isGameOver)
        {
            return;
        }
    }
}

// --------------------------------------------------
// GAME LOGIC
// --------------------------------------------------

void move_snake()
{
    int newX, newY;
    int i;
    int eating = -1;

    newX = snake.part[0].x + dirX;
    newY = snake.part[0].y + dirY;

    // Check wall collision
    if (newX <= 0 || newX >= COLS - 1 ||
        newY <= 0 || newY >= ROWS - 1)
    {

        isGameOver = 1;
        return;
    }

    // Check whether food is eaten
    for (i = 0; i < FOODS; i++)
    {

        if (!food[i].consumed &&
            food[i].x == newX &&
            food[i].y == newY)
        {

            eating = i;
            break;
        }
    }

    // Check self collision
    int checkLength = snake.length;

    // Exclude tail if it will move away
    if (eating == -1 || snake.length == SNAKE_MAX_LEN)
    {
        checkLength--;
    }

    for (i = 0; i < checkLength; i++)
    {

        if (snake.part[i].x == newX &&
            snake.part[i].y == newY)
        {

            isGameOver = 1;
            return;
        }
    }

    // Handle food consumption
    if (eating != -1)
    {

        // Increase score for each food eaten
        score += 10;

        // Increase speed after every food, up to the speed limit
        if (speed > MIN_SPEED)
        {
            speed -= SPEED_INCREMENT;

            if (speed < MIN_SPEED)
            {
                speed = MIN_SPEED;
            }
        }

        // Grow only if space is available
        if (snake.length < SNAKE_MAX_LEN)
        {

            for (i = snake.length; i > 0; i--)
            {

                snake.part[i] = snake.part[i - 1];
            }

            snake.length++;
        }

        else
        {

            // Maximum length reached
            // Move normally without growing
            for (i = snake.length - 1; i > 0; i--)
            {

                snake.part[i] = snake.part[i - 1];
            }
        }
    }

    else
    {

        // Normal movement
        for (i = snake.length - 1; i > 0; i--)
        {

            snake.part[i] = snake.part[i - 1];
        }
    }

    // Update snake head
    snake.part[0].x = newX;
    snake.part[0].y = newY;

    // Check the winning condition after updating the score and snake
    if (score >= WINNING_SCORE)
    {
        isWon = 1;
        isGameOver = 1;
        return;
    }

    // Respawn exactly one food item after one is eaten
    if (eating != -1)
    {
        if (!spawn_food(eating))
        {
            // No available position remains for another food item
            isWon = 1;
            isGameOver = 1;
        }
    }
}

// --------------------------------------------------
// RESET GAME
// --------------------------------------------------

void reset_game()
{
    isGameOver = 0;
    isWon = 0;
    quitRequested = 0;

    score = 0;
    speed = BASE_SPEED;

    setup_snake();
    setup_food();
}

// --------------------------------------------------
// GAME OVER SCREEN
// --------------------------------------------------

int game_over_screen()
{
    system("cls");

    printf("\n");
    printf("=======================================================\n");

    if (isWon)
    {
        printf("                  CONGRATULATIONS!\n");
        printf("                    YOU WON!\n");
    }
    else
    {
        printf("                    GAME OVER\n");
        printf("                  Better Luck Next Time!\n");
    }

    printf("=======================================================\n");
    printf("\n");
    printf("                 FINAL SCORE: %d\n", score);
    printf("                 FINAL SPEED: %d ms\n", speed);
    printf("\n");
    printf("-------------------------------------------------------\n");
    printf("                 R  -  RESTART GAME\n");
    printf("                 Q  -  QUIT GAME\n");
    printf("-------------------------------------------------------\n");
    printf("\n");

    while (1)
    {
        char choice = getch();

        if (choice == 'r' || choice == 'R')
        {
            system("cls");
            reset_game();
            return 1;
        }
        else if (choice == 'q' || choice == 'Q')
        {
            return 0;
        }
    }
}

// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    srand((unsigned int)time(NULL));

    hide_cursor();

    // Game restart loop
    while (1)
    {

        reset_game();

        // Main game loop
        while (!isGameOver)
        {

            fill_board();

            draw_food();
            draw_snake();

            clear_screen();

            printf("=======================================================\n");
            printf("                       SNAKE GAME\n");
            printf(" Score: %-2d |   Movement Delay: %-2dms |   Goal: %-5d\n",
                   score, speed, WINNING_SCORE);
            printf(" Food on board: %-2d             Points per food: 10\n", FOODS);
            printf("====================================================\n\n");

            print_board();

            printf("\n");
            printf(" Controls: Arrow Keys / W A S D / U D L R\n");
            printf(" P: Pause / Resume       Q: Quit\n");

            read_keyboard();

            if (isGameOver)
            {
                break;
            }

            Sleep(speed);

            move_snake();
        }

        // Quit directly if Q was pressed
        // Handle quit request
        if (quitRequested)
        {
            system("cls");

            printf("\n\n");
            printf("=======================================================\n");
            printf("                       SNAKE GAME\n");
            printf("=======================================================\n\n");
            printf("                       GAME QUIT\n\n");
            printf("-------------------------------------------------------\n");
            printf("                 FINAL SCORE: %d\n", score);
            printf("                 FINAL SPEED: %d ms\n", speed);
            printf("-------------------------------------------------------\n\n");
            printf("                 THANKS FOR PLAYING!\n");
            printf("=======================================================\n");

            getch();
            break;
        }

        // Show Game Over screen
        if (!game_over_screen())
            break;
    }

    return 0;
}
