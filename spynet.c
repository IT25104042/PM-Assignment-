#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>


#define MIN_SIZE 5	// Game constants
#define MAX_SIZE 15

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
int check_win(int player_num);
int count_active_players();
void log_game_state();
void play_game(int part);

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

    play_game(choice);        // Start the game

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

    create_grid();        // Create and setup the grid
    place_items();

        log_file = fopen("game_log.txt", "w");      // Open log file
    if (log_file == NULL) {
        printf("Warning: Could not create log file.\n");
    } else {
        fprintf(log_file, "== SpyNet Game Log ==\n");
        fprintf(log_file, "Grid Size: %d x %d\n", N, N);
        fprintf(log_file, "Number of Players: %d\n\n", num_players);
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

void display_grid() {		// Display the game grid
    printf("\n");

    printf("+");	 // Print top border
    for (int j = 0; j < N; j++)
    {
        printf("---+");
    }
    printf("\n");

    for (int i = 0; i < N; i++)		// Print grid with borders
    {	
        printf("|");
        for (int j = 0; j < N; j++)
       	{
            printf(" %c |", grid[i][j]);
        }
        printf("\n");

        printf("+");		// Print horizontal border after each row
        for (int j = 0; j < N; j++)
       	{
            printf("---+");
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

     printf("\nEnter move (W=Up, A=Left, S=Down, D=Right, Q=Quit): ");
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

int validate_move(int player_num, int new_row, int new_col)        // Validate if move is legal
{

    if (new_row < 0 || new_row >= N || new_col < 0 || new_col >= N)    // Check if out of bounds
    {
        return 0;
    }

    if (grid[new_row][new_col] == WALL)        // Check if moving into a wall
    {
        return 0;
    }

    for (int i = 0; i < num_players; i++)         // Check if moving into another player
    {
        if (i != player_num && players[i].active) {
            if (players[i].row == new_row && players[i].col == new_col)
             {
                return 0;
            }
        }
    }

    return 1;  // Move is valid
}

void move_player(int player_num, int new_row, int new_col)     // Move player to new position
{
    int old_row = players[player_num].row;
    int old_col = players[player_num].col;
    char target = grid[new_row][new_col];


    if (target == INTEL)           // Check what is at the target position
    {
        players[player_num].intel++;
        printf("Intel collected. Total: %d/3\n", players[player_num].intel);
    } else if (target == LIVES)
    {
        players[player_num].lives++;
        printf("Extra life collected. Total: %d\n", players[player_num].lives);
    } else if (target == EXTRACT)
    {

        if (players[player_num].intel >= 3)           // Check if player has all intel
        {
            printf("Player %d reached extraction with all intel.\n", player_num + 1);
        } else {
            printf("Reached extraction without all intel. You're eliminated.\n");
            players[player_num].active = 0;
            grid[old_row][old_col] = EMPTY;
            return;
        }
    }


    grid[old_row][old_col] = EMPTY;       // Update grid - clear old position

        if (target == EXTRACT && players[player_num].intel >= 3)   // If target was extraction and player won, remove them from grid
    {
        players[player_num].active = 0;  // Player won, no longer active
    } else {

        grid[new_row][new_col] = players[player_num].symbol;      // Move player to new position
        players[player_num].row = new_row;
        players[player_num].col = new_col;
    }
}

int check_win(int player_num)     // Check if player has won
{

    if (players[player_num].intel >= 3 && !players[player_num].active)
    {
        return 1;   // Player wins if they have 3 intel and are at extraction (inactive after reaching)
    }
    return 0;
}

int count_active_players()     // Count how many players are still active
{
    int count = 0;
    for (int i = 0; i < num_players; i++) {
        if (players[i].active) count++;
    }
    return count;
}

void log_game_state()      // Log current game state to file
{
    if (log_file == NULL) return;

    fprintf(log_file, "\n-- Game State --\n");


    for (int i = 0; i < N; i++)       // Log grid
    {
        for (int j = 0; j < N; j++)
        {
            fprintf(log_file, "%c", grid[i][j]);
        }
        fprintf(log_file, "\n");
    }

    for (int i = 0; i < num_players; i++)          // Log player status
    {
        fprintf(log_file, "Player %d: Lives=%d, Intel=%d, Active=%d\n",
                i + 1, players[i].lives, players[i].intel, players[i].active);
    }

    fflush(log_file);  // Make sure data is written to file
}

void play_game(int part)   // Main game loop
{
    initialize_game(part);

    int game_over = 0;
    int current_player = 0;
    int winner = -1;

    printf("\n== Game Start ==\n");
    printf("Collect 3 Intel (I) and reach Extraction (X) to win.\n");

    while (!game_over)         // Main game loop
        {

        if (!players[current_player].active)        // Skip inactive players
        {
            current_player = (current_player + 1) % num_players;
            continue;
        }

            if (players[current_player].lives <= 0)        // Check if player has no lives left
            {
            printf("\nPlayer %d has no lives left. Eliminated.\n", current_player + 1);
            players[current_player].active = 0;
            current_player = (current_player + 1) % num_players;
            continue;
            }

        display_grid();         // Display current state
        display_player_status(current_player);

        if (players[current_player].is_computer)       // Get player move (human or computer
        {
            computer_move(current_player);
        } else {
            if (!get_player_input(current_player))     // Player quit
                    {
                current_player = (current_player + 1) % num_players;
                continue;
                    }
                }

         log_game_state();       // Log the game state

        if (check_win(current_player))       // Check if current player won
            {
            winner = current_player;
            game_over = 1;
            break;
            }

            if (players[current_player].lives <= 0)       // Check if player just lost all lives
                {
            printf("\nPlayer %d ran out of lives\n", current_player + 1);
            players[current_player].active = 0;
                }

        int active_count = count_active_players();      // Check if only one player remains (auto-win for multiplayer)
        if (active_count == 0)
            {
            printf("\nAll players eliminated.Game Over.\n");
            game_over = 1;
            } else if (active_count == 1 && num_players > 1)
                {

            for (int i = 0; i < num_players; i++)       // Find the last active player
                {
                if (players[i].active)
                    {
                    winner = i;
                    break;
                    }
                }
            printf("\nOnly one player remains!\n");
            game_over = 1;
        }

            current_player = (current_player + 1) % num_players;    // Move to next player
    }

    printf("\n== GAME OVER ==\n");    // Display final results
    display_grid();

    if (winner >= 0)
        {
        printf("\n** Player %d (%c) Win **\n", winner + 1, players[winner].symbol);
        } else
            {
            printf("\nNo winner - All players eliminated\n");
            }

    if (log_file != NULL)     // Close log file
        {
        fprintf(log_file, "\n== Game Ended ==\n");
        if (winner >= 0)
        {
            fprintf(log_file, "Winner: Player %d\n", winner + 1);
        }
        fclose(log_file);
        printf("\nGame log saved to 'game_log.txt'\n");
    }

    free_grid();    // Free memory
}
