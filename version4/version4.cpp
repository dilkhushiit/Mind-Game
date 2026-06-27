#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>   // system("cls"), rand(), srand() ke liye
#include <ctime>     // Random numbers ke liye time()
#include <conio.h>   // Input hide karne ke liye (_getch)

using namespace std;

//in this version bot also play

class Player {
private:
    string name;
    int guess;
    bool isAI; // Yeh check karne ke liye ki player AI hai ya nahi

public:
    Player() {
        guess = 0;
        isAI = false;
    }

    void setName(string n) {
        name = n;
    }

    string getName() {
        return name;
    }

    void setAI(bool val) {
        isAI = val;
    }

    bool getIsAI() {
        return isAI;
    }

    void enterGuess() {
        // Agar player AI hai, toh random guess generate karein
        if (isAI) {
            guess = (rand() % 100) + 1; // 1 se 100 ke beech random number
            cout << name << " (AI) has made a choice.\n";
            return;
        }

        // Real human player ke liye hidden input logic
        do {
            cout << name << ", Enter your number (1-100) [Hidden]: ";
            
            string inputStr = "";
            char ch;
            
            while (true) {
                ch = _getch(); // Bina screen par dikhe character read karega
                
                if (ch == 13) { // 13 Enter key ka ASCII code hai
                    break;
                }
                if (ch == 8) { // 8 Backspace ka ASCII code hai
                    if (inputStr.length() > 0) {
                        inputStr.pop_back();
                    }
                }
                else if (ch >= '0' && ch <= '9') { // Sirf numbers allow karne ke liye
                    inputStr += ch;
                }
            }
            
            cout << endl; // Enter dabane ke baad next line

            if (inputStr.length() > 0) {
                guess = stoi(inputStr);
            } else {
                guess = 0; 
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
        // Random number generator ko initialize karein
        srand(time(0));

        players.resize(4);
        int realPlayersCount = 1;

        cout << "=============================\n";
        cout << "      MIND MATCH GAME        \n";
        cout << "=============================\n";
        
        do {
            cout << "Enter number of human players (1 to 4): ";
            cin >> realPlayersCount;
            if(realPlayersCount < 1 || realPlayersCount > 4) {
                cout << "Invalid choice! Please select between 1 and 4.\n";
            }
        } while(realPlayersCount < 1 || realPlayersCount > 4);

        // Human players ke naam input lein
        for(int i = 0; i < realPlayersCount; i++) {
            string n;
            cout << "Enter Name of Player " << i + 1 << " : ";
            cin >> n;
            players[i].setName(n);
            players[i].setAI(false);
        }

        // Baaki bache hue slots par AI/Bot set karein
        for(int i = realPlayersCount; i < 4; i++) {
            players[i].setName("Bot_" + to_string(i + 1));
            players[i].setAI(true);
        }
        cout << "=============================\n\n";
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

        // Step 2: Winners ke indices store karein (Tie handling)
        vector<int> winners;
        for(int i = 0; i < 4; i++) {
            double diff = abs(players[i].getGuess() - average);
            if(abs(diff - bestDiff) < 0.0001) {
                winners.push_back(i);
            }
        }

        cout << "\n=============================\n";
        cout << "Average = " << average << "\n\n";

        cout << "Players Choices:\n";
        for(int i = 0; i < 4; i++) {
            cout << players[i].getName() 
                 << (players[i].getIsAI() ? " (AI)" : "") 
                 << " -> " << players[i].getGuess() << endl;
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
// this is new feature
