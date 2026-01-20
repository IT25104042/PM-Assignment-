#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Game constants
#define MIN_GRID 5
#define MAX_GRID 15
#define INTEL_REQUIRED 3
#define INITIAL_LIVES 3
#define NUM_WALLS 10
#define NUM_LIVES 3

// Grid symbols
#define EMPTY '.'
#define WALL '#'
#define INTEL 'I'
#define LIFE 'L'
#define EXTRACT 'X'
#define PLAYER1 '@'
#define PLAYER2 '&'
#define PLAYER3 '$'

// Player structure
typedef struct {
    int x, y;
    int lives;
    int intel;
    int active;
    char symbol;
    int is_computer;
} Player;

