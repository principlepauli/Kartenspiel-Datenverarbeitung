#include "game.hpp"
#include "ruleset.hpp"
#include "player.hpp"
#include "gamestate.hpp"
#include "card_pile.hpp"
#include "card.hpp"
#include "trick.hpp"

#include <iostream>
#include <cstdlib>
#include <string>

// Utility to clear console screen
static void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// Wait for user to press Enter
static void waitForEnter(const std::string& msg) {
    std::cout << msg;
    std::string dummy;
    std::getline(std::cin, dummy);   
}

// Game constructor: initialize with rules and players
Game::Game(std::unique_ptr<RuleSet> rules,
           std::vector<std::unique_ptr<Player>> players)
    : rules_(std::move(rules)),
      players_(std::move(players)),
      state_((int)players_.size()) {
    // Set up game state based on rules
    state_.cardsPerPlayer = rules_->cardsPerPlayer(state_.numPlayers);
    state_.leaderIndex = 0;

    // Store player names and types
    for (int i = 0; i < state_.numPlayers; ++i) {
        state_.playerNames[i] = players_[i]->name();
        state_.isHumanPlayer[i] =
            (dynamic_cast<HumanPlayer*>(players_[i].get()) != nullptr);
    }
}

// Deal cards to all players at start of game
void Game::setupDeal() {
    CardPile deck;

    // Create standard 52-card deck
    std::vector<std::string> suits = {"Herz", "Karo", "Pik", "Kreuz"};
    std::vector<std::string> ranks = {
        "2","3","4","5","6","7","8","9","10",
        "Bube","Dame","Koenig","Ass"
    };

    // Add all cards to deck
    for (const auto& suit : suits) {
        for (const auto& rank : ranks) {
            deck.add(Card(suit, rank));
        }
    }

    // Shuffle and deal cards to players
    deck.shuffle();

    for (int i = 0; i < state_.cardsPerPlayer; ++i) {
        for (int p = 0; p < state_.numPlayers; ++p) {
            players_[p]->hand().add(deck.draw());
        }
    }
}

// Play one trick (round) of the game
void Game::playOneTrick() {
    Trick trick;
    int n = state_.numPlayers;

    // Check if there are multiple human players (affects UI)
    int humanCount = 0;
    for (const auto& pl : players_) {
        if (dynamic_cast<HumanPlayer*>(pl.get()) != nullptr) {
            humanCount++;
        }
    }
    bool humanVsHuman = (humanCount >= 2);

    // Each player plays a card in turn
    for (int off = 0; off < n; ++off) {
        int p = (state_.leaderIndex + off) % n;
        bool isHuman = (dynamic_cast<HumanPlayer*>(players_[p].get()) != nullptr);

        // Clear screen for human vs human games
        if (humanVsHuman && isHuman) {
            clearScreen();
        }

        // Let player choose which card to play
        int idx = players_[p]->chooseCardIndex(trick, state_, *rules_, p);

        // Remove card from hand and add to trick
        Card c = players_[p]->hand().removeAt((std::size_t)idx);
        trick.addPlay(p, c);

        // Display what was played
        if (!isHuman) {
            std::cout << players_[p]->name() << " spielt: " << c.toString() << "\n";
        } else {
            std::cout << "\n" << players_[p]->name() << " spielt: " << c.toString() << "\n";

            bool notLastPlayerInTrick = (off + 1 < n);
            if (humanVsHuman && notLastPlayerInTrick) {
                waitForEnter("ENTER druecken, um an den naechsten Spieler zu uebergeben...");
            }
        }
    }

    // Determine who won the trick
    int winner = rules_->determineTrickWinner(trick, state_); 
    state_.tricksWon[winner] += 1;
    state_.trickWinners.push_back(winner);
    state_.leaderIndex = winner;
    state_.trickNumber += 1;

    std::cout << "\n>>> Stich gewonnen von " << players_[winner]->name() << "\n";
    printScore();
}

// Display current score (tricks won by each player)
void Game::printScore() const {
    std::cout << "\n=== Spielstand (Stiche) ===\n";
    for (int i = 0; i < state_.numPlayers; ++i) {
        std::cout << i << ": " << players_[i]->name()
                  << " | Stiche: " << state_.tricksWon[i] << "\n";
    }
}

// Main game loop
void Game::run() {
    // Display game info
    std::cout << "Spiel: " << rules_->name() << "\n";
    rules_->printRules();
    std::cout << "\n";
    
    // Deal cards
    setupDeal();

    // Play tricks until game is over
    try {
        while (!rules_->isGameOver(state_)) {
            std::cout << "\n--- Stich " << (state_.trickNumber + 1) << " ---\n";
            playOneTrick();
        }

        // Announce winner
        int gw = rules_->determineGameWinner(state_);
        std::cout << "\n*** Gewinner: " << players_[gw]->name() << " ***\n";
    }
    catch (const std::exception& e) {
        std::cout << "\n" << e.what() << "\n";
        std::cout << "Das Spiel wurde vorzeitig beendet.\n";
    }
}