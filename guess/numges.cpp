#include <iostream>
#include <random>
#include <limits>
#include <optional>
using namespace std;
enum class Result { TooLow, TooHigh, Correct };

class Game {
public:
    Game(int maxNumber, int maxTries);

    Result guess(int n);            // counts the try, compares with the secret
    bool isOver() const;            // won, or out of tries
    bool isWon() const;
    int triesUsed() const;
    int triesLeft() const;
    int secret() const;             // for the "You lose" message
    int maxNumber() const;

private:
    int secret_;
    int maxNumber_;
    int maxTries_;
    int triesUsed_{0};
    bool won_{false};
};
optional<int> readInt() {
    int n{0};
    while (true) {
        if (cin >> n) {
            return n;
        }
        if (cin.eof()) {
            return nullopt;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number!" << endl;
    }
}

int main() {
    
    int versuch{0};
    int max_versuch{7};
    bool won{false};

    cout << "I'm thinking of a number between 1 and 100! Guess what it is." << endl;

    while (versuch < max_versuch) {
        optional<int> guess{readInt()};
        if (!guess) {
            cout << "\nInput ended. Goodbye!" << endl;
            return 0;
        }

        int numm{*guess};
        if (numm < 1 || numm > 100) {
            cout << "The number is not in the range. Please choose between 1 and 100!" << endl;
            continue;
        }

        ++versuch;
        if (secret == numm) {
            cout << "You are right!" << endl;
            cout << "It took you " << versuch << " tries." << endl;
            won = true;
            break;
        } else if (secret > numm) {
            cout << "Too low! " << max_versuch - versuch << " tries left" << endl;
        } else {
            cout << "Too high! " << max_versuch - versuch << " tries left" << endl;
        }
    }

    if (!won) {
        cout << "You lose! The number was " << secret << "." << endl;
    }
}