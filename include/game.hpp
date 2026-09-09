#pragma once
#include <memory>
#include <vector>
#include "gamestate.hpp"   // GameState struct to track the current state of the game
#include "ruleset.hpp"    // RuleSet class to define the rules of the game

class RuleSet;
class Player;

// Main game class that manages the overall game flow
class Game {
public:
    // Constructor: takes rules and players
    Game(std::unique_ptr<RuleSet> rules,
         std::vector<std::unique_ptr<Player>> players);

    // Main game loop
    void run();

private:
    // Deal cards to players at start of game
    void setupDeal();
    // Play one round (trick) of the game
    void playOneTrick();
    // Display final scores
    void printScore() const;
    // Pointer to rules, players, and current game state
    std::unique_ptr<RuleSet> rules_;  // Game rules
    std::vector<std::unique_ptr<Player>> players_;  // All players. Pointer used for polymorphism (different player types)
    GameState state_;  // Current game state 
};