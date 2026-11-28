#include "heist.h"
void testSFML();
int main() {
    testSFML();
    GameEngine engine;

    // Catch startup file exceptions if rules.txt is missing or corrupted
    try {
        engine.loadRules();
    }
    catch (const GameException& e) {
        cout << e.what() << endl;
    }

    int choice = 0;
    do {
        if (engine.getState() == GameState::Menu) {
            engine.showMainMenu();
            cout << "Choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Please enter a number between 1 and 5.\n";
                continue;
            }

            // Centralized try-catch block in main() as required by Module 7
            try {
                switch (choice) {
                case MenuChoice::NewGame:
                    engine.startNewGame();
                    engine.setState(GameState::Menu);
                    break;
                case MenuChoice::ScoreBoardChoice:
                    engine.displayScoreBoard();
                    break;
                case MenuChoice::About:
                    engine.displayAbout();
                    break;
                case MenuChoice::Rules:
                    engine.displayRules();
                    break;
                case MenuChoice::Quit:
                    engine.setState(GameState::Exit);
                    cout << "Exiting game. Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice! Please try again.\n";
                }
            }
            catch (const GameException& e) {
                // Every custom exception starts with "HEIST ERROR: "
                cout << "\n" << e.what() << endl;
                cout << "Recovering safely back to Main Menu...\n";
                engine.setState(GameState::Menu);
            }
        }
    } while (engine.getState() != GameState::Exit);

    GameSession::destroyInstance();
    return 0;
}