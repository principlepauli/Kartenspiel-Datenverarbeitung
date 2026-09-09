#include "player.hpp"
#include "card_pile.hpp"
#include "card.hpp"
#include "trick.hpp"
#include "ruleset.hpp"
#include "gamestate.hpp"

#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <string>

// Exception thrown when user wants to quit the game
struct QuitGameException : public std::exception {
    const char* what() const noexcept override {
        return "Spiel wurde beendet.";
    }
};

// Player constructor: initialize with name and empty hand
Player::Player(std::string name)
    : name_(std::move(name)), hand_(std::make_unique<CardPile>()) {}

Player::~Player() = default;

// Getters for name and hand
const std::string& Player::name() const { return name_; }
CardPile& Player::hand() { return *hand_; }
const CardPile& Player::hand() const { return *hand_; }

// Helper: convert card pile to vector for easier manipulation. 
static std::vector<Card> handToVector(const CardPile& pile) {
    std::vector<Card> v;
    v.reserve(pile.size());

    for (std::size_t i = 0; i < pile.size(); ++i) {
        v.push_back(pile.at(i));
    }
    return v;
}

// Display the current trick (cards played so far)
static void printCurrentTrick(const Trick& trick, const GameState& state) {
    if (trick.empty()) {
        std::cout << "Aktueller Stich: (leer)\n";
        return;
    }

    std::cout << "Aktueller Stich:\n";
    for (std::size_t i = 0; i < trick.size(); ++i) {
        const auto& e = trick.at(i);
        std::cout << "  " << state.playerNames[e.playerId]
                  << ": " << e.card.toString() << "\n";
    }
}

// Display current score (tricks won)
static void printScore(const GameState& state) {
    std::cout << "Spielstand:\n";
    for (int i = 0; i < state.numPlayers; ++i) {
        std::cout << "  " << state.playerNames[i]
                  << ": " << state.tricksWon[i] << " Stich(e)\n";
    }
}

// Display history of previous rounds
static void printRoundHistory(const GameState& state) {
    if (state.trickWinners.empty()) {
        std::cout << "Bisherige Runden: noch keine beendet\n";
        return;
    }

    std::cout << "Bisherige Runden:\n";
    for (std::size_t i = 0; i < state.trickWinners.size(); ++i) {
        int winnerIndex = state.trickWinners[i];
        std::cout << "  Runde " << (i + 1)
                  << " gewonnen von " << state.playerNames[winnerIndex] << "\n";
    }
}

// Display player's hand with allowed cards marked
static void printHand(const std::vector<Card>& handVec,
                      const std::vector<bool>& allowed) {
    std::cout << "\nDeine Hand (Index : Karte)  [OK = erlaubt]\n";

    for (std::size_t i = 0; i < handVec.size(); ++i) {
        std::cout << "  [" << i << "] " << handVec[i].toString()
                  << (allowed[i] ? "  OK" : "") << "\n";
    }
}

// Display the full turn screen for human player
static void printTurnScreen(const std::vector<Card>& handVec,
                            const std::vector<bool>& allowed,
                            const Trick& trick,
                            const GameState& state,
                            int myIndex,
                            const std::string& playerName,
                            const std::string& leaderName,
                            bool privateScreenHint) {
    std::cout << "\n====================================\n";
    std::cout << "Runde " << (state.trickNumber + 1)
              << " von " << state.cardsPerPlayer << "\n";
    std::cout << "Startspieler dieser Runde: " << leaderName << "\n";
    std::cout << playerName << " ist am Zug\n";
    if (privateScreenHint) {
        std::cout << "Nur dieser Spieler sollte jetzt auf den Bildschirm schauen. Schummeln ist nicht erlaubt!\n";
    }
    std::cout << "====================================\n\n";
    
    printScore(state);
    std::cout << "\n";
    printRoundHistory(state);
    std::cout << "\n";
    printCurrentTrick(trick, state);
    printHand(handVec, allowed);

    std::cout << "\nEingabe: Index | h = Hilfe | t = Stich + Spielstand | q = Spiel beenden\n> ";
}

// Human player implementation: get input from user
int HumanPlayer::chooseCardIndex(const Trick& trick,
                                 const GameState& state,
                                 const RuleSet& rules,
                                 int myIndex) {
    // Loop until valid choice
    bool firstTime = true;
    while (true) {
        // Get hand as vector and check which cards are allowed
        auto handVec = handToVector(hand());

        std::vector<bool> allowed(handVec.size(), false);
        for (std::size_t i = 0; i < handVec.size(); ++i) {
            allowed[i] = rules.isCardAllowed(handVec[i], myIndex, trick, state, handVec);
        }

        // Check if multiple humans (affects privacy hint)
        int humanCount = 0;
        for (bool isHuman : state.isHumanPlayer) {
            if (isHuman) {
                humanCount++;
            }
        }

        bool privateScreenHint = (humanCount >= 2);
        
        if (firstTime) {
            // Display the turn screen
            printTurnScreen(handVec,
                            allowed,
                            trick,
                            state,
                            myIndex,
                            name(),
                            state.playerNames[state.leaderIndex],
                            privateScreenHint);
            firstTime = false;
        } else {
            std::cout << "> ";
        }

        // Get user input
        std::string input;
        std::getline(std::cin >> std::ws, input); 

        // Handle quit command
        if (input == "q" || input == "Q") {
            throw QuitGameException();
        }

        // Handle help command
        if (input == "h" || input == "H") {
            std::cout << "\n========== HILFE ==========\n";

            std::cout << "Bedienung:\n";
            std::cout << "- Gib den Index in [ ] ein, um diese Karte zu spielen.\n";
            std::cout << "- Karten mit OK sind nach den Regeln erlaubt.\n";
            std::cout << "- h zeigt diese Hilfe und die Spielregeln.\n";
            std::cout << "- t zeigt den aktuellen Stich, den Spielstand und die bisherigen Rundensieger.\n";
            std::cout << "- q beendet das laufende Spiel.\n";

            std::cout << "\nAktuelles Spiel: " << rules.name() << "\n";
            std::cout << "Spielregeln:\n";
            rules.printRules();

            std::cout << "===========================\n";
            continue;
        }

        // Handle status command
        if (input == "t" || input == "T") {
            std::cout << "\n========== STATUS ==========\n";
            std::cout << "Runde " << (state.trickNumber + 1)
                      << " von " << state.cardsPerPlayer << "\n\n";
            printScore(state);
            std::cout << "\n";
            printRoundHistory(state);
            std::cout << "\n";
            printCurrentTrick(trick, state);
            std::cout << "============================\n";
            continue;
        }

        // Parse card index
        std::istringstream iss(input);
        int idx = -1;
        if (!(iss >> idx)) {
            std::cout << "Ungueltige Eingabe. Bitte Index oder h/t/q eingeben.\n";
            continue;
        }

        // Validate index
        if (idx < 0 || (std::size_t)idx >= handVec.size()) {
            std::cout << "Index ausserhalb der Hand.\n";
            continue;
        }

        // Check if card is allowed
        if (!allowed[(std::size_t)idx]) {
            std::cout << "Diese Karte ist nach den Regeln nicht erlaubt.\n";
            continue;
        }

        return idx;
    }
}

// AI player: choose random allowed card
int AIPlayerRandom::chooseCardIndex(const Trick& trick,
                                    const GameState& state,
                                    const RuleSet& rules,
                                    int myIndex) {
    // Get hand and find allowed cards
    auto handVec = handToVector(hand());

    std::vector<int> allowed;
    for (std::size_t i = 0; i < handVec.size(); ++i) {
        if (rules.isCardAllowed(handVec[i], myIndex, trick, state, handVec)) {
            allowed.push_back(static_cast<int>(i));
        }
    }

    // Randomly select from allowed cards
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(0, (int)allowed.size() - 1);
    return allowed[dist(rng)];
}