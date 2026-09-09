#include "ruleset.hpp"
#include "gamestate.hpp"

bool RuleSet::isGameOver(const GameState& state) const {
    return state.trickNumber >= state.cardsPerPlayer;
}
 
// Default implementation: The player with the most tricks won is the winner
int RuleSet::determineGameWinner(const GameState& state) const {
    int winner = 0;
    for (int i = 1; i < state.numPlayers; ++i) {
        if (state.tricksWon[i] > state.tricksWon[winner]) {
            winner = i;
        }
    }
    return winner;
}