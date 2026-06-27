#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>   
#include <conio.h>   // Input hide karne ke liye (_getch)

using namespace std;

class Player {
private:
    string name;
    int guess;

public:
    Player() {
        guess = 0;
    }

    void setName(string n) {
        name = n;
    }

    string getName() {
        return name;
    }

    void enterGuess() {
        do {
            cout << name << ", Enter your number (1-100) [Hidden]: ";
            
            // Input hide karne ka logic
            string inputStr = "";
            char ch;
            
            while (true) {
                ch = _getch(); // Bina screen par dikhe character read karega
                
                if (ch == 13) { // 13 Enter key ka ASCII code hai
                    break;
                }
                if (ch == 8) { // 8 Backspace ka ASCII code hai (purana character delete karne ke liye)
                    if (inputStr.length() > 0) {
                        inputStr.pop_back();
                    }
                }
                else if (ch >= '0' && ch <= '9') { // Sirf numbers allow karne ke liye
                    inputStr += ch;
                }
            }
            
            cout << endl; // Enter dabane ke baad next line par jaane ke liye

            // Agar string khali nahi hai toh use integer mein badlein
            if (inputStr.length() > 0) {
                guess = stoi(inputStr);
            } else {
                guess = 0; // Invalid default
            }

            if (guess < 1 || guess > 100)
                cout << "Invalid Input! Enter again.\n";

        } while (guess < 1 || guess > 100);
    }

    int getGuess() {
        return guess;
    }
};

class Game {
private:
    vector<Player> players;

public:
    Game() {
        players.resize(4);
        for(int i = 0; i < 4; i++) {
            string n;
            cout << "Enter Name of Player " << i + 1 << " : ";
            cin >> n;
            players[i].setName(n);
        }
    }

    void playGame() {
        double sum = 0;

        for(int i = 0; i < 4; i++) {
            players[i].enterGuess();
            sum += players[i].getGuess();
        }

        double average = sum / 4;
        double bestDiff = 1000;

        // Step 1: Pehle sabse chota difference (bestDiff) dhoodhein
        for(int i = 0; i < 4; i++) {
            double diff = abs(players[i].getGuess() - average);
            if(diff < bestDiff) {
                bestDiff = diff;
            }
        }

        // Step 2: Ek vector banayein saare winners ke indices store karne ke liye
        vector<int> winners;
        for(int i = 0; i < 4; i++) {
            
            double diff = abs(players[i].getGuess() - average);
            if(abs(diff - bestDiff) < 0.0001) {
                winners.push_back(i);
            }
        }

        cout << "=============================\n";
        cout << "Average = " << average << "\n\n";

        cout << "Players Choices\n";
        for(int i = 0; i < 4; i++) {
            cout << players[i].getName() << " -> " << players[i].getGuess() << endl;
        }

        // Step 3: Saare winners ko print karein
        cout << "\n--- Winner(s) ---\n";
        for(int i = 0; i < winners.size(); i++) {
            int pIndex = winners[i];
            cout << "Winner: " << players[pIndex].getName() << endl;
            cout << "Winning Number: " << players[pIndex].getGuess() << "\n\n";
        }
    }
};

int main() {
    Game g;
    g.playGame();
    return 0;
}