#pragma once
#include <vector>
#include <string>

// GameState struct: Represents the current state of the card game.
// It holds information about players, tricks, and game progress.
struct GameState {
    int numPlayers = 0; // Number of players in the game
    int leaderIndex = 0; // Index of the player who leads the current trick
    int trickNumber = 0; // Current trick number (starting from 0)
    int cardsPerPlayer = 0; // Number of cards each player gets at the start (set by rules)

    std::vector<int> tricksWon; // Number of tricks won by each player
    std::vector<int> trickWinners; // Order of winners for each played round
    std::vector<std::string> playerNames; // Names of the players
    std::vector<bool> isHumanPlayer; // Indicates if each player is human (true) or AI (false)

    GameState() = default; // Default constructor: Initializes all members to default values

    // Explicit constructor: Initializes the game state for a given number of players
    explicit GameState(int n)
        : numPlayers(n), // Number of players in the game
          leaderIndex(0), // The player who leads the current round (starts)
          trickNumber(0), // The current round number (starting at 0)
          cardsPerPlayer(0), // The number of cards each player receives at the start (determined by the rules)
          tricksWon(n, 0), // Number of tricks each player has won (initialized to 0)
          trickWinners(), // List of winners for each played round (initially empty)
          playerNames(n), // Names of the players (initially empty, filled later)
          isHumanPlayer(n, false) {} // Human player flags (initially all false, set later)
};