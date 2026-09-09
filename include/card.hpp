#pragma once
#include <string>

// Represents a single playing card with suit and rank
class Card {
public:
    // Constructor: create card with suit and rank
    Card(std::string suit, std::string rank);

    // Convert card to string representation
    std::string toString() const;

    // Getters for suit and rank
    const std::string& getSuit() const;
    const std::string& getRank() const;
    // Get numerical value of rank for comparisons
    int getRankValue() const;

private:
    std::string suit;  // e.g., "Herz", "Karo"
    std::string rank;  // e.g., "Ass", "2"
};