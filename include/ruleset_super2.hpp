#pragma once
#include "ruleset.hpp"
#include "gamestate.hpp"
#include <iostream>

// SuperTwoHighWins: Simple rules where the highest card wins, but 2 of Hearts and 2 of Diamonds are super strong
class SuperTwoHighWins : public RuleSet {
public:
    // Returns the name of this rule set
    std::string name() const override { return "Die verfluchte Zwei"; }

    // Prints the rules to the console
    void printRules() const override {
        std::cout
            << "- Die hoechste Karte gewinnt den Stich.\n"
            << "- Doch zwei Karten tragen eine dunkle Macht:\n"
            << "  * 2 Herz\n"
            << "  * 2 Karo\n"
            << "- Diese schlagen alle anderen Karten.\n"
            << "- Und 2 Herz besiegt sogar 2 Karo.\n";
    }

    // Creates the deck (implemented in ruleset_super2.cpp)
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

    // Determines trick winner (implemented in ruleset_super2.cpp)
    int determineTrickWinner(const Trick& finishedTrick,
                             const GameState& state) const override;
};