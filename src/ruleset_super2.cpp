#include "ruleset_super2.hpp"
#include "trick.hpp"
#include "card.hpp"
#include "gamestate.hpp"

#include <limits>
#include <string>
#include <vector>

// Static helper function: Creates a standard 52-card deck
// static: Visible only in this file to avoid name conflicts
static std::vector<Card> makeStandardDeck() {
    std::vector<Card> deck;

    const std::vector<std::string> suits = {"Herz", "Karo", "Pik", "Kreuz"};
    const std::vector<std::string> ranks = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10",
        "Bube", "Dame", "Koenig", "Ass"
    };

    // Generate all cards by combining suits and ranks
    for (const auto& suit : suits) {
        for (const auto& rank : ranks) {
            deck.emplace_back(suit, rank);
        }
    }

    return deck;
}

// Static helper function: Calculates the "strength" of a card
// Special rules: 2 of Diamonds (Karo) is strongest (1000), 2 of Hearts (Herz) is second (1001)
// Other cards use their rank value
// static: Used only in this file
static int strength(const Card& c) {
    if (c.getRank() == "2" && c.getSuit() == "Karo") return 1000;  // Super strong
    if (c.getRank() == "2" && c.getSuit() == "Herz") return 1001;  // Even stronger

    return c.getRankValue();  // Default: rank value
}

// SuperTwoHighWins class: Rule where specific 2's are super strong; highest strength wins the trick
// Creates the deck for the game
std::vector<Card> SuperTwoHighWins::createDeck() const {
    return makeStandardDeck();
}

// Determines the winner of a trick: Card with highest strength wins
int SuperTwoHighWins::determineTrickWinner(const Trick& t, const GameState&) const {
    int bestPlayer = -1;
    int bestStrength = std::numeric_limits<int>::min();

    // Iterate through all played cards in the trick
    for (std::size_t i = 0; i < t.size(); ++i) {
        const TrickPlay& entry = t.at(i);
        int s = strength(entry.card);
        if (s > bestStrength) {
            bestStrength = s;
            bestPlayer = entry.playerId;
        }
    }
    return bestPlayer;
}