#ifndef CODE_HPP
#define CODE_HPP
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct NBAPlayer {
    int id;
    string name;
    string team;
    int games;
    double points;
    double rebounds;
    double assists;
    NBAPlayer* left;
    NBAPlayer* right;
};
class nbaTree {
public:
    nbaTree();
    ~nbaTree();
    nbaTree(const nbaTree&) = delete;
    nbaTree& operator=(const nbaTree&) = delete;
    bool insert(const NBAPlayer& player);
    NBAPlayer* search(int id) const;
    NBAPlayer* next(int id) const;
    NBAPlayer* previous(int id) const;
    vector<NBAPlayer*> inOrder() const;
    size_t size() const;
    double averagePoints() const;
private:
    NBAPlayer* root;
    void destroy(NBAPlayer* node);
    bool insertAt(NBAPlayer*& node, const NBAPlayer& player);
    void collect(NBAPlayer* node, vector<NBAPlayer*>& out) const;
};
void printPlayer(ostream& out, const NBAPlayer& player);
void printDetails(ostream& out, const NBAPlayer& player);
void displayAll(ostream& out, const nbaTree& tree);
vector<string> splitLine(const string& line);
string stripCR(string line);
NBAPlayer makePlayer(const vector<string>& fields);
bool loadLine(const string& line, nbaTree& tree);
int loadCsv(const string& path, nbaTree& tree);
#endif
