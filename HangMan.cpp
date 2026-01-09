#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <random>
#include <cctype>

using namespace std;

vector<vector<string>> initPools() {
    vector<string> easy = {
        "cat","dog","sun","run","pen","box","car","bus","bed","cup",
        "man","boy","girl","mom","dad","eat","sit","top","red","blue",
        "book","ball","fish","tree","rain","star","milk","food","play","game",
        "home","love","work","walk","jump","hand","foot","door","room","shop"
    };

    vector<string> medium = {
        "chair","table","phone","light","water","bread","fruit","grass","house","plant",
        "clock","watch","smile","laugh","sleep","dream","clean","dirty","happy","angry",
        "music","dance","story","movie","sport","train","plane","truck","beach","river",
        "stone","earth","cloud","fire","wind","snow","glass","metal","paper","money",
        "shirt","dress","shoes","pants","socks","sugar","salt","sweet","spicy",
        "green","black","white","brown","small","large","quick","slow","open","close"
    };

    vector<string> hard = {
        "school","college","office","market","doctor","nurse","driver","farmer","police","lawyer",
        "friend","family","people","animal","nature","forest","desert","ocean","island","garden",
        "future","past","present","memory","reason","logic","brain","heart","spirit","energy",
        "system","method","theory","result","effect","cause","power","force","speed","value",
        "number","figure","symbol","letter","word","phrase","sound","voice","music","rhythm",
        "travel","journey","ticket","hotel","guest","visit","tour","guide","map","place",
        "nation","state","city","town","world","earth","space","stars","moon","planet",
        "health","disease","fever","cough","pain","blood","virus","cancer","create","design",
        "build","write","read","learn","teach","study","exam","score","strong","weak",
        "brave","smart","quiet","loud","clear","sharp","smooth"
    };

    return vector<vector<string>>{easy, medium, hard};
}

int selectMode() {
    cout << "Select Mode:\n1) Easy\n2) Medium\n3) Hard\nChoose (1-3): ";
    int mode = 1;
    if (!(cin >> mode) || mode < 1 || mode > 3) mode = 1;
    return mode - 1; 
}

string pickRandomWord(const vector<vector<string>> &pools, int modeIndex) {
    int idx = modeIndex;
    if (idx < 0) idx = 0;
    if (idx >= (int)pools.size()) idx = (int)pools.size() - 1;
    const vector<string> &pool = pools[idx];
    if (pool.empty()) return string("hangman");
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<size_t> dist(0, pool.size() - 1);
    return pool[dist(gen)];
}

void displayMasked(const string &word, const set<char> &guessed) {
    cout << '\n';
    for (char ch : word) {
        if (guessed.count(tolower(ch))) cout << ch << ' ';
        else cout << "_ ";
    }
    cout << "\n";
}

int playGame(const string &word) {
    string lower = word;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    set<char> guessed;
    const int maxWrong = 6;
    int wrong = 0;

    while (true) {
        displayMasked(lower, guessed);

        bool allRevealed = true;
        for (char ch : lower) if (!guessed.count(ch)) { allRevealed = false; break; }
        if (allRevealed) { cout << "\nYou Win! Word: " << lower << "\n"; return 0; }

        cout << "\nEnter a letter: ";
        char guess;
        cin >> guess;
        guess = tolower(guess);
        if (!isalpha(guess)) { cout << "Please enter a letter.\n"; continue; }
        if (guessed.count(guess)) { cout << "Already guessed.\n"; continue; }

        if (lower.find(guess) != string::npos) {
            guessed.insert(guess);
            cout << "Good!\n";
        } else {
            wrong++;
            cout << "Wrong! (" << wrong << "/" << maxWrong << ")\n";
            guessed.insert(guess);
        }

        if (wrong >= maxWrong) {
            cout << "\nYou Lose. Word was: " << lower << "\n";
            return 1;
        }
    }
}

int main() {
    auto pools = initPools();
    int mode = selectMode();
    string word = pickRandomWord(pools, mode);
    return playGame(word);
}