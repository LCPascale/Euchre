#include "Pack.hpp"
#include <cassert>
#include <iostream>
#include <array>

using namespace std;

Pack::Pack() {
    int index = 0;
    for (int i = SPADES; i <= DIAMONDS; i++){
        for(int j = NINE;  j<=ACE; j++){
            cards[index] = Card(static_cast<Rank>(j),static_cast<Suit>(i));
            index++;
        }
    }
    next = 0;
}

Pack::Pack(istream& pack_input){
    for (int i = 0; i < PACK_SIZE; i++) {
        pack_input >> cards[i];
    }
    next = 0;
}

Card Pack::deal_one(){
    return cards[next++];
}

void Pack::reset(){
    next = 0;
}

void Pack::shuffle(){
    for(int i = 0; i < 7; i++){
        array<Card, PACK_SIZE> temp;
        int half = PACK_SIZE / 2;
        for(int j = 0; j < half; j++){
            temp[2 * j] = cards[half + j];
            temp[2 * j + 1] = cards[j];
        }
        cards = temp;
    }
    next = 0;
}

bool Pack::empty() const{
    if(next == PACK_SIZE){
        return true;
    }
    return false;
}
