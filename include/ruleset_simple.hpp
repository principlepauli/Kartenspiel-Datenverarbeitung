#pragma once
#include "ruleset.hpp"
#include "gamestate.hpp"
#include <iostream>

// HighCardNoFollow: Simple rules where no suit following is required; highest card wins the trick
class HighCardNoFollow : public RuleSet {
public:
    // Returns the name of this rule set
    std::string name() const override { return "Die Schlacht der farblosen Zahlen"; }

    // Prints the rules to the console
    void printRules() const override {
    std::cout
        << "- Keine Farbe bindet deine Hand.\n"
        << "- Jeder spielt frei.\n"
        << "- Die staerkste Zahl gewinnt den Stich.\n"
        << "- Der Sieger beginnt den naechsten Kampf.\n";
}

    // Creates the deck (implemented in ruleset_simple.cpp)
    std::vector<Card> createDeck() const override;

    // Returns 5 cards per player
    int cardsPerPlayer(int) const override { return 5; }

    // Always allows any card (no restrictions)
    bool isCardAllowed(const Card&,
                       int,
                       const Trick&,
                       const GameState&,
                       const std::vector<Card>&) const override {
        return true;
    }

    // Determines trick winner (implemented in ruleset_simple.cpp)
    int determineTrickWinner(const Trick& finishedTrick,
                             const GameState& state) const override;
};

// FollowSuitHighWins: Simple rules with suit following; highest card in suit wins the trick
class FollowSuitHighWins : public RuleSet {
public:
    // Returns the name of this rule set
    std::string name() const override { return "Der Eid der Farben"; }

    // Prints the rules to the console
    void printRules() const override {
        std::cout << "- Die erste Karte bestimmt die Farbe.\n"
                  << "- Farbzwang: wer die Farbe hat, muss bedienen.\n"
                  << "- Der hoechste Rang dieser Farbe gewinnt.\n";
    }

    // Creates the deck (implemented in ruleset_simple.cpp)
    std::vector<Card> createDeck() const override;

    // Returns 5 cards per player
    int cardsPerPlayer(int) const override { return 5; }

    // Checks if card is allowed (implemented in ruleset_simple.cpp)
    bool isCardAllowed(const Card& c,
                       int playerIndex,
                       const Trick& currentTrick,
                       const GameState& state,
                       const std::vector<Card>& playerHand) const override;

    // Determines trick winner (implemented in ruleset_simple.cpp)
    int determineTrickWinner(const Trick& finishedTrick,
                             const GameState& state) const override;
};