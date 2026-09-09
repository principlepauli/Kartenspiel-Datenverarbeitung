// Player classes for the card game.

#pragma once
#include <string>
#include <vector>
#include <memory>

// Forward declarations
class Card;
class CardPile;
class Trick;
struct GameState;
class RuleSet;

//Abstract base class for game players.
class Player {
public:
    explicit Player(std::string name); //Constructor 
    virtual ~Player(); //Virtual destructor for proper cleanup of derived classes

    const std::string& name() const; //Get player's name
    CardPile& hand(); //Access player's hand of cards
    const CardPile& hand() const; //Const version of hand() for read-only access

    // Pure virtual function to choose a card index to play. Must be implemented by derived classes.
    virtual int chooseCardIndex(const Trick& currentTrick, 
                                const GameState& state,
                                const RuleSet& rules,
                                int myIndex) = 0; 

protected:
    std::string name_; // Player's name
    std::unique_ptr<CardPile> hand_; // Player's hand of cards, managed with a unique pointer for automatic memory management
};


//HumanPlayer
//Human player implementation.
class HumanPlayer : public Player {
public:
    using Player::Player; 
    int chooseCardIndex(const Trick& currentTrick,
                        const GameState& state,
                        const RuleSet& rules,
                        int myIndex) override;
};

//AIPlayerRandom
//brief AI player that chooses cards randomly.

class AIPlayerRandom : public Player {
public:
    using Player::Player;
    int chooseCardIndex(const Trick& currentTrick,
                        const GameState& state,
                        const RuleSet& rules,
                        int myIndex) override;
};