#include "SparseMatrix.h"

#include <fstream>
#include <sstream>

string SparseMatrix::describeLists() const
{
    ostringstream s;

    s << "=== ROW LISTS ===\n";
    for (int i = 0; i < rows; ++i) {
        s << "R" << i << ":";
        for (Node* n = rowLists[i].getHead(); n; n = n->nextInRow)
            s << " (" << n->row << "," << n->col << ")=" << n->value << " ->";
        s << " NULL\n";
    }
    s << "\n=== COL LISTS ===\n";
    for (int j = 0; j < cols; ++j) {
        s << "C" << j << ":";
        for (Node* n = colLists[j].getHead(); n; n = n->nextInCol)
            s << " (" << n->row << "," << n->col << ")=" << n->value << " ->";
        s << " NULL\n";
    }
    return s.str();
}

bool SparseMatrix::saveToFile(const string& path) const
{
    ofstream f(path);
    if (!f) return false;

    f << "# Sparse Matrix Manager file: rows cols count, then one 'row col value' per line\n";
    f << rows << " " << cols << " " << count << "\n";
    for (int i = 0; i < rows; ++i)
        for (Node* n = rowLists[i].getHead(); n; n = n->nextInRow)
            f << n->row << " " << n->col << " " << n->value << "\n";
    return static_cast<bool>(f);
}

static bool nextDataLine(istream& in, string& line)
{
    while (getline(in, line)) {
        size_t p = line.find_first_not_of(" \t\r");
        if (p == string::npos) continue;
        if (line[p] == '#') continue;
        return true;
    }
    return false;
}

SparseMatrix* SparseMatrix::loadFromFile(const string& path)
{
    ifstream f(path);
    if (!f) return nullptr;

    string line;
    if (!nextDataLine(f, line)) return nullptr;

    int r = 0, c = 0, total = 0;
    istringstream header(line);
    if (!(header >> r >> c >> total) || r <= 0 || c <= 0 || total < 0) return nullptr;

    SparseMatrix* m = new SparseMatrix(r, c);
    for (int k = 0; k < total; ++k) {
        int row = 0, col = 0, value = 0;
        if (!nextDataLine(f, line)) { delete m; return nullptr; }
        istringstream entry(line);
        if (!(entry >> row >> col >> value) || !m->insertElement(row, col, value)) {
            delete m;
            return nullptr;
        }
    }
    return m;
}
