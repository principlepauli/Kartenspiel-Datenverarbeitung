#include "card_pile.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>

std::size_t CardPile::size() const {
    return cards.size();
}

bool CardPile::empty() const {
    return cards.empty();
}

void CardPile::add(const Card& c) {
    cards.push_back(c);
}

const Card& CardPile::at(std::size_t i) const {
    return cards.at(i);
}

Card CardPile::removeAt(std::size_t i) {
    if (i >= cards.size())
        throw std::out_of_range("Index out of range in removeAt");

    Card c = cards.at(i);
    cards.erase(cards.begin() + i);
    return c;
}

void CardPile::shuffle() {
    static std::mt19937 rng{std::random_device{}()};
    std::shuffle(cards.begin(), cards.end(), rng);
}

Card CardPile::draw() {
    if (cards.empty())
        throw std::runtime_error("Cannot draw from empty pile");

    Card c = cards.back();
    cards.pop_back();
    return c;
}

void CardPile::clear() {
    cards.clear();
}