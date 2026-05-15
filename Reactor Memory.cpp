
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// ============================================================
//  BASE CLASS — Game (provided by instructor)
// ============================================================
class Game {
protected:
    string gameName;
public:
    Game(string name) : gameName(name) {}
    virtual void play() = 0;
    string getName() const { return gameName; }
    virtual ~Game() {}
};

// ============================================================
//  COMPOSITION CLASS 1 — ReactorCore
//  Tracks reactor temperature (rises on wrong, drops on right)
// ============================================================
class ReactorCore {
private:
    int temperature;   // 0 = cool, 100 = MELTDOWN

public:
    ReactorCore(int start = 30) : temperature(start) {}

    void heat(int amount) {
        temperature += amount;
        if (temperature > 100) temperature = 100;
    }

    void cool(int amount) {
        temperature -= amount;
        if (temperature < 0) temperature = 0;
    }

    bool isMeltdown() const { return temperature >= 100; }
    int  getTemp()    const { return temperature; }

    // Prints:  Temp: [####......] 40%  STABLE
    void display() const {
        int filled = temperature / 10;
        cout << "  Reactor Temp : [";
        for (int i = 0; i < filled; i++) cout << '#';
        for (int i = filled; i < 10; i++) cout << '.';
        cout << "] " << temperature << "%  ";

        if (temperature < 40)  cout << "STABLE\n";
        else if (temperature < 70)  cout << "WARNING\n";
        else if (temperature < 100) cout << "CRITICAL\n";
        else                        cout << "MELTDOWN!\n";
    }
};

// ============================================================
//  COMPOSITION CLASS 2 — SequenceBuffer
//  Stores and manages the growing reactor code sequence
// ============================================================
class SequenceBuffer {
private:
    int  sequence[20];   // stores code indices
    int  length;         // current sequence length
    static const int MAX_CODES = 5;

    // The 5 reactor codes
    string codes[MAX_CODES];

public:
    SequenceBuffer() : length(0) {
        codes[0] = "ALPHA";
        codes[1] = "DELTA";
        codes[2] = "GAMMA";
        codes[3] = "BETA";
        codes[4] = "SIGMA";
    }

    // Add one random code to sequence
    void addCode() {
        sequence[length] = rand() % MAX_CODES;
        length++;
    }

    int    getLength()           const { return length; }
    string getCode(int idx)      const { return codes[sequence[idx]]; }
    string getCodeName(int idx)  const { return codes[idx]; }
    int    getMaxCodes()         const { return MAX_CODES; }

    // Show full sequence to player
    void displaySequence() const {
        cout << "\n  >> ";
        for (int i = 0; i < length; i++) {
            cout << codes[sequence[i]];
            if (i < length - 1) cout << "  |  ";
        }
        cout << " <<\n";
    }

    // Show available codes to choose from
    void displayChoices() const {
        cout << "\n  Available codes:\n  ";
        for (int i = 0; i < MAX_CODES; i++) {
            cout << "[" << (i + 1) << "] " << codes[i] << "  ";
        }
        cout << "\n";
    }

    // Check if player input matches sequence position
    bool checkInput(int position, int choiceIndex) const {
        return sequence[position] == choiceIndex;
    }

    void reset() { length = 0; }
};

// ============================================================
//  DERIVED CLASS — ReactorMemory (inherits Game)
// ============================================================
class ReactorMemory : public Game {
private:

    // --- Composition ---
    ReactorCore    reactor;
    SequenceBuffer buffer;

    // --- Game state ---
    int score;
    int round;
    int bestRound;

    // --- File ---
    static const string SCORE_FILE;

    // --------------------------------------------------------
    //  Sarcastic AI comments
    // --------------------------------------------------------
    void aiComment(bool correct) const {
        string good[] = {
            "Station AI: \"Correct. The reactor thanks you. Barely.\"",
            "Station AI: \"Impressive memory. For a human.\"",
            "Station AI: \"Sequence accepted. Try not to mess up next time.\"",
            "Station AI: \"Lucky. But I will take it.\""
        };
        string bad[] = {
            "Station AI: \"Wrong code. Reactor heating. You are welcome.\"",
            "Station AI: \"Incorrect. Were you even watching?\"",
            "Station AI: \"That was painful. The reactor agrees.\"",
            "Station AI: \"Error. Error is also you right now.\""
        };
        if (correct) cout << "\n  " << good[rand() % 4] << "\n";
        else         cout << "\n  " << bad[rand() % 4] << "\n";
    }

    // --------------------------------------------------------
    //  Clear screen (cross platform)
    // --------------------------------------------------------
    void clearScreen() const {
        for (int i = 0; i < 30; i++) cout << "\n";
    }

    // --------------------------------------------------------
    //  Display HUD
    // --------------------------------------------------------
    void showHUD() const {
        cout << "\n";
        cout << "  +==========================================+\n";
        cout << "  |         REACTOR  MEMORY                  |\n";
        cout << "  |     ISS Omega   Core Meltdown Alert      |\n";
        cout << "  +==========================================+\n";
        reactor.display();
        cout << "  Round  : " << round << "\n";
        cout << "  Score  : " << score << "\n";
        cout << "  Best   : " << bestRound << " rounds\n";
        cout << "  +==========================================+\n";
    }

    // --------------------------------------------------------
    //  Intro banner
    // --------------------------------------------------------
    void showIntro() const {
        cout << "\n";
        cout << "  +============================================+\n";
        cout << "  |                                            |\n";
        cout << "  |           REACTOR MEMORY                   |\n";
        cout << "  |                                            |\n";
        cout << "  |  The ISS Omega reactor is overheating!     |\n";
        cout << "  |  A meteor strike scrambled the cooling     |\n";
        cout << "  |  system codes.                             |\n";
        cout << "  |                                            |\n";
        cout << "  |  Watch the sequence of reactor codes       |\n";
        cout << "  |  flash on screen — then repeat them       |\n";
        cout << "  |  exactly in order.                         |\n";
        cout << "  |                                            |\n";
        cout << "  |  Each round adds one more code.            |\n";
        cout << "  |  Wrong input heats the reactor.            |\n";
        cout << "  |  Correct input cools it down.              |\n";
        cout << "  |  Reactor hits 100% = MELTDOWN!             |\n";
        cout << "  |                                            |\n";
        cout << "  +============================================+\n\n";
    }

    // --------------------------------------------------------
    //  Fake delay using a loop (no sleep needed)
    // --------------------------------------------------------
    void pause() const {
        cout << "\n  Memorise the sequence above...\n";
        cout << "  Press ENTER when ready to enter codes: ";
        cin.get();
        clearScreen();
    }

    // --------------------------------------------------------
    //  Save / load leaderboard
    // --------------------------------------------------------
    void saveScore() {
        int savedBest = 0;
        ifstream in(SCORE_FILE.c_str());
        if (in.is_open()) { in >> savedBest; in.close(); }

        if (round > savedBest) {
            ofstream out(SCORE_FILE.c_str());
            if (out.is_open()) {
                out << round;
                out.close();
                cout << "\n  *** NEW BEST ROUND SAVED! ***\n";
            }
            bestRound = round;
        }
    }

    void loadBest() {
        ifstream in(SCORE_FILE.c_str());
        if (in.is_open()) { in >> bestRound; in.close(); }
        else bestRound = 0;
    }

    void showLeaderboard() const {
        cout << "\n  Best Round Ever: " << bestRound << " rounds\n";
    }

    // --------------------------------------------------------
    //  Play one round
    //  Returns true if player got sequence correct
    // --------------------------------------------------------
    bool playRound() {

        // Add one new code to sequence
        buffer.addCode();

        showHUD();

        cout << "\n   WATCH THE REACTOR CODES:\n";
        buffer.displaySequence();

        pause();   // player memorises then presses enter

        showHUD();
        cout << "\n  Now enter the sequence — one code at a time.\n";
        buffer.displayChoices();

        // Player enters each code
        for (int i = 0; i < buffer.getLength(); i++) {

            cout << "\n  Code " << (i + 1) << " of "
                << buffer.getLength() << ": ";

            int choice;
            bool validInput = false;

            while (!validInput) {
                if (cin >> choice) {
                    if (choice >= 1 && choice <= buffer.getMaxCodes()) {
                        validInput = true;
                    }
                    else {
                        cout << "  Enter a number between 1 and "
                            << buffer.getMaxCodes() << ": ";
                    }
                }
                else {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "  Enter a number: ";
                }
            }
            cin.ignore();

            int choiceIdx = choice - 1;

            if (buffer.checkInput(i, choiceIdx)) {
                cout << "  ✅ " << buffer.getCodeName(choiceIdx) << " — CORRECT!";
                score += 10 * round;
                reactor.cool(5);
                aiComment(true);
            }
            else {
                cout << "  ❌ " << buffer.getCodeName(choiceIdx)
                    << " — WRONG! (correct was: "
                    << buffer.getCode(i) << ")";
                reactor.heat(20);
                score = max(0, score - 15);
                aiComment(false);

                if (reactor.isMeltdown()) return false;

                // Skip rest of sequence on wrong answer
                cout << "\n  Sequence broken! Round failed.\n";
                return false;
            }

            if (reactor.isMeltdown()) return false;
        }

        // Full sequence correct
        cout << "\n  ✅ FULL SEQUENCE CORRECT! Round " << round << " complete!\n";
        score += 50;
        reactor.cool(10);
        return true;
    }

public:

    // ---- Constructor ----
    ReactorMemory()
        : Game("Reactor Memory"),
        reactor(30), score(0), round(1), bestRound(0) {
        loadBest();
    }

    // ---- play() — overrides Game (POLYMORPHISM) ----
    void play() override {

        // Reset everything
        reactor = ReactorCore(30);
        buffer = SequenceBuffer();
        score = 0;
        round = 1;
        loadBest();

        showIntro();
        showLeaderboard();

        cout << "\n  Press ENTER to begin emergency protocol...";
        cin.ignore(); cin.get();

        bool alive = true;

        // Main game loop
        while (alive && !reactor.isMeltdown()) {

            alive = playRound();

            if (alive) {
                showHUD();
                cout << "\n  Round " << round << " complete! ";
                cout << "Reactor cooling...\n";

                if (round >= 10) {
                    cout << "\n  *** YOU SURVIVED 10 ROUNDS! LEGENDARY! ***\n";
                    score += 200;
                    break;
                }

                cout << "  Press ENTER for next round (sequence grows)...";
                cin.get();
                round++;
            }
        }

        // Final screen
        showHUD();
        cout << "\n  +==========================================+\n";
        if (round >= 10) {
            cout << "  | *** REACTOR STABLE — MISSION COMPLETE!***|\n";
            cout << "  | Station AI: \"Fine. You are adequate.\"    |\n";
        }
        else if (reactor.isMeltdown()) {
            cout << "  | ***  REACTOR MELTDOWN — STATION LOST  ***|\n";
            cout << "  | Station AI: \"I told you. Nobody listens.\"|\n";
        }
        else {
            cout << "  | ***  SEQUENCE BROKEN — REACTOR CRITICAL ***|\n";
            cout << "  | Station AI: \"So close. Yet so far away.\" |\n";
        }
        cout << "  |------------------------------------------|\n";
        cout << "  | Rounds Survived : " << (round - (alive ? 0 : 1))
            << "                      |\n";
        cout << "  | Final Score     : " << score
            << "                    |\n";
        cout << "  +==========================================+\n";

        saveScore();
        showLeaderboard();
        cout << "\n  Thanks for playing Reactor Memory!\n\n";
    }
};

const string ReactorMemory::SCORE_FILE = "reactor_scores.txt";

// ============================================================
//  MAIN — Polymorphic Game Hub
// ============================================================
int main() {
    srand(static_cast<unsigned>(time(0)));

    cout << "\n  Welcome to Reactor Memory. Don't let the core meltdown!\n";
    Game* g = new ReactorMemory();
    g->play();
    delete g;
    return 0;
}