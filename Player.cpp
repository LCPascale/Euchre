#include "Player.hpp"
#include <algorithm>
#include <cassert>

using namespace std;
class Simple : public Player {
public:
    Simple(const string &name_in) : name(name_in) {}
    const string & get_name() const override {
            return name;
    }
    void add_card(const Card &c) override {
            hand.push_back(c);
    }
    bool make_trump(const Card &upcard, bool is_dealer,
                    int round, Suit &order_up_suit) const override {
        Suit trumpSuit = upcard.get_suit();
        int trumpCount = 0;
        if (round == 1){
            for (int i = 0; i < hand.size(); i++) {
                if (hand[i].is_trump(trumpSuit) &&
                    hand[i].is_face_or_ace()) {
                    trumpCount++;
                }
            }
            if (trumpCount >= 2) {
                order_up_suit = trumpSuit;
                return true;
            }
        }
        if (round == 2){
            Suit chosenSuit = Suit_next(trumpSuit);
            trumpCount = 0;
            for (int i = 0; i < hand.size(); i++) {
                if (hand[i].is_trump(chosenSuit) &&
                    hand[i].is_face_or_ace()) {
                    trumpCount++;
                }
            }
            if (trumpCount >= 1) {
                order_up_suit = chosenSuit;
                return true;
            }
            if (is_dealer) {
                order_up_suit = chosenSuit;
                return true;
            }
        }
        return false;
    }
    void add_and_discard(const Card &upcard) override {
        hand.push_back(upcard);
        int lowest = 0;
        for (int i = 1; i < hand.size(); i++) {
            if (Card_less(hand[i], hand[lowest], upcard.get_suit())) {
                lowest = i;
            }
            else if (!Card_less(hand[lowest], hand[i], upcard.get_suit()) &&
                     !Card_less(hand[i], hand[lowest], upcard.get_suit())) {
                if (hand[i].get_suit() < hand[lowest].get_suit()) {
                    lowest = i;
                    }
                }
        }

        hand.erase(hand.begin() + lowest);
    }
    Card lead_card(Suit trump) override {
        int lead = -1;
        for (int i = 0; i < hand.size(); i++) {
            if (!hand[i].is_trump(trump)) {
                if (lead == -1 || hand[lead] < hand[i]) {
                    lead = i;
                }
            }
        }
        if (lead == -1) {
            lead = 0;
            for (int i = 1; i < hand.size(); i++) {
                if (Card_less(hand[lead], hand[i], trump)) {
                    lead = i;
                }
            }
        }
        Card play = hand[lead];
        hand.erase(hand.begin() + lead);
        return play;
    }
    
    Card play_card(const Card &led_card, Suit trump) override{
        Suit ledSuit = led_card.get_suit(trump);
        int bestPlay = -1;
        for (int i = 0; i < hand.size(); i++){
            if (hand[i].get_suit(trump) == ledSuit){
                if (bestPlay == -1 || Card_less(hand[bestPlay],
                    hand[i], led_card, trump)){
                    bestPlay = i;
                }
            }
        }
        if(bestPlay == -1){
            int lowest = 0;
            for (int i = 1; i < hand.size(); i++){
                if(Card_less(hand[i], hand[lowest], led_card, trump)){
                    lowest = i;
                }
            }
            bestPlay = lowest;
        }
        Card play = hand[bestPlay];
        hand.erase(hand.begin() + bestPlay);
        return play;
    }
    
private:
    string name;
    vector<Card> hand;
};

class Human : public Player{
public:
    Human(const string &name_in) : name(name_in) {}
    const string & get_name() const override {
        return name;
    }
    void add_card(const Card &c) override {
        hand.push_back(c);
        sort(hand.begin(), hand.end());
    }
    bool make_trump(const Card &upcard, bool is_dealer,
                    int round, Suit &order_up_suit) const override {
        print_hand();
        cout << "Human player " << name << ", please enter a suit, or \"pass\":\n";
        string choice;
        cin >> choice;
        if (choice != "pass"){
            order_up_suit = string_to_suit(choice);
            return true;
        }
        return false;
    }
    void add_and_discard(const Card &upcard) override {
        print_hand();
        cout << "Discard upcard: [-1]\n";
        cout << "Human player " << name << ", please select a card to discard:\n";
        int choice;
        cin >> choice;
        if (choice != -1){
            hand.erase(hand.begin()+choice);
            hand.push_back(upcard);
            sort(hand.begin(), hand.end());
        }
    }
    Card lead_card(Suit trump) override {
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";
        int choice;
        cin >> choice;
        Card selected = hand[choice];
        hand.erase(hand.begin() + choice);
        return selected;
    }
    Card play_card(const Card &led_card, Suit trump) override {
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";
        int choice;
        cin >> choice;
        Card selected = hand[choice];
        hand.erase(hand.begin() + choice);
        return selected;
    }
private:
    string name;
    vector<Card> hand;
    void print_hand() const {
        for (size_t i = 0; i < hand.size(); ++i) {
            cout << "Human player " << name << "'s hand: "
                 << "[" << i << "] " << hand[i] << "\n";
        }
    }
};

Player * Player_factory(const std::string &name, const std::string &strategy) {
    if (strategy == "Simple") {
        return new Simple(name);
    }
    if (strategy == "Human") {
        return new Human(name);
    }
    assert(false);
    return nullptr;
}

std::ostream & operator<<(std::ostream &os, const Player &p) {
    os << p.get_name();
    return os;
}
