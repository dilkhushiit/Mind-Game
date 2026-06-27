#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>   // system("cls") / system("clear")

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
            cout << name << ", Enter your number (1-100): ";
            cin >> guess; // Note: Visual fix (cin >> guess) in explanation if needed, keeping your style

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
            // Floating-point comparison ke liye ek chota margin (0.0001) check karna safe rehta hai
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