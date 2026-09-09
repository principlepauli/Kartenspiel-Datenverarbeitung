#ifndef CARD_PILE_HPP
#define CARD_PILE_HPP

#include <vector> // vector for storing the cards
#include <cstddef>  // cstddef for std::size_t
#include "card.hpp"

class CardPile {
private:
    std::vector<Card> cards; // Vector to store the cards. It allows dynamic size changes and provides functions to add, remove, and access elements.

public:
    CardPile() = default; // Default constructor for CardPile, which initializes the cards variable as an empty vector.

    // Methods for managing the cards in the CardPile
    std::size_t size() const; // Returns the number of cards in the CardPile
    bool empty() const; // Checks if the CardPile is empty (contains no cards)

    void add(const Card& c); // Adds a card to the CardPile. The card is added at the end of the vector.
    const Card& at(std::size_t i) const; // Returns a constant reference to the card at position i. Allows access to the card without modifying it.

    // Removes the card at position i and returns it.
    Card removeAt(std::size_t i);

    // Shuffles the cards in the CardPile.
    void shuffle();
    Card draw(); // Draws the top card from the CardPile and returns it. The drawn card is removed from the CardPile.

    void clear(); // Removes all cards from the CardPile by clearing the vector. After calling this method, the CardPile contains no cards.
};

#endif