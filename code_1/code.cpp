#include "code.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;
nbaTree::nbaTree() : root(nullptr) {}
nbaTree::~nbaTree() { destroy(root); }
void nbaTree::destroy(NBAPlayer* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}
bool nbaTree::insertAt(NBAPlayer*& node, const NBAPlayer& p) {
    if (!node) {
        node = new NBAPlayer(p);
        node->left = nullptr;
        node->right = nullptr;
        return true;
    }
    if (p.id == node->id) return false;
    if (p.id < node->id) return insertAt(node->left, p);
    return insertAt(node->right, p);
}
bool nbaTree::insert(const NBAPlayer& p) {
    if (p.id <= 0 || p.name.empty() || p.team.empty()) return false;
    if (p.games < 0 || p.points < 0 || p.rebounds < 0 || p.assists < 0) return false;
    return insertAt(root, p);
}
NBAPlayer* nbaTree::search(int id) const {
    NBAPlayer* cur = root;
    while (cur && cur->id != id)
        cur = id < cur->id ? cur->left : cur->right;
    return cur;
}
NBAPlayer* nbaTree::next(int id) const {
    NBAPlayer* cur = root;
    NBAPlayer* best = nullptr;
    while (cur) {
        if (id < cur->id) { best = cur; cur = cur->left; }
        else cur = cur->right;
    }
    return best;
}
NBAPlayer* nbaTree::previous(int id) const {
    NBAPlayer* cur = root;
    NBAPlayer* best = nullptr;
    while (cur) {
        if (id > cur->id) { best = cur; cur = cur->right; }
        else cur = cur->left;
    }
    return best;
}
void nbaTree::collect(NBAPlayer* node, vector<NBAPlayer*>& out) const {
    if (!node) return;
    collect(node->left, out);
    out.push_back(node);
    collect(node->right, out);
}
vector<NBAPlayer*> nbaTree::inOrder() const {
    vector<NBAPlayer*> result;
    collect(root, result);
    return result;
}
size_t nbaTree::size() const { return inOrder().size(); }
double nbaTree::averagePoints() const {
    auto players = inOrder();
    if (players.empty()) return 0.0;
    double sum = 0;
    for (const auto* p : players) sum += p->points;
    return sum / players.size();
}
void printPlayer(ostream& out, const NBAPlayer& p) {
    out << "#" << p.id << " " << p.name << " (" << p.team << ")\n";
}
void printDetails(ostream& out, const NBAPlayer& p) {
    printPlayer(out, p);
    out << "  Games " << p.games << "  PPG " << p.points << "\n";
    out << "  RPG " << p.rebounds << "  APG " << p.assists << "\n";
}
void displayAll(ostream& out, const nbaTree& tree) {
    for (const auto* p : tree.inOrder()) printPlayer(out, *p);
}
vector<string> splitLine(const string& line) {
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, ',')) fields.push_back(field);
    if (!line.empty() && line.back() == ',') fields.push_back("");
    return fields;
}
string stripCR(string line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}
static int parseInt(const string& text) {
    size_t pos = 0;
    int value = stoi(text, &pos);
    if (pos != text.size()) throw invalid_argument("Invalid integer");
    return value;
}
static double parseDouble(const string& text) {
    size_t pos = 0;
    double value = stod(text, &pos);
    if (pos != text.size() || !(value >= 0)) throw invalid_argument("Invalid number");
    return value;
}
NBAPlayer makePlayer(const vector<string>& f) {
    if (f.size() != 7) throw invalid_argument("Invalid field count");
    NBAPlayer p{};
    p.id = parseInt(f[0]);
    p.name = f[1];
    p.team = f[2];
    p.games = parseInt(f[3]);
    p.points = parseDouble(f[4]);
    p.rebounds = parseDouble(f[5]);
    p.assists = parseDouble(f[6]);
    return p;
}
bool loadLine(const string& line, nbaTree& tree) {
    auto fields = splitLine(stripCR(line));
    if (fields.size() != 7) return false;
    try { return tree.insert(makePlayer(fields)); }
    catch (const exception&) { return false; }
}
int loadCsv(const string& path, nbaTree& tree) {
    ifstream file(path);
    if (!file) return -1;
    string line;
    getline(file, line);
    int loaded = 0;
    while (getline(file, line))
        if (loadLine(line, tree)) ++loaded;
    return loaded;
}
