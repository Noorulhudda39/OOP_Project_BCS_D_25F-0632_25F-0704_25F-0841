#include <windows.h>
#include "heist.h"
#include <cstring>

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Initializes DynamicArray<Tile> with the given capacity.
// Sets initial tile count to zero.
TileRack::TileRack(int cap) : tiles((cap > 0) ? cap : 7) {
    capacity = (cap > 0) ? cap : 7;
    count = 0;
    // --- Old Raw DMA Commented Out ---
    // tiles = new Tile[capacity];
}

// Performs a deep copy of another TileRack object using DynamicArray<Tile>.
// Relies on DynamicArray copy constructor to prevent shallow copy issues.
TileRack::TileRack(const TileRack& other) : tiles(other.tiles) {
    capacity = other.capacity;
    count = other.count;

}

// Overloads assignment operator using DynamicArray<Tile> deep copy assignment.
// Updates capacity and count safely.
TileRack& TileRack::operator=(const TileRack& other) {
    if (this != &other) {
        // --- Old Raw DMA Commented Out ---
        // delete[] tiles;
        // capacity = other.capacity;
        // count = other.count;
        // tiles = new Tile[capacity];
        // for (int i = 0; i < capacity; i++) {
        //     tiles[i] = other.tiles[i];
        // }
        tiles = other.tiles;
        capacity = other.capacity;
        count = other.count;
    }
    return *this;
}

// Destructor relies on DynamicArray<Tile> destructor for automatic cleanup.
// Prevents memory leaks when TileRack goes out of scope.
TileRack::~TileRack() {
    // --- Old Raw DMA Commented Out ---
    // delete[] tiles;
    // tiles = nullptr;
}

bool TileRack::isFull() const { return count >= capacity; }
bool TileRack::isEmpty() const { return count == 0; }
int TileRack::getCount() const { return count; }
int TileRack::getCapacity() const { return capacity; }

// Validates position and slot occupancy before checking whether the rack is full.
// Throws InvalidPositionException or RackFullException on invalid operations.
bool TileRack::addTile(const Clue& clue) {
    int index = clue.cluePosition - 1;
    if (index < 0 || index >= capacity) {
        throw InvalidPositionException("Invalid position for TileRack: " + to_string(clue.cluePosition));
    }
    if (tiles[index].filled) {
        throw InvalidPositionException("Tile at position " + to_string(clue.cluePosition) + " is already occupied in the rack.");
    }
    if (isFull()) {
        throw RackFullException("TileRack is already full! Cannot add more tiles.");
    }
    tiles[index].tileLetter = clue.clueLetter;
    tiles[index].filled = true;
    count++;
    return true;
}

// Removes a tile from the specified 1-based position in the rack.
// Throws RackEmptyException or InvalidPositionException if operation is invalid.
bool TileRack::removeTile(int position) {
    if (isEmpty()) {
        throw RackEmptyException("TileRack is empty! Nothing to remove.");
    }
    int index = position - 1;
    if (index < 0 || index >= capacity || !tiles[index].filled) {
        throw InvalidPositionException("No tile found at position " + to_string(position) + " to remove.");
    }
    tiles[index].tileLetter = ' ';
    tiles[index].filled = false;
    count--;
    return true;
}

// Displays all currently stored letters and their positions in the rack.
// Prints (empty) if no tiles have been collected yet.
void TileRack::displayRack() const {
    cout << "Rack (" << count << "/" << capacity << "): ";
    if (isEmpty()) {
        cout << "(empty)" << endl;
        return;
    }
    for (int i = 0; i < capacity; i++) {
        if (tiles[i].filled) {
            cout << "[" << tiles[i].tileLetter << ":Pos " << (i + 1) << "] ";
        }
    }
    cout << endl;
}

// ==========================================
// COTTAGE CLASS IMPLEMENTATION (Modules 4, 6, 7 & 8)
// ==========================================

// Initializes DynamicArray<Location> with TOTAL_LOCATIONS (7).
// Replaces raw Location* heap allocation.
Cottage::Cottage() : locations(TOTAL_LOCATIONS) {
    // --- Old Raw DMA Commented Out ---
    // locations = new Location[TOTAL_LOCATIONS];
}

// Performs a deep copy of another Cottage object via DynamicArray<Location>.
// Ensures independent copies of all 7 Location structs.
Cottage::Cottage(const Cottage& other) : locations(other.locations) {
    // --- Old Raw DMA Commented Out ---
    // locations = new Location[TOTAL_LOCATIONS];
    // for (int i = 0; i < TOTAL_LOCATIONS; i++) {
    //     locations[i] = other.locations[i];
    // }
}

// Overloads assignment operator using DynamicArray<Location> deep copy.
// Safely copies all location states.
Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) {
        // --- Old Raw DMA Commented Out ---
        // delete[] locations;
        // locations = new Location[TOTAL_LOCATIONS];
        // for (int i = 0; i < TOTAL_LOCATIONS; i++) {
        //     locations[i] = other.locations[i];
        // }
        locations = other.locations;
    }
    return *this;
}

// Destructor relies on DynamicArray<Location> destructor for automatic cleanup.
// Eliminates manual delete[] management.
Cottage::~Cottage() {
    // --- Old Raw DMA Commented Out ---
    // delete[] locations;
    // locations = nullptr;
}

// Reads location names, positions, and culprit-specific letters from locations.txt.
// Throws FileAccessException if the file is missing, corrupted, or has invalid numbers.
bool Cottage::loadLocationsFromFile(const string& filename, int culpritColIndex) {
    if (culpritColIndex < 1 || culpritColIndex > 7) {
        throw FileAccessException("Invalid culprit column index for " + filename);
    }

    ifstream file(filename);
    if (!file.is_open()) {
        throw FileAccessException("Could not open " + filename + ". Verify file exists.");
    }

    string line;
    if (!getline(file, line)) {
        file.close();
        throw FileAccessException(filename + " is empty or corrupted.");
    }

    int rowIdx = 0;
    while (getline(file, line) && rowIdx < TOTAL_LOCATIONS) {
        if (line.empty()) continue;

        stringstream ss(line);
        string tokens[9];
        string token;
        int col = 0;

        // Check array boundary BEFORE calling getline so tokens[col] is never accessed out of bounds
        while (col < 9 && getline(ss, token, '|')) {
            tokens[col] = token;
            col++;
        }

        if (col < 9 || tokens[1].empty() || tokens[1 + culpritColIndex].empty()) {
            file.close();
            throw FileAccessException("Corrupted row format in " + filename + " at line " + to_string(rowIdx + 2));
        }

        int parsedPos = 0;
        try {
            parsedPos = stoi(tokens[1]);
        }
        catch (const exception&) {
            file.close();
            throw FileAccessException("Invalid numeric position in " + filename + " at line " + to_string(rowIdx + 2));
        }

        locations[rowIdx].locName = tokens[0];
        locations[rowIdx].boardPosLoc = parsedPos;
        locations[rowIdx].letterClueLoc = tokens[1 + culpritColIndex][0];
        locations[rowIdx].locRow = WordRow::Word1;
        locations[rowIdx].locSearchFlag = false;
        rowIdx++;
    }

    file.close();
    if (rowIdx < TOTAL_LOCATIONS) {
        throw FileAccessException("Incomplete location records in " + filename);
    }
    return true;
}

int Cottage::getLocationCount() const { return TOTAL_LOCATIONS; }

bool Cottage::isLocationSearched(int index) const {
    if (index < 0 || index >= TOTAL_LOCATIONS) return false;
    return locations[index].locSearchFlag;
}
// Phase 4: Returns an already collected location clue.
Clue Cottage::getLocationClue(int index) const {
    if (index < 0 || index >= TOTAL_LOCATIONS) {
        throw InvalidPositionException("Invalid location selection.");
    }

    if (!locations[index].locSearchFlag) {
        throw AlreadyVisitedException("This location has not been searched yet.");
    }

    return Clue(
        locations[index].letterClueLoc,
        locations[index].boardPosLoc,
        locations[index].locRow
    );
}

void Cottage::displayLocations() const {
    cout << "\nLocation Menu\n";
    for (int i = 0; i < TOTAL_LOCATIONS; i++) {
        cout << "[" << (i + 1) << "] " << locations[i].locName << " - ";
        setColor(locations[i].locSearchFlag ? 10 : 12);
        cout << (locations[i].locSearchFlag ? "Searched" : "NOT Searched") << endl;
        setColor(7);
    }
}


// Searches a location by 0-based index and returns its Clue object.
// Throws InvalidPositionException for invalid index or AlreadyVisitedException if already searched.
Clue Cottage::searchLocation(int index) {
    if (index < 0 || index >= TOTAL_LOCATIONS) {
        throw InvalidPositionException("Invalid location selection index: " + to_string(index + 1));
    }

    if (locations[index].locSearchFlag) {
        throw AlreadyVisitedException(locations[index].locName + " has already been searched.");
    }

    locations[index].locSearchFlag = true;

    Clue foundClue;
    foundClue.clueLetter = locations[index].letterClueLoc;
    foundClue.cluePosition = locations[index].boardPosLoc;
    foundClue.clueRow = locations[index].locRow;

    cout << "Letter " << foundClue.clueLetter << " collected at position "
        << foundClue.cluePosition << " of Word 1.\n";

    return foundClue;
}

// ==========================================
// SCRABBLE CLASS IMPLEMENTATION (Modules 4, 5, 7 & 8)
// ==========================================

// Initializes DynamicArray<Tile> rows with Word 1 capacity = 7 and Word 2 capacity = 8.
// Replaces raw jagged Tile** heap allocation.
Scrabble::Scrabble() : word1Board(WORD1_LEN), word2Board(WORD2_LEN) {
    targetWord1 = "";
    targetWord2 = "";

    // --- Old Raw Jagged DMA Commented Out ---
    // board = new Tile * [NUM_ROWS];
    // board[0] = new Tile[WORD1_LEN];
    // board[1] = new Tile[WORD2_LEN];
}

// Deep copy constructor for Scrabble board using DynamicArray<Tile>.
// Copies target words and both tile rows independently.
Scrabble::Scrabble(const Scrabble& other)
    : word1Board(other.word1Board), word2Board(other.word2Board) {
    targetWord1 = other.targetWord1;
    targetWord2 = other.targetWord2;

    // --- Old Raw Jagged DMA Commented Out ---
    // board = new Tile * [NUM_ROWS];
    // board[0] = new Tile[WORD1_LEN];
    // board[1] = new Tile[WORD2_LEN];
    // for (int i = 0; i < WORD1_LEN; i++) board[0][i] = other.board[0][i];
    // for (int i = 0; i < WORD2_LEN; i++) board[1][i] = other.board[1][i];
}

// Overloads assignment operator to deep copy Scrabble board state via DynamicArray<Tile>.
// Safely transfers target words and tile rows.
Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) {
        // --- Old Raw Jagged DMA Commented Out ---
        // delete[] board[0];
        // delete[] board[1];
        // delete[] board;
        // targetWord1 = other.targetWord1;
        // targetWord2 = other.targetWord2;
        // board = new Tile * [NUM_ROWS];
        // board[0] = new Tile[WORD1_LEN];
        // board[1] = new Tile[WORD2_LEN];
        // for (int i = 0; i < WORD1_LEN; i++) board[0][i] = other.board[0][i];
        // for (int i = 0; i < WORD2_LEN; i++) board[1][i] = other.board[1][i];

        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;
        word1Board = other.word1Board;
        word2Board = other.word2Board;
    }
    return *this;
}

// Destructor relies on DynamicArray<Tile> destructors for automatic memory cleanup.
// Eliminates manual nested delete[] calls.
Scrabble::~Scrabble() {
    // --- Old Raw Jagged DMA Commented Out ---
    // delete[] board[0];
    // delete[] board[1];
    // delete[] board;
    // board = nullptr;
}

void Scrabble::setTargetWords(string w1, string w2) {
    targetWord1 = w1;
    targetWord2 = w2;
}

// Places a Clue carrier onto the Scrabble board by delegating to overloaded method.
// Propagates any GameException thrown during validation.
bool Scrabble::placeAndRevealLetter(const Clue& clue) {
    return placeAndRevealLetter(clue.clueRow, clue.cluePosition, clue.clueLetter);
}

// Validates position, slot occupancy, and letter correctness before placing on board.
// Throws InvalidPositionException or InvalidWordException on invalid input.
bool Scrabble::placeAndRevealLetter(WordRow row, int position, char letter) {
    DynamicArray<Tile>& activeRow = (row == WordRow::Word1) ? word1Board : word2Board;
    int maxLen = activeRow.getSize();
    string& target = (row == WordRow::Word1) ? targetWord1 : targetWord2;

    int cIndex = position - 1;

    if (cIndex < 0 || cIndex >= maxLen) {
        throw InvalidPositionException("Invalid Scrabble board position: " + to_string(position));
    }
    if (activeRow[cIndex].filled) {
        throw InvalidPositionException("Scrabble board position " + to_string(position) + " is already filled.");
    }
    if (!target.empty() && cIndex < (int)target.length() && target[cIndex] != letter) {
        throw InvalidWordException("Wrong letter '" + string(1, letter) + "' for position " + to_string(position) + ".");
    }

    activeRow[cIndex].tileLetter = letter;
    activeRow[cIndex].filled = true;
    cout << "Letter '" << letter << "' has been placed on Scrabble board.\n";
    return true;
}

// Checks whether all slots in the specified WordRow have been filled.
// Returns true when the row is ready for word guessing.
bool Scrabble::isRowComplete(WordRow row) const {
    const DynamicArray<Tile>& activeRow = (row == WordRow::Word1) ? word1Board : word2Board;
    int maxLen = activeRow.getSize();

    for (int i = 0; i < maxLen; i++) {
        if (!activeRow[i].filled) {
            return false;
        }
    }
    return true;
}

// Renders both Word 1 and Word 2 rows of the Scrabble board to the console.
// Marks a row as COMPLETE once all its tiles are revealed.
void Scrabble::displayBoard() const {
    cout << "\nScrabble Board:\n";
    cout << "Word 1: ";
    for (int i = 0; i < word1Board.getSize(); i++) {
        cout << "[" << (word1Board[i].filled ? word1Board[i].tileLetter : ' ') << "] ";
    }
    if (isRowComplete(WordRow::Word1)) cout << " COMPLETE";
    cout << endl;

    cout << "Word 2: ";
    for (int i = 0; i < word2Board.getSize(); i++) {
        cout << "[" << (word2Board[i].filled ? word2Board[i].tileLetter : ' ') << "] ";
    }
    if (isRowComplete(WordRow::Word2)) cout << " COMPLETE";
    cout << endl;
}

// ==========================================
// SCOREBOARD CLASS IMPLEMENTATION (Modules 6 & 7)
// ==========================================

ScoreBoard::ScoreBoard(string path) {
    filePath = path;
}

// Reads and displays all previous game records from leader/scoreBoard.txt.
// Throws FileAccessException if the scoreboard file cannot be opened.
void ScoreBoard::displayScores() const {
    ifstream file(filePath);
    if (!file.is_open()) {
        throw FileAccessException("Could not open " + filePath + ". Ensure 'leader/scoreBoard.txt' exists.");
    }

    cout << "\n==================== LEADER / SCORE BOARD ====================\n";
    string line;
    int lineCount = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cell;
        while (getline(ss, cell, '|')) {
            cout << cell << "\t| ";
        }
        cout << endl;
        if (lineCount == 0) {
            cout << "--------------------------------------------------------------\n";
        }
        lineCount++;
    }
    file.close();

    if (lineCount <= 1) {
        cout << "(No recorded games found yet)\n";
    }
    cout << "==============================================================\n";
}

// Appends a completed game result to leader/scoreBoard.txt.
// Throws FileAccessException if the file cannot be opened for writing.
bool ScoreBoard::addScore(const string& detectiveName, const string& result, int credibility, int turnsLeft, const string& culpritRole, const string& date) {
    ofstream file(filePath, ios::app);
    if (!file.is_open()) {
        throw FileAccessException("Unable to write to " + filePath + ". Ensure the 'leader' folder exists.");
    }

    string turnsStr = (turnsLeft < 10 && turnsLeft >= 0) ? ("0" + to_string(turnsLeft)) : to_string(turnsLeft);

    file << detectiveName << "|" << result << "|" << credibility << "|"
        << turnsStr << "|" << culpritRole << "|" << date << "\n";
    file.close();
    return true;
}

// ==========================================
// GAME ENGINE IMPLEMENTATION (Modules 2-8)
// ==========================================

GameEngine::GameEngine() : scoreBoard("leader/scoreBoard.txt") {
    maxTurns = 25;
    startingCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;
    currentCredibility = 100;
    turnsUsed = 0;
    detectiveName = "";
    selectedCulpritRole = "";
    selectedCulpritCol = 1;
    state = GameState::Menu;

    for (int i = 0; i < 8; i++) {
        characters[i] = nullptr;
    }

    srand(static_cast<unsigned int>(time(0)));
}

GameEngine::~GameEngine() {
    clearCharacters();
}

// Frees dynamically allocated Character objects in the roster array.
// Resets pointers to nullptr to prevent dangling pointers.
void GameEngine::clearCharacters() {
    for (int i = 0; i < 8; i++) {
        if (characters[i] != nullptr) {
            delete characters[i];
            characters[i] = nullptr;
        }
    }
}

// Loads all four required rules from rules.txt and validates numeric conversion.
// Throws FileAccessException if rules.txt is missing, incomplete, or has invalid numbers.
bool GameEngine::loadRules() {
    ifstream file("rules.txt");
    if (!file.is_open()) {
        throw FileAccessException("Could not open 'rules.txt'. Verify the rules file exists.");
    }

    string line;
    bool hasMaxTurns = false;
    bool hasStartCred = false;
    bool hasWrongTurn = false;
    bool hasWrongWord = false;

    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t eqPos = line.find('=');
        if (eqPos == string::npos) continue;

        string key = line.substr(0, eqPos);
        string val = line.substr(eqPos + 1);

        try {
            if (key == "Max_Turns") {
                maxTurns = stoi(val);
                hasMaxTurns = true;
            }
            else if (key == "Starting_Credibility") {
                startingCredibility = stoi(val);
                hasStartCred = true;
            }
            else if (key == "Every_Wrong_Turn") {
                wrongTurnPenalty = abs(stoi(val));
                hasWrongTurn = true;
            }
            else if (key == "Every_Wrong_Word") {
                wrongWordPenalty = abs(stoi(val));
                hasWrongWord = true;
            }
        }
        catch (const exception&) {
            file.close();
            throw FileAccessException("Invalid numeric value for '" + key + "' in rules.txt.");
        }
    }
    file.close();

    if (!hasMaxTurns || !hasStartCred || !hasWrongTurn || !hasWrongWord) {
        throw FileAccessException("'rules.txt' is missing required settings or is corrupted.");
    }
    return true;
}

// Reads and displays game story and developer details from about.txt.
// Throws FileAccessException if about.txt cannot be found.
void GameEngine::displayAbout() {
    ifstream file("about.txt");
    if (!file.is_open()) {
        throw FileAccessException("'about.txt' not found! Place about.txt in the project directory.");
    }

    cout << endl;
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void GameEngine::displayRules() {
    cout << "\n-------------------- GAME RULES --------------------\n";
    cout << "1. Max Turns: " << maxTurns << endl;
    cout << "2. Starting Credibility: " << startingCredibility << endl;
    cout << "3. Every Wrong Turn: -" << wrongTurnPenalty << " Credibility\n";
    cout << "4. Every Wrong Word: -" << wrongWordPenalty << " Credibility\n";
    cout << "5. Win Condition: Accuse Correct Culprit\n";
    cout << "6. Lose Condition: Credibility Zero or Turns Exhausted\n";
    cout << "----------------------------------------------------\n";
}

void GameEngine::displayScoreBoard() {
    scoreBoard.displayScores();
}

// Randomly selects one of the 7 suspect profiles from clue.txt.
// Throws FileAccessException if clue.txt is missing or incomplete.
bool GameEngine::selectCulpritFromClueFile(const string& filename, string& word1, string& word2) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw FileAccessException("Could not open " + filename);
    }

    string header;
    if (!getline(file, header)) {
        file.close();
        throw FileAccessException(filename + " is empty or corrupted.");
    }

    string roles[7];
    string w1List[7];
    string w2List[7];
    int count = 0;

    string line;
    while (getline(file, line) && count < 7) {
        if (line.empty()) continue;
        stringstream ss(line);
        if (getline(ss, roles[count], '|') &&
            getline(ss, w1List[count], '|') &&
            getline(ss, w2List[count], '|')) {
            count++;
        }
    }
    file.close();

    if (count < 7) {
        throw FileAccessException(filename + " has fewer than 7 suspect profiles.");
    }

    int randIdx = rand() % 7;
    selectedCulpritRole = roles[randIdx];
    selectedCulpritCol = randIdx + 1;
    word1 = w1List[randIdx];
    word2 = w2List[randIdx];

    return true;
}

// Instantiates polymorphic Character objects from characters.txt and matches culprit roles.
// Throws FileAccessException on missing, corrupted, invalid numeric, or unknown role entries.
bool GameEngine::loadCharactersFromFile(const string& filename, int culpritColIndex) {
    if (culpritColIndex < 1 || culpritColIndex > 7) {
        throw FileAccessException("Invalid culprit column index for " + filename);
    }

    clearCharacters();
    ifstream file(filename);
    if (!file.is_open()) {
        throw FileAccessException("Could not open " + filename);
    }

    string header;
    if (!getline(file, header)) {
        file.close();
        throw FileAccessException(filename + " is empty or corrupted.");
    }

    string line;
    int idx = 0;
    while (getline(file, line) && idx < 8) {
        if (line.empty()) continue;

        stringstream ss(line);
        string tokens[12];
        string token;
        int col = 0;

        // Check array boundary BEFORE calling getline so tokens[col] is never accessed out of bounds
        while (col < 12 && getline(ss, token, '|')) {
            tokens[col] = token;
            col++;
        }

        if (col < 12 || tokens[3].empty() || tokens[3 + culpritColIndex].empty()) {
            file.close();
            throw FileAccessException("Corrupted line in " + filename + " at row " + to_string(idx + 2));
        }

        int w2Pos = 0;
        try {
            w2Pos = stoi(tokens[3]);
        }
        catch (const exception&) {
            file.close();
            throw FileAccessException("Invalid Word 2 position number in " + filename + " at row " + to_string(idx + 2));
        }

        string name = tokens[0];
        string role = tokens[1];
        string nat = tokens[2];
        char clueLetter = tokens[3 + culpritColIndex][0];

        // Normalize P1/P2 and Partner 1/Partner 2 so culprit matching works regardless of format
        string normRole = role;
        if (normRole == "P1") normRole = "Partner 1";
        else if (normRole == "P2") normRole = "Partner 2";

        string normCulprit = selectedCulpritRole;
        if (normCulprit == "P1") normCulprit = "Partner 1";
        else if (normCulprit == "P2") normCulprit = "Partner 2";

        bool isCulprit = (normRole == normCulprit);

        if (role == "Victim") {
            characters[idx] = new Victim(name, nat, clueLetter, w2Pos);
        }
        else if (role == "Cook") {
            characters[idx] = new Cook(name, nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "Guard") {
            characters[idx] = new Guard(name, nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "Servant") {
            characters[idx] = new Servant(name, nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "Partner 1" || role == "P1") {
            characters[idx] = new Partner(name, "1", nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "Partner 2" || role == "P2") {
            characters[idx] = new Partner(name, "2", nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "PA") {
            characters[idx] = new PersonalAssistant(name, nat, isCulprit, clueLetter, w2Pos);
        }
        else if (role == "Child") {
            characters[idx] = new Child(name, nat, isCulprit, clueLetter, w2Pos);
        }
        else {
            file.close();
            throw FileAccessException("Unknown role '" + role + "' in " + filename);
        }

        idx++;
    }

    file.close();
    if (idx < 8) {
        throw FileAccessException("Incomplete character list in " + filename);
    }
    return true;
}

void GameEngine::showMainMenu() {
    setColor(11);
    cout << "\nTHE LOCKER HEIST MAIN MENU\n";
    cout << "[1] New Game\n";
    cout << "[2] View Leader/Score Board\n";
    cout << "[3] About\n";
    cout << "[4] Rules\n";
    cout << "[5] Exit\n";
    setColor(7);
}
// ==========================================
// PHASE 4: COMPLETE GAMEPLAY
// ==========================================

static string makeUpperCase(string word) {
    for (int i = 0; i < (int)word.length(); i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = word[i] - 'a' + 'A';
        }
    }
    return word;
}

void GameEngine::startNewGame() {
    setColor(11);
    cout << "\n";
    cout << "============================================\n";
    cout << "             THE LOCKER HEIST\n";
    cout << "============================================\n";
    setColor(7);
    cout << "\nEnter detective name: ";
    cin.ignore(1000, '\n');
    getline(cin, detectiveName);

    // Validate detective name.
    bool isValid = false;

    while (!isValid) {
        isValid = !detectiveName.empty();

        for (int i = 0; i < (int)detectiveName.length(); i++) {
            char ch = detectiveName[i];

            bool isAlphaNum =
                (ch >= 'A' && ch <= 'Z') ||
                (ch >= 'a' && ch <= 'z') ||
                (ch >= '0' && ch <= '9');

            bool isAllowedSeparator = (ch == '_' || ch == '.');

            if (!isAlphaNum && !isAllowedSeparator) {
                isValid = false;
                break;
            }
        }

        if (!isValid) {
            cout << "Invalid name! Use letters, numbers, '_' or '.': ";
            getline(cin, detectiveName);
        }
    }

    // Load the secret words and randomly select a culprit.
    string word1, word2;

    selectCulpritFromClueFile("clue.txt", word1, word2);

    // Load the eight characters.
    loadCharactersFromFile("characters.txt", selectedCulpritCol);

    // CaseFile is the single owner of the active detective,
    // cottage and Scrabble board.
    CaseFile caseFile(detectiveName);

    caseFile.setup(
        "locations.txt",
        selectedCulpritCol,
        word1,
        word2,
        characters
    );

    Detective& detective = caseFile.getDetective();

    detective.setCredibility(startingCredibility);

    currentCredibility = startingCredibility;
    turnsUsed = 0;

    state = GameState::Playing;

    // Start the singleton game session.
    GameSession* session = GameSession::getInstance();

    session->startSession(detectiveName, selectedCulpritRole);

    bool wordsSolved = false;
    bool gameAbandoned = false;

    string culpritName = "Unknown";

    for (int i = 0; i < 8; i++) {
        if (characters[i] != nullptr && characters[i]->getIsCulprit()) {
            culpritName = characters[i]->getName();
            break;
        }
    }

    cout << "\nA secret culprit has been selected!";
    cout << "\nYour investigation begins now, Detective.\n";

    cout << "\nMaximum Turns: " << maxTurns;
    cout << "\nStarting Credibility: " << currentCredibility << "\n";

    // ==========================================
    // MAIN GAME LOOP
    // ==========================================

    while (state == GameState::Playing) {

        // Check losing conditions.
        if (currentCredibility <= 0 || turnsUsed >= maxTurns) {
            state = GameState::Lost;
            break;
        }

        detective.setCredibility(currentCredibility);
        setColor(11);
        cout << "\n============================================\n";
        cout << "               GAME MENU\n";
        cout << "============================================\n";

        cout << "[1] Visit a Location\n";
        cout << "[2] Interview a Person\n";
        cout << "[3] View Scrabble Board\n";
        cout << "[4] Form a Word\n";
        cout << "[5] Accuse a Suspect\n";
        cout << "[6] Quit Game\n";
        setColor(7);
        cout << "\nTurns Left: " << maxTurns - turnsUsed;
        cout << "\nCredibility: " << currentCredibility << "\n";

        cout << "\nEnter your choice: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input! Enter a number between 1 and 6.\n";
            continue;
        }

        // ------------------------------------------
        // OPTION 3: VIEW SCRABBLE BOARD
        // This action does not consume a turn.
        // ------------------------------------------

        if (choice == 3) {
            caseFile.getScrabble().displayBoard();
            continue;
        }

        // ------------------------------------------
        // OPTION 6: QUIT GAME
        // ------------------------------------------

        if (choice == 6) {
            cout << "\nYou have abandoned the investigation.\n";
            gameAbandoned = true;
            state = GameState::Lost;
            break;
        }

        // ------------------------------------------
        // OPTION 1: VISIT A LOCATION
        // ------------------------------------------

        if (choice == 1) {

            Cottage& cottage = caseFile.getCottage();

            cottage.displayLocations();

            cout << "\nSelect location (1-7): ";

            int locationChoice;

            if (!(cin >> locationChoice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input!\n";
                continue;
            }

            if (locationChoice < 1 || locationChoice > 7) {
                cout << "Invalid location number!\n";
                continue;
            }

            int index = locationChoice - 1;

            // If already searched, allow the player to view the old clue.
            if (cottage.isLocationSearched(index)) {

                cout << "\nThis location has already been searched.\n";
                cout << "Search it again to view the previous clue? (1 = Yes, 0 = No): ";

                int again;

                if (!(cin >> again)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input!\n";
                    continue;
                }

                if (again == 1) {
                    Clue oldClue = cottage.getLocationClue(index);
                    cout << "\nPreviously collected clue:\n";
                    cout << oldClue << endl;
                }
                else {
                    cout << "Returning to Game Menu.\n";
                }

                continue;
            }

            try {
                SearchLocationAction action(caseFile, index);

                cout << "\nSearching location...\n";

                Clue clue = action.perform();

                cout << "Clue collected: " << clue << endl;

                turnsUsed++;
                detective.useTurn();

                session->logEvent("Visited location " + to_string(locationChoice));
            }
            catch (const GameException& e) {
                cout << e.what() << endl;
            }
        }

        // ------------------------------------------
        // OPTION 2: INTERVIEW A PERSON
        // ------------------------------------------

        else if (choice == 2) {

            cout << "\n============================================\n";
            cout << "              CHARACTER MENU\n";
            cout << "============================================\n";

            for (int i = 0; i < 8; i++) {

                cout << "[" << (i + 1) << "] "
                    << characters[i]->getName()
                    << " (" << characters[i]->getRole() << ") - "
                    << (characters[i]->isInterviewed()
                        ? "Interviewed"
                        : "Not Interviewed")
                    << endl;
            }

            cout << "\nSelect a person to interview (1-8): ";

            int characterChoice;

            if (!(cin >> characterChoice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input!\n";
                continue;
            }

            if (characterChoice < 1 || characterChoice > 8) {
                cout << "Invalid character number!\n";
                continue;
            }

            int index = characterChoice - 1;

            Character* selectedCharacter = characters[index];

            // Allow viewing the previously collected clue.
            if (selectedCharacter->isInterviewed()) {

                cout << "\nThis person has already been interviewed.\n";

                cout << "Interview again to view the previous clue? (1 = Yes, 0 = No): ";

                int again;

                if (!(cin >> again)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input!\n";
                    continue;
                }

                if (again == 1) {
                    Clue oldClue = selectedCharacter->getClue();

                    cout << "\nPreviously collected clue:\n";
                    cout << oldClue << endl;
                }
                else {
                    cout << "Returning to Game Menu.\n";
                }

                continue;
            }

            try {
                InterviewAction action(caseFile, index);

                cout << "\nInterviewing "
                    << selectedCharacter->getName() << "...\n";

                Clue clue = action.perform();

                cout << "Clue collected: " << clue << endl;

                turnsUsed++;
                detective.useTurn();

                session->logEvent(
                    "Interviewed " + selectedCharacter->getName()
                );
            }
            catch (const GameException& e) {
                cout << e.what() << endl;
            }
        }

        // ------------------------------------------
        // OPTION 4: FORM THE WORDS
        // ------------------------------------------

        else if (choice == 4) {

            Scrabble& board = caseFile.getScrabble();

            if (!board.isRowComplete(WordRow::Word1) ||
                !board.isRowComplete(WordRow::Word2)) {

                cout << "\nBoth rows must be completely filled before forming words.\n";

                board.displayBoard();

                continue;
            }

            if (wordsSolved) {
                cout << "\nYou have already solved both words.\n";
                cout << "Now identify the culprit!\n";
                continue;
            }

            cout << "\n============================================\n";
            cout << "             FORM THE WORDS\n";
            cout << "============================================\n";

            board.displayBoard();

            string enteredWord1;
            string enteredWord2;

            cout << "\nEnter Word 1: ";
            cin >> enteredWord1;

            cout << "Enter Word 2: ";
            cin >> enteredWord2;

            turnsUsed++;
            detective.useTurn();

            enteredWord1 = makeUpperCase(enteredWord1);
            enteredWord2 = makeUpperCase(enteredWord2);

            if (enteredWord1 == makeUpperCase(word1) &&
                enteredWord2 == makeUpperCase(word2)) {

                wordsSolved = true;

                cout << "\n============================================\n";
                cout << "             WORDS SOLVED!\n";
                cout << "============================================\n";

                cout << "\nWord 1: " << word1;
                cout << "\nWord 2: " << word2;

                cout << "\n\nThe words reveal the culprit's role: "
                    << selectedCulpritRole << endl;

                cout << "\nThe culprit is: " << culpritName << endl;

                session->logEvent("Both secret words solved.");
            }
            else {

                currentCredibility -= wrongWordPenalty;

                if (currentCredibility < 0) {
                    currentCredibility = 0;
                }

                detective.setCredibility(currentCredibility);
                setColor(12);
                cout << "\nIncorrect words!\n";
                cout << "Credibility reduced by " << wrongWordPenalty << ".\n";
                cout << "Remaining credibility: " << currentCredibility << endl;
                setColor(7);
                session->logEvent("Incorrect word attempt.");
            }
        }

        // ------------------------------------------
        // OPTION 5: ACCUSE A SUSPECT
        // ------------------------------------------

        else if (choice == 5) {

            cout << "\n============================================\n";
            cout << "              ACCUSE A SUSPECT\n";
            cout << "============================================\n";

            cout << "Select the person you believe is the culprit:\n\n";

            // Victim is not included in the accusation list.
            for (int i = 1; i < 8; i++) {
                cout << "[" << i << "] "
                    << characters[i]->getName()
                    << " (" << characters[i]->getRole() << ")\n";
            }

            cout << "\nYour accusation: ";

            int accusation;

            if (!(cin >> accusation)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input!\n";
                continue;
            }

            if (accusation < 1 || accusation > 7) {
                cout << "Invalid suspect number!\n";
                continue;
            }

            // Accusation is a game action and consumes one turn.
            turnsUsed++;
            detective.useTurn();

            Character* accusedCharacter = characters[accusation];

            if (accusedCharacter->getIsCulprit()) {

                cout << "\n============================================\n";
                cout << "                 YOU WIN!\n";
                cout << "============================================\n";

                cout << "\nExcellent investigation, Detective!\n";
                cout << "You correctly identified " << accusedCharacter->getName();
                cout << " as the culprit.\n";

                state = GameState::Won;

                session->logEvent("Correct culprit accusation.");
            }
            else {

                currentCredibility -= wrongTurnPenalty;

                if (currentCredibility < 0) {
                    currentCredibility = 0;
                }

                detective.setCredibility(currentCredibility);

                cout << "\nWrong accusation!\n";
                cout << "Credibility reduced by " << wrongTurnPenalty << ".\n";
                setColor(12);
                cout << "Remaining credibility: " << currentCredibility << endl;
                setColor(7);
                session->logEvent("Wrong culprit accusation.");
            }
        }

        // ------------------------------------------
        // INVALID GAME MENU CHOICE
        // ------------------------------------------

        else {
            cout << "\nInvalid choice! Select a number between 1 and 6.\n";
        }

        // Synchronize the detective's credibility.
        detective.setCredibility(currentCredibility);

        // Check losing conditions after each action.
        if (currentCredibility <= 0 || turnsUsed >= maxTurns) {

            if (state != GameState::Won) {
                state = GameState::Lost;
            }
        }
    }

    // ==========================================
    // PHASE 4: GAME COMPLETION
    // ==========================================

    cout << "\n============================================\n";

    string result;

    if (state == GameState::Won) {
        result = "WIN";
        setColor(10);
        cout << "                 YOU WIN!\n";
    }
    else {
        result = "LOSE";
        setColor(12);
        cout << "                 YOU LOSE!\n";
    }
    setColor(7);
    cout << "============================================\n";

    cout << "\nDetective: " << detectiveName;
    cout << "\nCulprit: " << culpritName;
    cout << "\nCulprit Role: " << selectedCulpritRole;
    cout << "\nTurns Used: " << turnsUsed;
    cout << "\nTurns Left: " << maxTurns - turnsUsed;
    cout << "\nCredibility Left: " << currentCredibility << endl;

    if (gameAbandoned) {
        cout << "\nYou chose to quit the investigation.\n";
    }

    // Get current date.
    time_t now = time(0);
    tm localTime;

    char dateBuffer[20];

    if (localtime_s(&localTime, &now) == 0) {
        strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", &localTime);
    }
    else {
        dateBuffer[0] = 'U';
        dateBuffer[1] = 'n';
        dateBuffer[2] = 'k';
        dateBuffer[3] = 'n';
        dateBuffer[4] = 'o';
        dateBuffer[5] = 'w';
        dateBuffer[6] = '\0';
    }

    // Save result to scoreboard.
    try {
        scoreBoard.addScore(
            detectiveName,
            result,
            currentCredibility,
            maxTurns - turnsUsed,
            selectedCulpritRole,
            dateBuffer
        );

        cout << "\nGame result saved to leader/scoreBoard.txt.\n";
    }
    catch (const GameException& e) {
        cout << "\n" << e.what() << endl;
    }

    session->displaySessionSummary();

    cout << "\nReturning to Main Menu...\n";

    state = GameState::Menu;
}



GameState GameEngine::getState() const { return state; }
void GameEngine::setState(GameState newState) { state = newState; }

// ==========================================
// OPERATOR OVERLOADING IMPLEMENTATION (Module 11)
// ==========================================

bool operator==(const Clue& first, const Clue& second) {
    return first.clueLetter == second.clueLetter &&
        first.cluePosition == second.cluePosition &&
        first.clueRow == second.clueRow;
}

bool operator!=(const Clue& first, const Clue& second) {
    return !(first == second);
}

ostream& operator<<(ostream& out, const Clue& clue) {
    out << "Letter '" << clue.clueLetter << "' at position " << clue.cluePosition
        << " of Word " << (clue.clueRow == WordRow::Word1 ? 1 : 2);
    return out;
}

ostream& operator<<(ostream& out, const Character& character) {
    out << character.getRole() << ": " << character.getName()
        << " (" << character.getNationality() << ")";
    return out;
}

TileRack& operator+=(TileRack& rack, const Clue& clue) {
    rack.addTile(clue);
    return rack;
}

// ==========================================
// GAMESESSION IMPLEMENTATION (Module 12)
// ==========================================

// The single instance starts as nullptr until someone asks for it.
GameSession* GameSession::instance = nullptr;

// Creates an empty session with room for 50 log messages.
GameSession::GameSession() : eventLog(50) {
    detectiveName = "";
    culpritRole = "";
    eventCount = 0;
}

GameSession::~GameSession() {
}

// Creates the session the first time, then always returns the same one.
GameSession* GameSession::getInstance() {
    if (instance == nullptr) {
        instance = new GameSession();
    }
    return instance;
}

// Deletes the single session and resets the pointer.
void GameSession::destroyInstance() {
    delete instance;
    instance = nullptr;
}

// Starts a fresh session for a new game and clears the old log.
void GameSession::startSession(const string& name, const string& role) {
    detectiveName = name;
    culpritRole = role;
    eventCount = 0;
}

// Saves one message in the log. If the log is full the message is ignored.
void GameSession::logEvent(const string& message) {
    if (eventCount >= eventLog.getSize()) {
        return;
    }
    eventLog.set(eventCount, message);
    eventCount++;
}

// Prints the detective, the culprit role and every logged event.
void GameSession::displaySessionSummary() const {
    cout << "\nGame Session Summary\n";
    cout << "Detective: " << detectiveName << endl;
    cout << "Culprit role: " << culpritRole << endl;
    cout << "Events logged: " << eventCount << endl;
    for (int i = 0; i < eventCount; i++) {
        cout << "  " << (i + 1) << ". " << eventLog.get(i) << endl;
    }
}

// ==========================================
// CASEFILE IMPLEMENTATION (Module 10 & 11)
// ==========================================

// Builds the Detective inside the CaseFile (composition) and clears the suspect pointers.
CaseFile::CaseFile(string detectiveName) : detective(detectiveName) {
    actionCount = 0;
    for (int i = 0; i < 8; i++) {
        suspects[i] = nullptr;
    }
}

// Loads the cottage, sets the secret words and remembers the roster (aggregation).
void CaseFile::setup(const string& locationsFile, int culpritCol, const string& word1, const string& word2, Character* roster[8]) {
    cottage.loadLocationsFromFile(locationsFile, culpritCol);
    scrabble.setTargetWords(word1, word2);
    for (int i = 0; i < 8; i++) {
        suspects[i] = roster[i];
    }
}

Detective& CaseFile::getDetective() { return detective; }
Cottage& CaseFile::getCottage() { return cottage; }
Scrabble& CaseFile::getScrabble() { return scrabble; }
int CaseFile::getActionCount() const { return actionCount; }

// Returns the character at the 0-based index, or throws if the index is wrong.
Character* CaseFile::getCharacter(int index) const {
    if (index < 0 || index >= 8 || suspects[index] == nullptr) {
        throw InvalidPositionException("Invalid character selection index: " + to_string(index + 1));
    }
    return suspects[index];
}

// Prefix ++ : increase first, then return this object.
CaseFile& CaseFile::operator++() {
    actionCount++;
    return *this;
}

// Postfix ++ : keep a copy of the old state, increase, then return the old copy.
CaseFile CaseFile::operator++(int) {
    CaseFile oldState(*this);
    actionCount++;
    return oldState;
}

// Prints a short summary of the whole case.
ostream& operator<<(ostream& out, const CaseFile& caseFile) {
    int searched = 0;
    for (int i = 0; i < caseFile.cottage.getLocationCount(); i++) {
        if (caseFile.cottage.isLocationSearched(i)) {
            searched++;
        }
    }

    int interviewed = 0;
    for (int i = 0; i < 8; i++) {
        if (caseFile.suspects[i] != nullptr && caseFile.suspects[i]->isInterviewed()) {
            interviewed++;
        }
    }

    out << "Case File | Detective: " << caseFile.detective.getName()
        << " | Actions: " << caseFile.actionCount
        << " | Locations searched: " << searched << "/" << caseFile.cottage.getLocationCount()
        << " | Interviewed: " << interviewed << "/8";
    return out;
}

// ==========================================
// INVESTIGATION ACTIONS IMPLEMENTATION (Module 9)
// ==========================================

SearchLocationAction::SearchLocationAction(CaseFile& file, int index)
    : caseFile(file), locationIndex(index) {
}

// Searches the location, stores the clue on the rack and board, and logs it.
Clue SearchLocationAction::perform() {
    Clue clue = caseFile.getCottage().searchLocation(locationIndex);
    caseFile.getDetective().collectClue(clue);
    caseFile.getScrabble().placeAndRevealLetter(clue);
    caseFile++;

    ostringstream message;
    message << "Searched location #" << (locationIndex + 1) << " -> " << clue;
    GameSession::getInstance()->logEvent(message.str());
    return clue;
}

string SearchLocationAction::describe() const {
    return "Search location #" + to_string(locationIndex + 1);
}

// Finds the character now, so a wrong index is caught when the action is created.
InterviewAction::InterviewAction(CaseFile& file, int characterIndex)
    : caseFile(file), target(file.getCharacter(characterIndex)) {
}

// Asks the character for a clue (polymorphic call), stores it, and logs it.
Clue InterviewAction::perform() {
    if (target->isInterviewed()) {
        throw AlreadyVisitedException(target->getName() + " has already been interviewed.");
    }

    Clue clue = target->getClue();
    caseFile.getDetective().collectClue(clue);
    caseFile.getScrabble().placeAndRevealLetter(clue);
    target->setInterviewed(true);
    ++caseFile;

    ostringstream message;
    message << "Interviewed " << target->getName() << " -> " << clue;
    GameSession::getInstance()->logEvent(message.str());
    return clue;
}

string InterviewAction::describe() const {
    return "Interview " + target->getName() + " (" + target->getRole() + ")";
}

// ==========================================
// PHASE 3 DEMO
// ==========================================

// Gives the culprit role name for a column number used in the text files.
static string getRoleName(int column) {
    string roles[7] = { "Cook", "Guard", "Servant", "Partner 1", "Partner 2", "PA", "Child" };
    if (column < 1 || column > 7) {
        return "Unknown";
    }
    return roles[column - 1];
}

// Runs a small investigation to show Modules 9, 10, 11 and 12 working together.
void runPhase3Demo(const string& detectiveName, const string& word1, const string& word2, int culpritCol, Character* roster[8]) {
    cout << "\n--- PHASE 3 DEMO ---\n";

    // Module 12: one shared session for the whole program.
    GameSession* session = GameSession::getInstance();
    session->startSession(detectiveName, getRoleName(culpritCol));

    // Module 10: the CaseFile owns the detective, cottage and board.
    CaseFile caseFile(detectiveName);
    caseFile.setup("locations.txt", culpritCol, word1, word2, roster);

    // Module 9: display() is virtual, so each role prints itself differently.
    cout << "\nRoster (polymorphic display and operator<<):\n";
    for (int i = 0; i < 8; i++) {
        roster[i]->display();
        cout << "   " << *roster[i] << endl;
    }

    // Module 9: base class pointers hold different action types.
    InvestigationAction* actions[6];
    actions[0] = new SearchLocationAction(caseFile, 2);
    actions[1] = new SearchLocationAction(caseFile, 4);
    actions[2] = new SearchLocationAction(caseFile, 2);   // repeated on purpose
    actions[3] = new InterviewAction(caseFile, 1);
    actions[4] = new InterviewAction(caseFile, 3);
    actions[5] = new InterviewAction(caseFile, 1);        // repeated on purpose

    cout << "\nInvestigation:\n";
    for (int i = 0; i < 6; i++) {
        cout << "\n> " << actions[i]->describe() << endl;
        try {
            Clue result = actions[i]->perform();
            cout << "Result: " << result << endl;
        }
        catch (const GameException& e) {
            cout << e.what() << endl;
        }
    }

    for (int i = 0; i < 6; i++) {
        delete actions[i];
    }

    cout << "\n" << caseFile << endl;
    caseFile.getDetective().displayRacks();
    caseFile.getScrabble().displayBoard();

    // Module 11: == and != on clues.
    Clue firstClue = roster[0]->getClue();
    Clue secondClue = roster[1]->getClue();
    cout << "\nClue 1: " << firstClue << endl;
    cout << "Clue 2: " << secondClue << endl;
    cout << "Clue 1 == Clue 1 ? " << (firstClue == firstClue ? "Yes" : "No") << endl;
    cout << "Clue 1 != Clue 2 ? " << (firstClue != secondClue ? "Yes" : "No") << endl;

    // Module 11: += adds a clue to a rack.
    TileRack demoRack(8);
    try {
        demoRack += roster[7]->getClue();
        cout << "\nAfter demoRack += clue:\n";
        demoRack.displayRack();
    }
    catch (const GameException& e) {
        cout << e.what() << endl;
    }

    session->displaySessionSummary();
    cout << "--- END OF PHASE 3 DEMO ---\n";
}