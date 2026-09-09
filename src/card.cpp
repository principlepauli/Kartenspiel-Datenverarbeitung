// card.cpp - Implementierung der Card-Klasse
#include "card.hpp"

// Constructor: store suit and rank
Card::Card(std::string suit, std::string rank)
    : suit(std::move(suit)), rank(std::move(rank)) {}

// Return string representation like "Herz Ass"
std::string Card::toString() const {
    return suit + " " + rank;
}

// Getters
const std::string& Card::getSuit() const {
    return suit;
}

const std::string& Card::getRank() const {
    return rank;
}

// Convert rank string to numerical value for comparisons
// Higher numbers = higher rank
int Card::getRankValue() const {
    if (rank == "2") return 2;
    if (rank == "3") return 3;
    if (rank == "4") return 4;
    if (rank == "5") return 5;
    if (rank == "6") return 6;
    if (rank == "7") return 7;
    if (rank == "8") return 8;
    if (rank == "9") return 9;
    if (rank == "10") return 10;

    if (rank == "Bube") return 11;
    if (rank == "Dame") return 12;
    if (rank == "Koenig") return 13;
    if (rank == "Ass") return 14;

    return -1;  // Invalid rank
}