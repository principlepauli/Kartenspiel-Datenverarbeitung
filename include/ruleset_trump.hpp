#pragma once
#include "ruleset.hpp"
#include "gamestate.hpp"
#include <string>
#include <vector>

// TrumpfSpiel: Rule set with a random trump suit; trump cards beat others, highest in suit wins
class TrumpfSpiel : public RuleSet {
public:
    // Constructor: Selects a random trump suit
    TrumpfSpiel();

    // Returns the name of this rule set
    std::string name() const override { return "Der Koenigstrumpf"; }

    // Prints the rules to the console (implemented in ruleset_trump.cpp)
    void printRules() const override;

    // Creates the deck (implemented in ruleset_trump.cpp)
    std::vector<Card> createDeck() const override;

    // Returns 5 cards per player
    int cardsPerPlayer(int) const override { return 5; }

    // Checks if card is allowed (implemented in ruleset_trump.cpp)
    bool isCardAllowed(const Card& c,
                       int playerIndex,
                       const Trick& currentTrick,
                       const GameState& state,
                       const std::vector<Card>& playerHand) const override;

    // Determines trick winner (implemented in ruleset_trump.cpp)
    int determineTrickWinner(const Trick& finishedTrick,
                             const GameState& state) const override;

private:
    std::string trumpf_; // The randomly selected trump suit (e.g., "Herz")
};