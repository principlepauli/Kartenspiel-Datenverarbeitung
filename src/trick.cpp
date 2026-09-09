#include "trick.hpp"

// Add a new play to this trick
void Trick::addPlay(int playerId, const Card& card) {
    plays.push_back(TrickPlay{playerId, card});
}

// Return number of plays in this trick
std::size_t Trick::size() const {
    return plays.size();
}

// Check if trick has no plays yet
bool Trick::empty() const {
    return plays.empty();
}

// Get a specific play by index (with bounds checking)
const TrickPlay& Trick::at(std::size_t i) const {
    return plays.at(i);
}

// Get reference to the entire list of plays
const std::vector<TrickPlay>& Trick::all() const {
    return plays;
}

// Remove all plays from this trick
void Trick::clear() {
    plays.clear();
}