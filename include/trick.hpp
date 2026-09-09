#pragma once
#include <vector>
#include <cstddef>
#include "card.hpp"

// Represents a single card played by a player in a trick
struct TrickPlay {
    int playerId;  // Which player played this card
    Card card;     // The card that was played
};

// Represents one trick (round) of the game - collection of cards played
class Trick {
private:
    std::vector<TrickPlay> plays;  // List of all plays in this trick, keep private to control access and ensure integrity of the trick data

public: // public interface for managing the trick
    // Add a card played by a player to this trick
    void addPlay(int playerId, const Card& card);

    // Get number of cards played so far
    std::size_t size() const;
    // Check if no cards have been played yet
    bool empty() const;

    // Get a specific play by index
    const TrickPlay& at(std::size_t i) const;
    // Get all plays in this trick
    const std::vector<TrickPlay>& all() const;

    // Clear all plays (reset the trick)
    void clear();
};