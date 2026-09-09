#include "ruleset_simple.hpp"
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

    // Create all cards by combining suits and ranks
    for (const auto& suit : suits) {
        for (const auto& rank : ranks) {
            deck.emplace_back(suit, rank);
        }
    }

    return deck;
}

// Static helper function: Returns the numerical rank of a card (for comparisons)
// static: Used only in this file, encapsulates the logic
// rank: Number for comparison
static int rankOf(const Card& c) {
    return c.getRankValue();
}

// Static helper function: Returns the suit of a card
// static: Helper function for internal use
// suit: String (Herz/Karo/Pik/Kreuz)
static const std::string& suitOf(const Card& c) {
    return c.getSuit();
}

// Class HighCardNoFollow: Simple rule where the highest card wins (no suit following required)
// Creates the deck for the game
std::vector<Card> HighCardNoFollow::createDeck() const {
    return makeStandardDeck();
}

// Determines the winner of a trick: The card with the highest rank wins
int HighCardNoFollow::determineTrickWinner(const Trick& t, const GameState&) const {
    int bestPlayer = -1;
    int bestRank = std::numeric_limits<int>::min();

    // Iterate through all played cards in the trick
    for (std::size_t i = 0; i < t.size(); ++i) {
        const auto& entry = t.at(i);
        int r = rankOf(entry.card);
        if (r > bestRank) {
            bestRank = r;
            bestPlayer = entry.playerId;
        }
    }
    return bestPlayer;
}

// Class FollowSuitHighWins: Rule where you must follow suit, highest card in suit wins
// Creates the deck for the game
std::vector<Card> FollowSuitHighWins::createDeck() const {
    return makeStandardDeck();
}

// Checks if a card is allowed to be played: Must follow suit if possible
bool FollowSuitHighWins::isCardAllowed(const Card& c,
                                       int,
                                       const Trick& currentTrick,
                                       const GameState&,
                                       const std::vector<Card>& hand) const {
    if (currentTrick.empty()) return true;  // First card in trick: Always allowed

    const std::string& leadSuit = suitOf(currentTrick.at(0).card);  // Leading suit of the trick

    // Check if the player has cards in the leading suit
    bool hasLeadSuit = false;
    for (const auto& hc : hand) {
        if (suitOf(hc) == leadSuit) {
            hasLeadSuit = true;
            break;
        }
    }

    if (!hasLeadSuit) return true;  // No cards in suit: Any card allowed

    // Must follow suit
    return suitOf(c) == leadSuit;
}

// Determines the winner of a trick: Highest card in the leading suit wins
int FollowSuitHighWins::determineTrickWinner(const Trick& t, const GameState&) const {
    const std::string& leadSuit = suitOf(t.at(0).card);

    int bestPlayer = t.at(0).playerId;
    int bestRank = rankOf(t.at(0).card);

    // Iterate through all played cards, but only in the leading suit
    for (std::size_t i = 1; i < t.size(); ++i) {
        const auto& entry = t.at(i);

        if (suitOf(entry.card) != leadSuit) continue;  // Skip cards of other suits

        int r = rankOf(entry.card);
        if (r > bestRank) {
            bestRank = r;
            bestPlayer = entry.playerId;
        }
    }
    return bestPlayer;
}