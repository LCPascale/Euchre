#include <cassert>
#include <iostream>
#include <array>
#include "Card.hpp"

using namespace std;

/////////////// Rank operator implementations - DO NOT CHANGE ///////////////

constexpr const char *const RANK_NAMES[] = {
  "Two",   // TWO
  "Three", // THREE
  "Four",  // FOUR
  "Five",  // FIVE
  "Six",   // SIX
  "Seven", // SEVEN
  "Eight", // EIGHT
  "Nine",  // NINE
  "Ten",   // TEN
  "Jack",  // JACK
  "Queen", // QUEEN
  "King",  // KING
  "Ace"    // ACE
};

//REQUIRES str represents a valid rank ("Two", "Three", ..., "Ace")
//EFFECTS returns the Rank corresponding to str, for example "Two" -> TWO
Rank string_to_rank(const std::string &str) {
  for(int r = TWO; r <= ACE; ++r) {
    if (str == RANK_NAMES[r]) {
      return static_cast<Rank>(r);
    }
  }
  assert(false); // Input string didn't match any rank
  return {};
}

//EFFECTS Prints Rank to stream, for example "Two"
std::ostream & operator<<(std::ostream &os, Rank rank) {
  os << RANK_NAMES[rank];
  return os;
}

//REQUIRES If any input is read, it must be a valid rank
//EFFECTS Reads a Rank from a stream, for example "Two" -> TWO
std::istream & operator>>(std::istream &is, Rank &rank) {
  string str;
  if(is >> str) {
    rank = string_to_rank(str);
  }
  return is;
}



/////////////// Suit operator implementations - DO NOT CHANGE ///////////////

constexpr const char *const SUIT_NAMES[] = {
  "Spades",   // SPADES
  "Hearts",   // HEARTS
  "Clubs",    // CLUBS
  "Diamonds", // DIAMONDS
};

//REQUIRES str represents a valid suit ("Spades", "Hearts", "Clubs", or "Diamonds")
//EFFECTS returns the Suit corresponding to str, for example "Clubs" -> CLUBS
Suit string_to_suit(const std::string &str) {
  for(int s = SPADES; s <= DIAMONDS; ++s) {
    if (str == SUIT_NAMES[s]) {
      return static_cast<Suit>(s);
    }
  }
  assert(false); // Input string didn't match any suit
  return {};
}

//EFFECTS Prints Suit to stream, for example "Spades"
std::ostream & operator<<(std::ostream &os, Suit suit) {
  os << SUIT_NAMES[suit];
  return os;
}

//REQUIRES If any input is read, it must be a valid suit
//EFFECTS Reads a Suit from a stream, for example "Spades" -> SPADES
std::istream & operator>>(std::istream &is, Suit &suit) {
  string str;
  if (is >> str) {
    suit = string_to_suit(str);
  }
  return is;
}


/////////////// Write your implementation for Card below ///////////////


// NOTE: We HIGHLY recommend you check out the operator overloading
// tutorial in the project spec before implementing
// the following operator overload functions:
//   operator<<
//   operator>>
//   operator<
//   operator<=
//   operator>
//   operator>=
//   operator==
//   operator!=


Card :: Card() : rank(Rank::TWO), suit(Suit::SPADES) {
}

Card :: Card (Rank r, Suit s){
    this->suit = s;
    this->rank = r;
}

Rank Card::get_rank() const{
    return rank;
}

Suit Card::get_suit() const{
    return suit;
}

Suit Card::get_suit(Suit trump) const{
    if (is_left_bower(trump)) {
        return trump;
    }
    return suit;
}

bool Card::is_face_or_ace() const{
    if(rank == ACE)
        return true;
    else if(rank == KING)
        return true;
    else if(rank == QUEEN)
        return true;
    else if(rank == JACK)
        return true;
    return false;
}

bool Card::is_right_bower(Suit trump) const{
    if (rank != JACK)
        return false;
    if(suit != trump)
        return false;
    return true;
}
bool Card::is_left_bower(Suit trump) const{
    if (rank != JACK) {
        return false;
    }
    if (trump == HEARTS && suit == DIAMONDS){
        return true;
    }
    if (trump == DIAMONDS && suit == HEARTS){
        return true;
    }
    if (trump == SPADES && suit == CLUBS){
        return true;
    }
    if (trump == CLUBS && suit == SPADES){
        return true;
    }
    return false;
}
bool Card::is_trump(Suit trump) const{
    if(is_right_bower(trump)||is_left_bower(trump)){
        return true;
    }
    if(suit == trump){
        return true;
    }
    return false;
}
std::ostream & operator<<(std::ostream &os, const Card &card) {
    os << card.get_rank() << " of " << card.get_suit();
    return os;
}

std::istream & operator>>(std::istream &is, Card &card) {
    string junk;
    is >> card.rank >> junk >> card.suit;
    return is;
}
bool operator<(const Card &lhs, const Card &rhs) {
    if (lhs.get_rank() < rhs.get_rank()) {
        return true;
    }
    if (lhs.get_rank() > rhs.get_rank()) {
        return false;
    }
    return lhs.get_suit() < rhs.get_suit();
}
bool operator>(const Card &lhs, const Card &rhs) {
    return rhs < lhs;
}
bool operator<=(const Card &lhs, const Card &rhs) {
    return !(rhs < lhs);
}
bool operator>=(const Card &lhs, const Card &rhs) {
    return !(lhs < rhs);
}
bool operator==(const Card &lhs, const Card &rhs) {
    if (lhs.get_rank() == rhs.get_rank() && lhs.get_suit() == rhs.get_suit()) {
        return true;
    }
    return false;
}
bool operator!=(const Card &lhs, const Card &rhs) {
    return !(lhs == rhs);
}
Suit Suit_next(Suit suit) {
    if(suit == SPADES){
        return CLUBS;
    }
    if(suit == CLUBS){
        return SPADES;
    }
    if(suit == HEARTS){
        return DIAMONDS;
    }
    return HEARTS;
}

bool Card_less(const Card &a, const Card &b, Suit trump) {
    if (b.is_right_bower(trump)) {
        return true;
    }
    if (a.is_right_bower(trump)) {
        return false;
    }
    if (b.is_left_bower(trump)) {
        return true;
    }
    if (a.is_left_bower(trump)) {
        return false;
    }
    if (b.is_trump(trump) && !a.is_trump(trump)) {
        return true;
    }
    if (a.is_trump(trump) && !b.is_trump(trump)) {
        return false;
    }
    if (a.get_rank() != b.get_rank()) {
        return a.get_rank() < b.get_rank();
    }
    return a.get_suit() < b.get_suit();
}

bool Card_less(const Card &a, const Card &b, const Card &led_card, Suit trump) {
    Suit ledSuit = led_card.get_suit(trump);
    if (a.is_trump(trump) && !b.is_trump(trump)){
        return false;
    }
    if (!a.is_trump(trump) && b.is_trump(trump)){
        return true;
    }
    if (a.is_trump(trump) && b.is_trump(trump)){
        return Card_less(a, b, trump);
    }
    bool aFollows = a.get_suit(trump) == ledSuit;
    bool bFollows = b.get_suit(trump) == ledSuit;
    if(aFollows && !bFollows){
        return false;
    }
    if(!aFollows && bFollows){
        return true;
    }
    if (a.get_rank() != b.get_rank()) {
        return a.get_rank() < b.get_rank();
    }
    return a.get_suit() < b.get_suit();
}
