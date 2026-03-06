//
//  main.cpp
//  P3Euchre
//
//  Created by Landon Pascale on 2/10/26.
//

#include <iostream>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include "Pack.hpp"
#include "Player.hpp"
#include "Card.hpp"


using namespace std;

class Game {
public:
    Game(istream &packFilename, bool shuffle,int pointsWin,
         const vector<Player*> &playersIn): pack(packFilename),
          shuffleDeck(shuffle),pointsWin(pointsWin), players(playersIn),
          dealer(0),handNumber(0), team1Points(0),team2Points(0){}
    void play() {
        while (team1Points < pointsWin && team2Points < pointsWin) {
            cout << "Hand " << handNumber << endl;
            cout << players[dealer]->get_name() << " deals" << endl;
            shuffle();
            deal();
            make_trump();
            play_hand();
            score_hand();
            print_score();
            dealer = (dealer + 1) % 4;
            handNumber++;
            pack.reset();
        }
        if (team1Points >= pointsWin) {
            cout << players[0]->get_name()<< " and "
            << players[2]->get_name() << " win!" << endl;
        }
        else {
            cout << players[1]->get_name() << " and "
            << players[3]->get_name() << " win!" << endl;
        }
    }
    
    ~Game() {
        for (size_t i = 0; i < players.size(); i++) {
            delete players[i];
        }
    }

private:
    Pack pack;
    bool shuffleDeck;
    int pointsWin;
    vector<Player*> players;
    int dealer;
    int handNumber;
    int team1Points;
    int team2Points;
    Suit trump;
    int maker;
    int team1Tricks;
    int team2Tricks;
    void shuffle();
    void deal();
    void make_trump();
    void play_hand();
    void score_hand();
    void print_score() const;
};

void Game::shuffle() {
    if (shuffleDeck) {
        pack.shuffle();
    }
}

void Game::deal() {
    for (int i = 1; i <= 4; i++) {
        int p = (dealer + i) % 4;
        int numCards;
        if (i % 2 == 1) {
            numCards = 3;
        }
        else {
            numCards = 2;
        }
        for (int j = 0; j < numCards; j++) {
            players[p]->add_card(pack.deal_one());
        }
    }
    for (int i = 1; i <= 4; i++) {
        int p = (dealer + i) % 4;
        int numCards;
        if (i % 2 == 1) {
            numCards = 2;
        }
        else {
            numCards = 3;
        }
        for (int j = 0; j < numCards; j++) {
            players[p]->add_card(pack.deal_one());
        }
    }
}
void Game::make_trump() {
    Card upcard = pack.deal_one();
    cout << upcard << " turned up" << endl;
    maker = -1;
    bool orderedUp = false;
    for (int i = 1; i <= 4 && !orderedUp; i++) {
        int p = (dealer + i) % 4;
        bool order = players[p]->make_trump(upcard, p == dealer, 1, trump);
        if (order) {
            cout << players[p]->get_name() << " orders up " << trump << endl;
            orderedUp = true;
            maker = p;
            players[dealer]->add_and_discard(upcard);
        }
        else {
            cout << players[p]->get_name() << " passes" << endl;
        }
    }
    if (!orderedUp) {
        for (int i = 1; i <= 4 && !orderedUp; i++) {
            int p = (dealer + i) % 4;
            bool order = players[p]->make_trump(upcard, p == dealer, 2, trump);
            if (order) {
                cout << players[p]->get_name() << " orders up " << trump << endl;
                orderedUp = true;
                maker = p;
            }
            else {
                cout << players[p]->get_name() << " passes" << endl;
            }
        }
    }
    cout << endl;
}
void Game::play_hand() {
    team1Tricks = 0;
    team2Tricks = 0;
    int first = (dealer + 1) % 4;
    for (int t = 0; t < 5; t++) {
        Card lead = players[first]->lead_card(trump);
        cout << lead << " led by " << players[first]->get_name() << endl;
        Card winning = lead;
        int winner = first;
        for (int i = 1; i < 4; i++) {
            int p = (first + i) % 4;
            Card played = players[p]->play_card(lead, trump);
            cout << played << " played by " << players[p]->get_name() << endl;
            if (Card_less(winning, played, lead, trump)) {
                winning = played;
                winner = p;
            }
        }
        cout << players[winner]->get_name() << " takes the trick" << endl << endl;
        if (winner % 2 == 0){
            team1Tricks++;
        }
        else{
            team2Tricks++;
        }
        first = winner;
    }
}
void Game::score_hand() {
    if (maker % 2 == 0) {
        if (team1Tricks >= 3) {
            cout << players[0]->get_name() << " and " << players[2]->get_name()
                << " win the hand" << endl;
            if (team1Tricks == 5) {
                team1Points += 2;
                cout << "march!" << endl;
            }
            else {
                team1Points += 1;
            }
        }
        else {
            cout << players[1]->get_name() << " and " << players[3]->get_name()
                << " win the hand" << endl;
            team2Points += 2;
            cout << "euchred!" << endl;
        }
    }
    else {
        if (team2Tricks >= 3) {
            cout << players[1]->get_name() << " and " << players[3]->get_name()
                << " win the hand" << endl;
            if (team2Tricks == 5) {
                team2Points += 2;
                cout << "march!" << endl;
            }
            else {
                team2Points += 1;
            }
        }
        else {
            cout << players[0]->get_name() << " and "
                << players[2]->get_name()
                << " win the hand" << endl;
            team1Points += 2;
            cout << "euchred!" << endl;
        }
    }
}
void Game::print_score() const {
    cout << players[0]->get_name() << " and " << players[2]->get_name()
         << " have " << team1Points << " points" << endl;
    cout << players[1]->get_name() << " and " << players[3]->get_name()
         << " have " << team2Points << " points" << endl << endl;
}


int main(int argc, const char * argv[]) {
    if (argc != 12) {
        cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] "
             << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "
             << "NAME4 TYPE4" << endl;
        return 1;
    }
    string packFilename = argv[1];
    string shuffleArg = argv[2];
    string pointsStr = argv[3];
    ifstream packFile(packFilename);
    if (!packFile.is_open()) {
        cout << "Error opening " << packFilename << endl;
        return 1;
    }
    if (shuffleArg != "shuffle" && shuffleArg != "noshuffle") {
        cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] "
             << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "
             << "NAME4 TYPE4" << endl;
        return 1;
    }

    bool shuffle = (shuffleArg == "shuffle");
    int pointsWin = atoi(pointsStr.c_str());
    if (pointsWin < 1 || pointsWin > 100) {
        cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] "
             << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "
             << "NAME4 TYPE4" << endl;
        return 1;
    }
    vector<Player*> players;

    for (int i = 4; i < 12; i += 2) {
        string name = argv[i];
        string type = argv[i + 1];
        if (type != "Simple" && type != "Human") {
            cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] "
                 << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "
                 << "NAME4 TYPE4" << endl;
            return 1;
        }
        players.push_back(Player_factory(name, type));
    }
    for (int i = 0; i < argc; i++) {
        cout << argv[i] << " ";
    }
    cout << endl;
    Game game(packFile, shuffle, pointsWin, players);
    game.play();
    for (size_t i = 0; i < players.size(); i++) {
      delete players[i];
    }
    return 0;
}

