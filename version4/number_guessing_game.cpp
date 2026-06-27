/*
 * Strategic Multiplayer Number Guessing Game
 * ============================================
 * 4-player console game using OOP, STL, and file I/O.
 * Each round players guess a number; the one closest to
 * the average wins. Non-winners lose 1 point. Reach 0 → eliminated.
 * Match history and scores persist across sessions via file I/O.
 *
 * Compile: g++ -std=c++17 -o game number_guessing_game.cpp
 * Run    : ./game
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <limits>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <iomanip>

using namespace std;

// ─────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────
const int  STARTING_POINTS  = 10;
const int  NUM_PLAYERS      = 4;
const int  MIN_GUESS        = 1;
const int  MAX_GUESS        = 100;
const string HISTORY_FILE   = "match_history.txt";
const string SCORES_FILE    = "player_scores.txt";

// ─────────────────────────────────────────────
//  Player class
// ─────────────────────────────────────────────
class Player {
public:
    string name;
    int    points;
    bool   eliminated;
    int    roundsWon;
    int    currentGuess;

    Player() : points(STARTING_POINTS), eliminated(false), roundsWon(0), currentGuess(0) {}

    Player(const string& playerName)
        : name(playerName), points(STARTING_POINTS),
          eliminated(false), roundsWon(0), currentGuess(0) {}

    // Reduce point; mark eliminated if points reach zero
    void losePoint() {
        if (points > 0) --points;
        if (points == 0) eliminated = true;
    }

    void winRound() { ++roundsWon; }

    bool isActive() const { return !eliminated; }

    // Serialize player state to a single line
    string serialize() const {
        return name + "," + to_string(points) + "," +
               to_string(roundsWon) + "," + (eliminated ? "1" : "0");
    }

    // Deserialize from a saved line
    static Player deserialize(const string& line) {
        istringstream ss(line);
        string token;
        Player p;
        getline(ss, token, ','); p.name      = token;
        getline(ss, token, ','); p.points    = stoi(token);
        getline(ss, token, ','); p.roundsWon = stoi(token);
        getline(ss, token, ','); p.eliminated = (token == "1");
        return p;
    }
};

// ─────────────────────────────────────────────
//  InputValidator — clean, centralised I/O
// ─────────────────────────────────────────────
class InputValidator {
public:
    // Read an integer in [lo, hi]; keeps asking until valid
    static int getInt(const string& prompt, int lo, int hi) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= lo && value <= hi) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input. Enter a number between "
                 << lo << " and " << hi << ".\n";
        }
    }

    // Read a non-empty string
    static string getString(const string& prompt) {
        string s;
        while (true) {
            cout << prompt;
            getline(cin, s);
            // Trim leading/trailing whitespace
            size_t start = s.find_first_not_of(" \t");
            size_t end   = s.find_last_not_of(" \t");
            if (start != string::npos) {
                s = s.substr(start, end - start + 1);
                return s;
            }
            cout << "  Name cannot be empty.\n";
        }
    }
};

// ─────────────────────────────────────────────
//  FileManager — all persistence logic
// ─────────────────────────────────────────────
class FileManager {
public:
    // Append one round's result to the history log
    static void appendHistory(int roundNum,
                              const vector<Player>& players,
                              const string& winnerName,
                              double average) {
        ofstream out(HISTORY_FILE, ios::app);
        if (!out) { cerr << "Warning: cannot write to " << HISTORY_FILE << "\n"; return; }

        // Timestamp
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));

        out << "--- Round " << roundNum << " | " << buf << " ---\n";
        out << fixed << setprecision(2);
        out << "  Average guess : " << average << "\n";
        out << "  Winner        : " << winnerName << "\n";
        for (const auto& p : players) {
            out << "  " << left << setw(12) << p.name
                << " guess=" << setw(4) << p.currentGuess
                << " points=" << p.points
                << (p.eliminated ? " [ELIMINATED]" : "") << "\n";
        }
        out << "\n";
    }

    // Save current player scores (overwrite)
    static void saveScores(const vector<Player>& players) {
        ofstream out(SCORES_FILE);
        if (!out) { cerr << "Warning: cannot write to " << SCORES_FILE << "\n"; return; }
        for (const auto& p : players)
            out << p.serialize() << "\n";
    }

    // Load saved scores; returns false if file missing/invalid
    static bool loadScores(vector<Player>& players) {
        ifstream in(SCORES_FILE);
        if (!in) return false;
        vector<Player> loaded;
        string line;
        while (getline(in, line)) {
            if (!line.empty())
                loaded.push_back(Player::deserialize(line));
        }
        if (loaded.size() != NUM_PLAYERS) return false;
        players = loaded;
        return true;
    }

    // Display the full history log on screen
    static void printHistory() {
        ifstream in(HISTORY_FILE);
        if (!in) { cout << "  No match history found.\n"; return; }
        string line;
        while (getline(in, line))
            cout << line << "\n";
    }

    // Clear saved data files
    static void clearSavedData() {
        remove(HISTORY_FILE.c_str());
        remove(SCORES_FILE.c_str());
    }
};

// ─────────────────────────────────────────────
//  RoundEngine — one round of gameplay
// ─────────────────────────────────────────────
class RoundEngine {
public:
    // Collect guesses; re-prompt on duplicates
    static void collectGuesses(vector<Player>& players) {
        set<int> usedGuesses;

        for (auto& p : players) {
            if (!p.isActive()) continue;

            int guess;
            while (true) {
                guess = InputValidator::getInt(
                    "  " + p.name + ", enter your guess [" +
                    to_string(MIN_GUESS) + "-" + to_string(MAX_GUESS) + "]: ",
                    MIN_GUESS, MAX_GUESS);

                if (usedGuesses.count(guess)) {
                    cout << "  That guess is already taken! Choose a different number.\n";
                } else {
                    break;
                }
            }
            p.currentGuess = guess;
            usedGuesses.insert(guess);
        }
    }

    // Compute average of active players' guesses
    static double computeAverage(const vector<Player>& players) {
        double sum = 0;
        int    cnt = 0;
        for (const auto& p : players) {
            if (p.isActive()) { sum += p.currentGuess; ++cnt; }
        }
        return cnt > 0 ? sum / cnt : 0.0;
    }

    // Find the winner (closest to average; ties go to lowest guess index)
    static int findWinnerIndex(const vector<Player>& players, double average) {
        int    bestIdx  = -1;
        double bestDiff = numeric_limits<double>::max();

        for (int i = 0; i < (int)players.size(); ++i) {
            if (!players[i].isActive()) continue;
            double diff = fabs(players[i].currentGuess - average);
            if (diff < bestDiff) {
                bestDiff = diff;
                bestIdx  = i;
            }
        }
        return bestIdx;
    }

    // Apply results: winner wins, others lose a point
    static void applyResults(vector<Player>& players, int winnerIdx) {
        for (int i = 0; i < (int)players.size(); ++i) {
            if (!players[i].isActive()) continue;
            if (i == winnerIdx) players[i].winRound();
            else                players[i].losePoint();
        }
    }
};

// ─────────────────────────────────────────────
//  Display helpers
// ─────────────────────────────────────────────
void printSeparator(char c = '=', int width = 50) {
    cout << string(width, c) << "\n";
}

void printHeader(const string& title) {
    printSeparator();
    cout << "  " << title << "\n";
    printSeparator();
}

void printScoreboard(const vector<Player>& players) {
    printHeader("SCOREBOARD");
    cout << left << setw(14) << "  Player"
         << setw(8)  << "Points"
         << setw(10) << "Wins"
         << "Status\n";
    printSeparator('-');
    for (const auto& p : players) {
        cout << "  " << left << setw(12) << p.name
             << setw(8)  << p.points
             << setw(10) << p.roundsWon
             << (p.eliminated ? "ELIMINATED" : "Active") << "\n";
    }
    cout << "\n";
}

void printRoundResult(int roundNum,
                      const vector<Player>& players,
                      double average,
                      const string& winnerName) {
    printHeader("ROUND " + to_string(roundNum) + " RESULTS");
    cout << fixed << setprecision(2);
    cout << "  Average of guesses : " << average << "\n\n";
    cout << left << setw(14) << "  Player" << "Guess\n";
    printSeparator('-');
    for (const auto& p : players) {
        if (!p.isActive() && p.currentGuess == 0) continue; // skipped
        cout << "  " << left << setw(12) << p.name
             << p.currentGuess << "\n";
    }
    cout << "\n  🏆  Winner: " << winnerName << "\n\n";
}

// ─────────────────────────────────────────────
//  Game class — orchestrates everything
// ─────────────────────────────────────────────
class Game {
    vector<Player> players;
    int            roundNumber;
    bool           resumedSession;

public:
    Game() : roundNumber(0), resumedSession(false) {}

    // ── Setup ──────────────────────────────────
    void setup() {
        printHeader("STRATEGIC NUMBER GUESSING GAME");
        cout << "  " << NUM_PLAYERS << " players | "
             << MIN_GUESS << "-" << MAX_GUESS << " guesses | "
             << STARTING_POINTS << " points each\n\n";

        // Ask whether to resume a previous session
        if (hasSavedData()) {
            cout << "  A saved session was found.\n";
            cout << "  [1] Resume  [2] New game\n";
            int choice = InputValidator::getInt("  Choice: ", 1, 2);
            if (choice == 1) {
                resumeSession();
                return;
            }
            FileManager::clearSavedData();
        }

        newGame();
    }

    // ── New game ────────────────────────────────
    void newGame() {
        players.clear();
        roundNumber = 0;

        cout << "\n  Enter names for " << NUM_PLAYERS << " players:\n";
        set<string> usedNames;
        for (int i = 0; i < NUM_PLAYERS; ++i) {
            string name;
            while (true) {
                name = InputValidator::getString(
                    "    Player " + to_string(i + 1) + " name: ");
                if (usedNames.count(name)) {
                    cout << "    Name already taken. Choose another.\n";
                } else break;
            }
            usedNames.insert(name);
            players.emplace_back(name);
        }
        cout << "\n  Game ready! Good luck.\n\n";
    }

    // ── Resume session ──────────────────────────
    void resumeSession() {
        if (FileManager::loadScores(players)) {
            resumedSession = true;
            cout << "\n  Session restored!\n\n";
            printScoreboard(players);
        } else {
            cout << "  Failed to load session. Starting a new game.\n\n";
            FileManager::clearSavedData();
            newGame();
        }
    }

    // ── Check if only one player is left ────────
    int countActive() const {
        int cnt = 0;
        for (const auto& p : players) if (p.isActive()) ++cnt;
        return cnt;
    }

    // ── Single round ────────────────────────────
    void playRound() {
        ++roundNumber;
        printHeader("ROUND " + to_string(roundNumber));
        cout << "  Active players: " << countActive() << "\n\n";

        // Collect guesses
        RoundEngine::collectGuesses(players);

        // Compute result
        double avg     = RoundEngine::computeAverage(players);
        int    winIdx  = RoundEngine::findWinnerIndex(players, avg);
        string winName = players[winIdx].name;

        // Apply
        RoundEngine::applyResults(players, winIdx);

        // Display
        printRoundResult(roundNumber, players, avg, winName);
        printScoreboard(players);

        // Persist
        FileManager::appendHistory(roundNumber, players, winName, avg);
        FileManager::saveScores(players);
    }

    // ── Check for game over ──────────────────────
    bool isGameOver() const { return countActive() <= 1; }

    // ── Announce final winner ────────────────────
    void announceWinner() const {
        printHeader("GAME OVER");
        for (const auto& p : players) {
            if (p.isActive()) {
                cout << "\n  🎉  CHAMPION: " << p.name
                     << "  (Rounds won: " << p.roundsWon << ")\n\n";
                return;
            }
        }
        cout << "  All players eliminated — it's a draw!\n\n";
    }

    // ── Post-round menu ──────────────────────────
    bool askContinue() const {
        cout << "  [1] Next round\n"
             << "  [2] View match history\n"
             << "  [3] Quit (progress saved)\n";
        int choice = InputValidator::getInt("  Choice: ", 1, 3);
        if (choice == 2) {
            printHeader("MATCH HISTORY");
            FileManager::printHistory();
            return askContinue();
        }
        return (choice == 1);
    }

    // ── Main loop ────────────────────────────────
    void run() {
        setup();

        while (!isGameOver()) {
            playRound();
            if (isGameOver()) break;
            if (!askContinue()) {
                cout << "\n  Game saved. See you next time!\n\n";
                return;
            }
        }

        announceWinner();
        // Clean up save files when game ends naturally
        FileManager::clearSavedData();
    }

    // ── Check for existing save file ─────────────
    static bool hasSavedData() {
        ifstream f(SCORES_FILE);
        return f.good();
    }
};

// ─────────────────────────────────────────────
//  Entry point
// ─────────────────────────────────────────────
int main() {
    Game game;
    game.run();
    return 0;
}
// number_guessing_game