#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class Player
{
private:
    string name;
    int guess;

public:
    void setName(string n)
    {
        name = n;
    }

    string getName()
    {
        return name;
    }

    void enterGuess()
    {
        do
        {
            cout << name << ", Enter your number (1-100): ";
            cin >> guess;

            if (guess < 1 || guess > 100)
                cout << "Invalid Input! Try Again.\n";

        } while (guess < 1 || guess > 100);
    }

    int getGuess()
    {
        return guess;
    }
};

class Game
{
private:
    vector<Player> players;

public:
    Game()
    {
        players.resize(4);

        cout << "===== Enter Player Names =====\n";

        for (int i = 0; i < 4; i++)
        {
            string name;
            cout << "Player " << i + 1 << ": ";
            cin >> name;
            players[i].setName(name);
        }
    }

    bool hasDuplicate()
    {
        for (int i = 0; i < 4; i++)
        {
            for (int j = i + 1; j < 4; j++)
            {
                if (players[i].getGuess() == players[j].getGuess())
                {
                    cout << "\n----------------------------------\n";
                    cout << "Duplicate Number Detected!\n";
                    cout << players[i].getName() << " and "
                         << players[j].getName()
                         << " selected "
                         << players[i].getGuess() << endl;
                    cout << "Round Restarting...\n";
                    cout << "----------------------------------\n\n";

                    return true;
                }
            }
        }

        return false;
    }

    void playGame()
    {
        while (true)
        {
            double sum = 0;

            cout << "\n===== Enter Numbers =====\n";

            for (int i = 0; i < 4; i++)
            {
                players[i].enterGuess();
                sum += players[i].getGuess();
            }

            if (hasDuplicate())
                continue;

            double average = sum / 4.0;

            double minDiff = 1000;
            int winner = 0;

            for (int i = 0; i < 4; i++)
            {
                double diff = abs(players[i].getGuess() - average);

                if (diff < minDiff)
                {
                    minDiff = diff;
                    winner = i;
                }
            }

            cout << "\n=========== RESULT ===========\n";

            cout << "Average = " << average << "\n\n";

            for (int i = 0; i < 4; i++)
            {
                cout << players[i].getName()
                     << " -> "
                     << players[i].getGuess()
                     << endl;
            }

            cout << "\nWinner : " << players[winner].getName() << endl;
            cout << "Winning Number : " << players[winner].getGuess() << endl;

            break;
        }
    }
};

int main()
{
    Game game;

    game.playGame();

    return 0;
}