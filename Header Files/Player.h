// Input.h Includes Necessary C++ Libraries
#include "Input.h";

// Structure of Player
struct Player {
    char symbol = '#';
    int score = 0;
    void set();
    void info();
};

// Set Player Score & Symbol
void Player::set() {
    do {
        cout << "HINT: You can choose a digit, uppercase, lowercase, or special Symbol." << endl;
        cout << "      Typing multiple characters will only take your first character!" << endl;
        cout << "\nPick 1 character on the keyboard: ";
        symbol = get_symbol(input);
        if (symbol == '#') {
            cout << "\nERROR: Hashtag is used in board cells!" << endl;
        }
        else cout << "You pick \" " << symbol << " \" as your symbol!" << endl;
    } 
    while(symbol == '#');
};

// Print Player Information
void Player::info() {
    cout << "\" " << symbol << " \" Score: " << score << endl;
};
