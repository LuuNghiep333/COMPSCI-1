#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Global Variables
string input;

// Get Only First Character of Input
char get_symbol(string input) {
	cin >> input;
	return input[0];
}

// Get All Digits from Input to Return Integer
int get_int(int number, string input) {
	cin >> input;
	string digitSTR;
	for (char c : input) {
		// Extract All Digits
		if (isdigit(c)) {
			digitSTR += c;
		}
	}

	if (digitSTR.empty()) {
		number = 0;
	}
	// Convert digitSTR into Integer
	else number = stoi(digitSTR);
	return number;
}
