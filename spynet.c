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


void create_grid();
void free_grid();
void place_items();
void display_grid();
void display_player_status(int player_nu);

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
}
