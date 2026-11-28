

#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>

using namespace std;

// ==========================================
// ENUMERATIONS (Module 1)
// ==========================================

enum GameState {
    Menu,
    Playing,
    Won,
    Lost,
    Exit
};

enum MenuChoice {
    NewGame = 1,
    ScoreBoardChoice,
    About,
    Rules,
    Quit
};

enum WordRow {
    Word1 = 1,
    Word2
};
void setColor(int color);   // 7=white 10=green 11=cyan 12=red 14=yellow
// ==========================================
// STRUCTURES (Module 1 & Module 5)
// ==========================================

struct Tile {
    char tileLetter;
    bool filled;

    Tile() {
        tileLetter = ' ';
        filled = false;
    }
};

struct Clue {
    char clueLetter;
    int cluePosition;
    WordRow clueRow;

    Clue() {
        clueLetter = ' ';
        cluePosition = 0;
        clueRow = Word1;
    }

    Clue(char letter, int pos, WordRow row) {
        clueLetter = letter;
        cluePosition = pos;
        clueRow = row;
    }
};

struct Location {
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    Location() {
        locName = "";
        letterClueLoc = ' ';
        boardPosLoc = 0;
        locRow = Word1;
        locSearchFlag = false;
    }
};

// ==========================================
// GENERIC TEMPLATE CLASS: DynamicArray<T> (Module 8)
// ==========================================

// Generic dynamic array template managing heap memory safely with deep copy.
// Replaces raw DMA pointers in TileRack, Cottage, and Scrabble.
template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

public:
    // Allocates dynamic array of given size (defaults to 1 if non-positive).
    // Initializes elements using default constructor of T.
    DynamicArray(int initialSize = 1) {
        size = (initialSize > 0) ? initialSize : 1;
        data = new T[size];
    }

    // Deep copy constructor allocating separate heap memory for elements.
    // Prevents shallow copy pointer aliasing between DynamicArray objects.
    DynamicArray(const DynamicArray<T>& other) {
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // Overloaded assignment operator performing deep copy with self-assignment guard.
    // Releases existing memory before allocating and copying new elements.
    DynamicArray<T>& operator=(const DynamicArray<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Destructor freeing dynamically allocated array memory.
    // Sets pointer to nullptr to prevent dangling pointer access.
    ~DynamicArray() {
        delete[] data;
        data = nullptr;
    }

    // Returns total capacity/size of the dynamic array.
    // Const-qualified so it can be called on const objects.
    int getSize() const {
        return size;
    }

    // Returns element at the given 0-based index after bounds validation.
    // Throws out_of_range if index is outside [0, size - 1].
    T get(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("DynamicArray index out of bounds in get()");
        }
        return data[index];
    }

    // Sets element value at the given 0-based index after bounds validation.
    // Throws out_of_range if index is outside [0, size - 1].
    void set(int index, const T& value) {
        if (index < 0 || index >= size) {
            throw out_of_range("DynamicArray index out of bounds in set()");
        }
        data[index] = value;
    }

    // Subscript operator providing direct mutable element access with bounds check.
    // Throws out_of_range if index is invalid.
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("DynamicArray index out of bounds in operator[]");
        }
        return data[index];
    }

    // Const subscript operator providing read-only element access with bounds check.
    // Throws out_of_range if index is invalid.
    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("DynamicArray index out of bounds in const operator[]");
        }
        return data[index];
    }
};

// ==========================================
// CLUE SYSTEM: TILERACK CLASS (Modules 5, 7 & 8)
// ==========================================

class TileRack {
private:
    // --- Old Raw DMA (Module 5) Commented Out for Module 8 ---
    // Tile* tiles;
    DynamicArray<Tile> tiles;
    int capacity;
    int count;

public:
    TileRack(int cap = 7);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    bool isFull() const;
    bool isEmpty() const;
    int getCount() const;
    int getCapacity() const;

    bool addTile(const Clue& clue);
    bool removeTile(int position);
    void displayRack() const;
};

// ==========================================
// CHARACTER HIERARCHY (Module 3 & Module 5)
// ==========================================

class Character {
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewedFlag;

public:
    Character(string name, string role, string nat, bool culprit) {
        characterName = name;
        characterRole = role;
        nationality = nat;
        isCulprit = culprit;
        interviewedFlag = false;
    }

    virtual ~Character() {}

    virtual void display() const = 0;
    virtual Clue getClue() const = 0;

    string getName() const { return characterName; }
    string getRole() const { return characterRole; }
    string getNationality() const { return nationality; }
    bool getIsCulprit() const { return isCulprit; }
    void setCulprit(bool status) { isCulprit = status; }
    bool isInterviewed() const { return interviewedFlag; }
    void setInterviewed(bool status) { interviewedFlag = status; }
};

class Detective : public Character {
private:
    int credibility;
    int turns;
    string solvedWords;
    TileRack rackWord1;
    TileRack rackWord2;

public:
    Detective(string name)
        : Character(name, "Detective", "Malay", false), rackWord1(7), rackWord2(8) {
        credibility = 100;
        turns = 0;
        solvedWords = "";
    }

    void display() const override {
        cout << "Detective: " << characterName << " | Credibility: " << credibility << " | Turns: " << turns << endl;
    }

    Clue getClue() const override {
        return Clue();
    }

    int getCredibility() const { return credibility; }
    void setCredibility(int cred) { credibility = cred; }
    void loseCredibility(int amt) {
        credibility -= amt;
        if (credibility < 0) credibility = 0;
    }
    int getTurns() const { return turns; }
    void useTurn() { turns++; }

    bool collectClue(const Clue& clue) {
        if (clue.clueRow == WordRow::Word1) {
            return rackWord1.addTile(clue);
        }
        else {
            return rackWord2.addTile(clue);
        }
    }

    void displayRacks() const {
        cout << "Word 1 ";
        rackWord1.displayRack();
        cout << "Word 2 ";
        rackWord2.displayRack();
    }
};

class Victim : public Character {
private:
    char letterClueChar;
    int boardPosChar;
    WordRow clueRowChar;

public:
    Victim(string name, string nat, char letter, int pos) : Character(name, "Victim", nat, false) {
        letterClueChar = letter;
        boardPosChar = pos;
        clueRowChar = Word2;
    }

    void display() const override {
        cout << "Victim -> Name: " << characterName << " | Nationality: " << nationality << endl;
    }

    char getLetter() const { return letterClueChar; }
    int getPosition() const { return boardPosChar; }
    Clue getClue() const override { return Clue(letterClueChar, boardPosChar, clueRowChar); }
};

class Suspect : virtual public Character {
protected:
    char letterClueChar;
    int boardPosChar;
    WordRow clueRowChar;

public:
    Suspect(string name, string role, string nat, bool culprit, char letter, int pos)
        : Character(name, role, nat, culprit) {
        letterClueChar = letter;
        boardPosChar = pos;
        clueRowChar = Word2;
    }

    char getLetter() const { return letterClueChar; }
    int getPosition() const { return boardPosChar; }
    WordRow getRow() const { return clueRowChar; }
    Clue getClue() const override { return Clue(letterClueChar, boardPosChar, clueRowChar); }
};

class BusinessRelations : virtual public Suspect {
public:
    BusinessRelations(string name, string role, string nat, bool culprit, char letter, int pos)
        : Character(name, role, nat, culprit), Suspect(name, role, nat, culprit, letter, pos) {
    }
};

class HouseHelp : virtual public Suspect {
public:
    HouseHelp(string name, string role, string nat, bool culprit, char letter, int pos)
        : Character(name, role, nat, culprit), Suspect(name, role, nat, culprit, letter, pos) {
    }
};

class CloseRelations : virtual public Suspect {
public:
    CloseRelations(string name, string role, string nat, bool culprit, char letter, int pos)
        : Character(name, role, nat, culprit), Suspect(name, role, nat, culprit, letter, pos) {
    }
};

class Cook : public HouseHelp {
public:
    Cook(string name, string nat, bool culprit, char letter, int pos)
        : Character(name, "Cook", nat, culprit), Suspect(name, "Cook", nat, culprit, letter, pos), HouseHelp(name, "Cook", nat, culprit, letter, pos) {
    }

    void display() const override {
        cout << "Cook: " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

class Guard : public HouseHelp {
public:
    Guard(string name, string nat, bool culprit, char letter, int pos)
        : Character(name, "Guard", nat, culprit), Suspect(name, "Guard", nat, culprit, letter, pos), HouseHelp(name, "Guard", nat, culprit, letter, pos) {
    }

    void display() const override {
        cout << "Guard: " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

class Servant : public HouseHelp {
public:
    Servant(string name, string nat, bool culprit, char letter, int pos)
        : Character(name, "Servant", nat, culprit), Suspect(name, "Servant", nat, culprit, letter, pos), HouseHelp(name, "Servant", nat, culprit, letter, pos) {
    }

    void display() const override {
        cout << "Servant: " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

class Partner : public BusinessRelations {
private:
    string partnerNum;
public:
    Partner(string name, string pNum, string nat, bool culprit, char letter, int pos)
        : Character(name, "Partner " + pNum, nat, culprit), Suspect(name, "Partner " + pNum, nat, culprit, letter, pos), BusinessRelations(name, "Partner " + pNum, nat, culprit, letter, pos), partnerNum(pNum) {
    }

    void display() const override {
        cout << "Partner " << partnerNum << ": " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

class Child : public CloseRelations {
public:
    Child(string name, string nat, bool culprit, char letter, int pos)
        : Character(name, "Child", nat, culprit), Suspect(name, "Child", nat, culprit, letter, pos), CloseRelations(name, "Child", nat, culprit, letter, pos) {
    }

    void display() const override {
        cout << "Owner's Child: " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

class PersonalAssistant : public BusinessRelations, public CloseRelations {
public:
    PersonalAssistant(string name, string nat, bool culprit, char letter, int pos)
        : Character(name, "PA", nat, culprit),
        Suspect(name, "PA", nat, culprit, letter, pos),
        BusinessRelations(name, "PA", nat, culprit, letter, pos),
        CloseRelations(name, "PA", nat, culprit, letter, pos) {
    }

    void display() const override {
        cout << "Personal Assistant (PA): " << characterName << " | Nationality: " << nationality << (isCulprit ? " [CULPRIT]" : "") << endl;
    }
};

// ==========================================
// GAME BOARDS - TEMPLATE DYNAMIC ARRAY (Modules 4 & 8)
// ==========================================

class Cottage {
private:
    static const int TOTAL_LOCATIONS = 7;
    // --- Old Raw DMA (Module 4) Commented Out for Module 8 ---
    // Location* locations;
    DynamicArray<Location> locations;

public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    bool loadLocationsFromFile(const string& filename, int culpritColIndex);
    int getLocationCount() const;
    bool isLocationSearched(int index) const;
    Clue getLocationClue(int index) const;
    void displayLocations() const;
    Clue searchLocation(int index);
};

class Scrabble {
private:
    static const int NUM_ROWS = 2;
    static const int WORD1_LEN = 7;
    static const int WORD2_LEN = 8;

    // --- Old Raw Jagged DMA (Module 4) Commented Out for Module 8 ---
    // Tile** board;
    DynamicArray<Tile> word1Board;
    DynamicArray<Tile> word2Board;
    string targetWord1;
    string targetWord2;

public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void setTargetWords(string w1, string w2);
    string getTargetWord1() const { return targetWord1; }
    string getTargetWord2() const { return targetWord2; }
    bool placeAndRevealLetter(const Clue& clue);
    bool placeAndRevealLetter(WordRow row, int position, char letter);
    bool isRowComplete(WordRow row) const;
    void displayBoard() const;
};

// ==========================================
// LEADER / SCORE BOARD CLASS (Module 6)
// ==========================================

class ScoreBoard {
private:
    string filePath;

public:
    ScoreBoard(string path = "leader/scoreBoard.txt");
    void displayScores() const;
    bool addScore(const string& detectiveName, const string& result, int credibility, int turnsLeft, const string& culpritRole, const string& date);
};

// ==========================================
// GAME ENGINE CLASS (Modules 2-7)
// ==========================================

class GameEngine {
private:
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    int currentCredibility;
    int turnsUsed;
    string detectiveName;
    string selectedCulpritRole;
    int selectedCulpritCol; // 1=Cook, 2=Guard, 3=Servant, 4=P1, 5=P2, 6=PA, 7=Child
    GameState state;

    Character* characters[8]; // 1 Victim + 7 Suspects loaded from characters.txt
    ScoreBoard scoreBoard;

    void clearCharacters();
    bool selectCulpritFromClueFile(const string& filename, string& word1, string& word2);
    bool loadCharactersFromFile(const string& filename, int culpritColIndex);

public:
    GameEngine();
    ~GameEngine();

    bool loadRules();
    void displayAbout();
    void displayRules();
    void displayScoreBoard();
    void showMainMenu();
    void startNewGame();

    GameState getState() const;
    void setState(GameState newState);
};

// ==========================================
// EXCEPTION HANDLING HIERARCHY (Module 7)
// ==========================================

// Base class for all custom exceptions in The Locker Heist.
// Ensures every error message starts with "HEIST ERROR: ".
class GameException {
protected:
    string errorMessage;

public:
    GameException(const string& msg) {
        errorMessage = "HEIST ERROR: " + msg;
    }

    virtual ~GameException() {}

    virtual string what() const {
        return errorMessage;
    }
};

// Thrown when attempting to add a tile to a TileRack that has reached full capacity.
// Derived from GameException to categorize rack overflow errors.
class RackFullException : public GameException {
public:
    RackFullException(const string& msg) : GameException(msg) {}
};

// Thrown when attempting to remove or access a tile from an empty TileRack.
// Derived from GameException to categorize empty rack operations.
class RackEmptyException : public GameException {
public:
    RackEmptyException(const string& msg) : GameException(msg) {}
};

// Thrown when an invalid index or board slot position is accessed.
// Derived from GameException to handle out-of-bounds or occupied slot errors.
class InvalidPositionException : public GameException {
public:
    InvalidPositionException(const string& msg) : GameException(msg) {}
};

// Thrown when a placed letter or guessed word does not match the culprit profile.
// Derived from GameException to handle word and letter mismatch errors.
class InvalidWordException : public GameException {
public:
    InvalidWordException(const string& msg) : GameException(msg) {}
};

// Thrown when attempting to re-visit an already searched location or character.
// Derived from GameException to handle duplicate investigation steps.
class AlreadyVisitedException : public GameException {
public:
    AlreadyVisitedException(const string& msg) : GameException(msg) {}
};

// Thrown when a required game data file is missing, unreadable, or corrupted.
// Derived from GameException to handle File I/O failures cleanly.
class FileAccessException : public GameException {
public:
    FileAccessException(const string& msg) : GameException(msg) {}
};

// ==========================================
// OPERATOR OVERLOADING - NON-MEMBER FUNCTIONS (Module 11)
// ==========================================

// Two clues are equal when letter, position and word row all match.
bool operator==(const Clue& first, const Clue& second);

// Two clues are different when they are not equal.
bool operator!=(const Clue& first, const Clue& second);

// Prints a clue like: Letter 'A' at position 3 of Word 1
ostream& operator<<(ostream& out, const Clue& clue);

// Prints a character like: Cook: Mr.Enzo (Italian)
ostream& operator<<(ostream& out, const Character& character);

// Adds a clue to a TileRack using += (calls addTile, exceptions pass through).
TileRack& operator+=(TileRack& rack, const Clue& clue);

// ==========================================
// SINGLETON: GameSession (Module 12)
// ==========================================

// Only one GameSession can exist in the whole program.
// It remembers the detective, the culprit role and a log of events.
class GameSession {
private:
    static GameSession* instance;
    string detectiveName;
    string culpritRole;
    DynamicArray<string> eventLog;
    int eventCount;

    // Private constructor, copy constructor, assignment and destructor
    // stop anyone from creating or copying a second GameSession.
    GameSession();
    GameSession(const GameSession& other);
    GameSession& operator=(const GameSession& other);
    ~GameSession();

public:
    static GameSession* getInstance();
    static void destroyInstance();

    void startSession(const string& name, const string& role);
    void logEvent(const string& message);
    void displaySessionSummary() const;
};

// ==========================================
// CLASS RELATIONSHIPS: CaseFile (Module 10)
// ==========================================

// CaseFile keeps one investigation together.
// COMPOSITION: it owns a Detective, a Cottage and a Scrabble board (they die with it).
// AGGREGATION: it only points to the 8 Characters, GameEngine owns and deletes them.
class CaseFile {
private:
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    Character* suspects[8];
    int actionCount;

public:
    CaseFile(string detectiveName);

    void setup(const string& locationsFile, int culpritCol, const string& word1, const string& word2, Character* roster[8]);

    Detective& getDetective();
    Cottage& getCottage();
    Scrabble& getScrabble();
    Character* getCharacter(int index) const;
    int getActionCount() const;

    // Prefix and postfix ++ both increase the number of completed actions.
    CaseFile& operator++();
    CaseFile operator++(int);

    friend ostream& operator<<(ostream& out, const CaseFile& caseFile);
};

// ==========================================
// POLYMORPHISM: Investigation actions (Module 9)
// ==========================================

// Abstract base class: every investigation step must be able to perform() and describe() itself.
class InvestigationAction {
public:
    virtual ~InvestigationAction() {}
    virtual Clue perform() = 0;
    virtual string describe() const = 0;
};

// Searches one cottage location and puts the clue on the rack and the board.
class SearchLocationAction : public InvestigationAction {
private:
    CaseFile& caseFile;
    int locationIndex;

public:
    SearchLocationAction(CaseFile& file, int index);
    Clue perform() override;
    string describe() const override;
};

// Interviews one character and puts the clue on the rack and the board.
class InterviewAction : public InvestigationAction {
private:
    CaseFile& caseFile;
    Character* target;

public:
    InterviewAction(CaseFile& file, int characterIndex);
    Clue perform() override;
    string describe() const override;
};

// ==========================================
// PHASE 3 DEMO (temporary, Phase 4 will replace it with real gameplay)
// ==========================================

// Shows Modules 9 to 12 working together once a new game has started.
void runPhase3Demo(const string& detectiveName, const string& word1, const string& word2, int culpritCol, Character* roster[8]);

#endif // HEIST_H#pragma once
