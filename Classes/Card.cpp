#include "Card.h"

static std::string suitColor(char suit) {
    switch (suit) {
        case 'H': case 'D': return "red";
        case 'S': case 'C': return "black";
        default: return "red";
    }
}

std::string Card::spriteFilename() const {
    return "number/big_" + suitColor(suit) + "_" + rankStr(rank) + ".png";
}

std::string Card::smallSpriteFilename() const {
    return "number/small_" + suitColor(suit) + "_" + rankStr(rank) + ".png";
}

std::string Card::suitSymbolFilename() const {
    return "suits/" + suitName(suit) + ".png";
}

std::string Card::suitName(char suit) {
    switch (suit) {
        case 'H': return "heart";
        case 'D': return "diamond";
        case 'C': return "club";
        case 'S': return "spade";
        default:  return "unknown";
    }
}

std::string Card::rankStr(int rank) {
    switch (rank) {
        case 1:  return "A";
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        default: return std::to_string(rank);
    }
}

std::string Card::name() const {
    return rankStr(rank) + "_" + suitName(suit);
}

std::string Card::displayName() const {
    const char* suitChar = "?";
    switch (suit) {
        case 'H': suitChar = "[H]"; break;
        case 'D': suitChar = "[D]"; break;
        case 'C': suitChar = "[C]"; break;
        case 'S': suitChar = "[S]"; break;
    }
    return rankStr(rank) + suitChar;
}
