#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MIN_SIZE 5	// Game constants
#define MAX_SIZE 15
#define INTEL_REQUIRED 3
#define INITIAL_LIVES 3

#define EMPTY '.'	// Grid symbols
#define WALL '#'
#define INTEL 'I'
#define LIVES 'L'
#define EXTRACT 'X'
#define PLAYER1 '@'
#define PLAYER2 '&'
#define PLAYER3 '$'

typedef struct		// Player structure
{
    int row;
    int col;
    int lives;
    int intel;
    int active;
    char symbol;
    int is_computer;
} Player;

// Global variables
char** grid = NULL;    // Dynamically allocated grid
int N;                 // Grid size
Player players[3];     // Array to store up to 3 players
int num_players;       // Number of players in the game
FILE* log_file;        // Log file pointer

void initialize_game(int part);
void create_grid();
void free_grid();
void place_items();
void display_grid();
void display_player_status(int player_nu);
int get_player_input(int player_num);
void computer_move(int player_num);
int validate_move(int player_num, int new_row, int new_col);
void move_player(int player_num, int new_row, int new_col);

int main()
{
    int choice;

    srand(time(NULL));  // Initialize random number generator

      printf("Enter grid size (5-15): ");
    scanf("%d", &N);

    if (N < MIN_SIZE || N > MAX_SIZE)
    {
        printf("Invalid size. Using default size 10.\n");
        N = 10;
    }
   printf("\nSelect game mode:\n");
    printf("1.Single Player\n");
    printf("2.Two Players\n");
    printf("3.Three Players\n");
    printf("Enter choice (1-3): ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("Invalid choice\n");
        return 1;
    }

    return 0;
}

void initialize_game(int part)  // Initialize the game on part
{

    num_players = part;     // Set number of players on part

        for (int i = 0; i < num_players; i++)   // Initialize players
    {
        players[i].lives = 3;
        players[i].intel = 0;
        players[i].active = 1;
        players[i].is_computer = 0; 	// Default to human

        if (i == 0) players[i].symbol = PLAYER1;            // Set symbols
        else if (i == 1) players[i].symbol = PLAYER2;
        else players[i].symbol = PLAYER3;
    }

    if (part == 2) {        //ask if player 2 is computer
        int comp_choice;
        printf("Is Player 2 a computer? (1=Yes, 0=No): ");
        scanf("%d", &comp_choice);
        players[1].is_computer = comp_choice;
    }

        if (part == 3)      //ask which players are computers
    {
        for (int i = 1; i < 3; i++)
        {
            int comp_choice;
            printf("Is Player %d a computer? (1=Yes, 0=No): ", i + 1);
            scanf("%d", &comp_choice);
            players[i].is_computer = comp_choice;
        }
    }

     void create_grid()   // Create grid dynamically

{
    grid = (char**)malloc(N * sizeof(char*));   // Allocate memory for rows

        for (int i = 0; i < N; i++)           // Allocate memory for each row
    {
        grid[i] = (char*)malloc(N * sizeof(char));

               for (int j = 0; j < N; j++)     // Initialize with empty spaces
        {
            grid[i][j] = EMPTY;
        }
    }
}

void free_grid()       // Free dynamically allocated grid memory
{
    for (int i = 0; i < N; i++)
    {
        free(grid[i]);
    }
    free(grid);
}


void place_items()     // Place items and players randomly on grid
{
    int placed;
    int row, col;

    for (int p = 0; p < num_players; p++)          // Place players
    {
        placed = 0;
        while (!placed) {
            row = rand() % N;
            col = rand() % N;
            if (grid[row][col] == EMPTY) {
                grid[row][col] = players[p].symbol;
                players[p].row = row;
                players[p].col = col;
                placed = 1;
            }
        }
    }

    for (int i = 0; i < 3; i++)        // Place 3 Intel items
    {
        placed = 0;
        while (!placed)
        {
            row = rand() % N;
            col = rand() % N;
            if (grid[row][col] == EMPTY)
            {
                grid[row][col] = INTEL;
                placed = 1;
            }
        }
   }

    for (int i = 0; i < 2; i++)          // Place 2 Life items
    {
        placed = 0;
        while (!placed)
        {
            row = rand() % N;
            col = rand() % N;
            if (grid[row][col] == EMPTY)
             {
		grid[row][col] = LIVES;
                placed = 1;
            }
        }
    }


    int num_walls = 3 + rand() % 5;    // Place walls (random number between 3-7)
    for (int i = 0; i < num_walls; i++)
    {
        placed = 0;
        while (!placed)
        {
            row = rand() % N;
            col = rand() % N;
            if (grid[row][col] == EMPTY)
            {
                grid[row][col] = WALL;
                placed = 1;
            }
        }
    }

    placed = 0;         // Place extraction point
    while (!placed)
    {
        row = rand() % N;
        col = rand() % N;
        if (grid[row][col] == EMPTY)
        {
            grid[row][col] = EXTRACT;
            placed = 1;
        }
    }
}

void display_grid()        // Display the game grid
{
    printf("\n");

       for (int i = 0; i < N; i++)    // Print grid with proper spacing for square appearance
    {
        for (int j = 0; j < N; j++)
        {
            printf("%c ", grid[i][j]);  // Space between cells for square look
        }
        printf("\n");
    }
}

void display_player_status(int player_num)             // Display current player's status
{
    printf("\nPlayer %d (%c) Status:\n", player_num + 1, players[player_num].symbol);
    printf("Lives: %d\n", players[player_num].lives);
    printf("Intel Collected: %d/3\n", players[player_num].intel);
}

int get_player_input(int player_num)       // Get input from user
{
    char move;
    int new_row = players[player_num].row;
    int new_col = players[player_num].col;

    printf("\nEnter move (W=Up, D=Left, S=Down, A=Right, Q=Quit): ");
    scanf(" %c", &move);

    if (move >= 'a' && move <= 'z')        // Convert to uppercase
    {
        move = move - 32;
    }

    if (move == 'Q')           // Check if player wants to quit
    {
        players[player_num].active = 0;
        printf("Player %d has quit the game.\n", player_num + 1);
        return 0;
    }

    if (move == 'W') new_row--;
    else if (move == 'S') new_row++;
    else if (move == 'A') new_col--;
    else if (move == 'D') new_col++;
    else {
        printf("Invalid input. You lose 1 life.\n");
        players[player_num].lives--;
        return 1;
    }

    if (validate_move(player_num, new_row, new_col))       // Validate and make the move
    {
        move_player(player_num, new_row, new_col);
    } else {
        printf("Invalid move. You lose 1 life.\n");
        players[player_num].lives--;
    }

    return 1;
}

void computer_move(int player_num)     // Computer makes automaticaly move
{
    int new_row, new_col;
    int valid = 0;
    int attempts = 0;

    printf("\nComputer Player %d is thinking...\n", player_num + 1);

    while (!valid && attempts < 10)           // Try random moves until valid one found (max 10 attempts)
        {
        new_row = players[player_num].row;
        new_col = players[player_num].col;


        int direction = rand() % 4;    // Random direction
        if (direction == 0) new_row--;      // Up
        else if (direction == 1) new_row++; // Down
        else if (direction == 2) new_col--; // Left
        else new_col++;                     // Right

        if (validate_move(player_num, new_row, new_col))
        {
            move_player(player_num, new_row, new_col);
            valid = 1;
            printf("Computer moved.\n");
        }
        attempts++;
    }

    if (!valid)            // If no valid move found, lose a life
    {
        printf("Computer couldn't find valid move. Lost 1 life.\n");
        players[player_num].lives--;
    }
}
}
