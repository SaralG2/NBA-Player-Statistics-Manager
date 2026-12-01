#include "../code_1/code.hpp"
#include <iostream>
#include <string>
using namespace std;
static void printMenu() {
    cout << "====== NBA Player Statistics ======\n";
    cout << "1. Look up player by ID\n";
    cout << "2. Next player\n";
    cout << "3. Previous player\n";
    cout << "4. Show all players\n";
    cout << "5. Show average points\n";
    cout << "6. Quit\n";
}
static int readOption() {
    string line;
    if (!getline(cin, line)) return 6;
    if (line.size() != 1 || line[0] < '1' || line[0] > '6') {
        cout << "Invalid option\n";
        return -1;
    }
    return line[0] - '0';
}
static bool askId(int& id) {
    string line;
    cout << "Player ID: ";
    if (!getline(cin, line)) return false;
    try {
        size_t pos = 0;
        id = stoi(line, &pos);
        if (pos == line.size()) return true;
    } catch (const exception&) {}
    cout << "Not a valid ID\n";
    return false;
}
static void show(NBAPlayer* p, const string& missing, int& current) {
    if (!p) { cout << missing << "\n"; return; }
    printDetails(cout, *p);
    current = p->id;
}
static void handleOption(int option, const nbaTree& tree, int& current) {
    int id;
    if (option == 1 && askId(id)) show(tree.search(id), "Not found", current);
    else if (option == 2) show(tree.next(current), "No next player", current);
    else if (option == 3) show(tree.previous(current), "No previous player", current);
    else if (option == 4) displayAll(cout, tree);
    else if (option == 5) cout << "Average PPG: " << tree.averagePoints() << "\n";
}
static void runMenu(const nbaTree& tree) {
    int current = 0;
    int option = 0;
    while (option != 6) {
        printMenu();
        option = readOption();
        handleOption(option, tree, current);
    }
}
int main(int argc, char* argv[]) {
    if (argc < 2) { cerr << "Usage: " << argv[0] << " [filename]\n"; return 1; }
    nbaTree tree;
    int loaded = loadCsv(argv[1], tree);
    if (loaded < 0) { cerr << "Could not open " << argv[1] << "\n"; return 2; }
    cout << "Loaded " << loaded << " NBA players\n";
    runMenu(tree);
    cout << "Goodbye!\n";
    return 0;
}
