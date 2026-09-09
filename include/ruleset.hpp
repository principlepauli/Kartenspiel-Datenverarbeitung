#pragma once
#include <string>
#include <vector>
#include "card.hpp"

class Trick;
struct GameState;

// RuleSet class: Abstract base class defining the rules for a card game.
// Subclasses implement specific game rules (e.g., trick-taking, scoring).
class RuleSet {
public:
    virtual ~RuleSet() = default; // Virtual destructor for proper cleanup in inheritance

    // Returns the name of the rule set (e.g., "Simple Rules")
    virtual std::string name() const = 0;

    // Prints the rules of the game to the console
    virtual void printRules() const = 0;

    // Creates and returns the deck of cards for the game
    virtual std::vector<Card> createDeck() const = 0;

    // Returns the number of cards each player should get based on the number of players
    virtual int cardsPerPlayer(int numPlayers) const = 0;

    // Checks if a specific card can be played by the player in the current trick
    // Parameters: card to check, player index, current trick, game state, player's hand
    virtual bool isCardAllowed(const Card& c,
                               int playerIndex,
                               const Trick& currentTrick,
                               const GameState& state,
                               const std::vector<Card>& playerHand) const = 0;

    // Determines the winner of a completed trick
    // Parameters: the finished trick, current game state
    virtual int determineTrickWinner(const Trick& finishedTrick,
                                     const GameState& state) const = 0;

    // Checks if the game is over (default implementation: true if all cards are played)
    virtual bool isGameOver(const GameState& state) const;

    // Determines the overall game winner (default implementation: player with most tricks)
    virtual int determineGameWinner(const GameState& state) const;
};