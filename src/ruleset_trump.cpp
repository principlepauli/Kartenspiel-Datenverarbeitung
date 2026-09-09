#include "ruleset_trump.hpp"
#include "trick.hpp"
#include "card.hpp"
#include "gamestate.hpp"

#include <iostream>
#include <random>
#include <string>
#include <vector>




// Constructor: Select random trump suit
TrumpfSpiel::TrumpfSpiel() {
    const std::vector<std::string> suits = {"Herz", "Karo", "Pik", "Kreuz"};

    // Use random device for seeding the RNG
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(0, 3);

    trumpf_ = suits[dist(rng)];
}




// Display rules
void TrumpfSpiel::printRules() const {
    std::cout
        << "- Es gibt eine zufaellige Trumpffarbe: " << trumpf_ << ".\n"
        << "- Die erste Karte bestimmt die Farbe des Stichs.\n"
        << "- Wer die Startfarbe auf der Hand hat, muss sie bedienen.\n"
        << "- Wer nicht bedienen kann, darf jede Karte spielen.\n"
        << "- Sobald Trumpf im Stich liegt, gewinnt der hoechste Trumpf.\n"
        << "- Liegt kein Trumpf im Stich, gewinnt die hoechste Karte der Startfarbe.\n";
}




// Create deck (standard deck)
std::vector<Card> TrumpfSpiel::createDeck() const {
    std::vector<Card> deck;

    const std::vector<std::string> suits = {"Herz", "Karo", "Pik", "Kreuz"};
    const std::vector<std::string> ranks = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10",
        "Bube", "Dame", "Koenig", "Ass"
    };

    // Generate all 52 cards
    for (const auto& suit : suits) {
        for (const auto& rank : ranks) {
            deck.emplace_back(suit, rank);
        }
    }

    return deck;
}



// Is card allowed?
bool TrumpfSpiel::isCardAllowed(const Card& c,
                                int,
                                const Trick& currentTrick,
                                const GameState&,
                                const std::vector<Card>& playerHand) const {

    // First card in trick: everything allowed
    if (currentTrick.empty()) {
        return true;
    }

    const std::string& leadSuit = currentTrick.at(0).card.getSuit();

    // Check if player has the lead suit
    bool hasLeadSuit = false;
    for (const auto& card : playerHand) {
        if (card.getSuit() == leadSuit) {
            hasLeadSuit = true;
            break;
        }
    }

    // If not: everything allowed
    if (!hasLeadSuit) {
        return true;
    }

    // Otherwise: must follow suit
    return c.getSuit() == leadSuit;
}



// Determine trick winner

int TrumpfSpiel::determineTrickWinner(const Trick& finishedTrick,
                                      const GameState&) const {

    const std::string& leadSuit = finishedTrick.at(0).card.getSuit();

    int bestPlayer = finishedTrick.at(0).playerId;
    Card bestCard = finishedTrick.at(0).card;

    // Iterate through each card in the trick
    for (std::size_t i = 1; i < finishedTrick.size(); ++i) {

        const auto& entry = finishedTrick.at(i);
        const Card& currentCard = entry.card;

        bool bestIsTrump = (bestCard.getSuit() == trumpf_);
        bool currentIsTrump = (currentCard.getSuit() == trumpf_);

        // 1. Trump beats non-trump
        if (currentIsTrump && !bestIsTrump) {
            bestCard = currentCard;
            bestPlayer = entry.playerId;
            continue;
        }

        // 2. Trump vs trump: higher rank wins
        if (currentIsTrump && bestIsTrump) {
            if (currentCard.getRankValue() > bestCard.getRankValue()) {
                bestCard = currentCard;
                bestPlayer = entry.playerId;
            }
            continue;
        }

        // 3. Non-trump cannot beat trump
        if (!currentIsTrump && bestIsTrump) {
            continue;
        }

        // From here: no trump involved
        bool bestFollowsLead = (bestCard.getSuit() == leadSuit);
        bool currentFollowsLead = (currentCard.getSuit() == leadSuit);

        // 4. Card follows suit, previous does not
        if (currentFollowsLead && !bestFollowsLead) {
            bestCard = currentCard;
            bestPlayer = entry.playerId;
            continue;
        }

        // 5. Both follow suit: higher rank wins
        if (currentFollowsLead && bestFollowsLead) {
            if (currentCard.getRankValue() > bestCard.getRankValue()) {
                bestCard = currentCard;
                bestPlayer = entry.playerId;
            }
            continue;
        }

        // 6. No relevant card: no change
    }

    return bestPlayer;
}