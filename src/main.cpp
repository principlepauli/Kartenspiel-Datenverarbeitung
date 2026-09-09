#include "game.hpp"
#include "player.hpp"
#include "ruleset_simple.hpp"
#include "ruleset_super2.hpp"
#include "ruleset_trump.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <limits>
#include <string>

// Helper function to read an integer within a range from user input
static int readIntInRange(const std::string& prompt, int minValue, int maxValue) {
    int value = 0;

    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minValue && value <= maxValue) {
            return value;
        }

        std::cout << "Ungueltige Eingabe. Bitte eine Zahl von "
                  << minValue << " bis " << maxValue << " eingeben.\n";

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    // Main game loop - allows playing multiple games
    while (true) {
        // Display welcome message and game options
        std::cout << "==============================================================================\n";
        std::cout << "       Willkommen zu Paulinas abenteuerlichen Kartenspielen\n";
        std::cout << "==============================================================================\n\n";

        std::cout << "Spielerarten:\n";
        std::cout << "1 = Mensch  -> du spielst selbst\n";
        std::cout << "2 = AI      -> Computer spielt automatisch\n\n";

        // Create instances of different rule sets to display their names and rules
        HighCardNoFollow g1;
        FollowSuitHighWins g2;
        SuperTwoHighWins g3;
        TrumpfSpiel g4;

        std::cout << "Verfuegbare Spiele:\n\n";

        std::cout << "1) " << g1.name() << "\n";
        g1.printRules();
        std::cout << "\n";

        std::cout << "2) " << g2.name() << "\n";
        g2.printRules();
        std::cout << "\n";

        std::cout << "3) " << g3.name() << "\n";
        g3.printRules();
        std::cout << "\n";

        std::cout << "4) " << g4.name() << "\n";
        g4.printRules();
        std::cout << "\n";

        // Let user choose which game to play
        int gameChoice = readIntInRange("Welches Spiel moechtest du spielen? (1-4): ", 1, 4);

        // Create the selected rule set
        std::unique_ptr<RuleSet> rules;
        if (gameChoice == 1) {
            rules = std::make_unique<HighCardNoFollow>();
        } else if (gameChoice == 2) {
            rules = std::make_unique<FollowSuitHighWins>();
        } else if (gameChoice == 3) {
            rules = std::make_unique<SuperTwoHighWins>();
        } else {
            rules = std::make_unique<TrumpfSpiel>();
        }

        // Get number of players
        int playerCount = readIntInRange("\nAnzahl Spieler (2-4): ", 2, 4);

        // Create players based on user choices
        std::vector<std::unique_ptr<Player>> players;

        for (int i = 0; i < playerCount; ++i) {
            // Choose player type for each player
            int typeChoice = readIntInRange(
                "\nSpieler " + std::to_string(i) + " auswaehlen (1 = Mensch, 2 = AI): ",
                1, 2
            );

            // Set default name based on type
            std::string defaultName;
            if (typeChoice == 1) {
                defaultName = "Spieler " + std::to_string(i);
            } else {
                defaultName = "AI " + std::to_string(i);
            }

            std::cout << "Standardname ist: " << defaultName << "\n";
            std::cout << "Anderen Namen eingeben oder einfach ENTER fuer Standardname: ";

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            // Allow custom name input
            std::string customName;
            std::getline(std::cin, customName);

            std::string finalName;
            if (customName.empty()) {
                finalName = defaultName;
            } else {
                finalName = customName;
            }

            // Create the appropriate player type
            if (typeChoice == 1) {
                players.push_back(std::make_unique<HumanPlayer>(finalName));
            } else {
                players.push_back(std::make_unique<AIPlayerRandom>(finalName));
            }
        }

        // Start the game
        std::cout << "\n====================================\n";
        std::cout << "Spiel startet...\n";
        std::cout << "====================================\n";

        Game game(std::move(rules), std::move(players));
        game.run();

        // Ask if user wants to play again
        char again = '\0';
        while (true) {
            std::cout << "\nMoechtest du weiter Spass haben und ein neues Spiel starten? (j/n): ";
            if (std::cin >> again) {
                if (again == 'j' || again == 'J' || again == 'n' || again == 'N') {
                    break;
                }
            }

            std::cout << "Bitte nur j oder n eingeben.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (again == 'n' || again == 'N') {
            std::cout << "\nSchade, dass du jetzt schon aufhoerst, danke fuers Spielen und bis zum naechsten mal!\n";
            break;
        }

        std::cout << "\n\n";
    }

    return 0;
}