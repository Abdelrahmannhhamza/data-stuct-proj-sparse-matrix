#include "SparseMatrix.h"

SparseMatrix::SparseMatrix(int rows, int cols)
    : rows(rows), cols(cols), count(0),
      rowLists(rows, LinkedList(true)),
      colLists(cols, LinkedList(false))
{
}

SparseMatrix::~SparseMatrix()
{
    clearMatrix();
}

int SparseMatrix::getRows() const
{
    return rows;
}

int SparseMatrix::getCols() const
{
    return cols;
}

int SparseMatrix::getCount() const
{
    return count;
}

void SparseMatrix::clearMatrix()
{
    for (int i = 0; i < rows; ++i) {
        Node* n = rowLists[i].getHead();
        while (n) {
            Node* next = n->nextInRow;
            delete n;
            n = next;
        }
        rowLists[i].clear();
    }
    for (int j = 0; j < cols; ++j) colLists[j].clear();
    count = 0;
}

SparseMatrix* SparseMatrix::copyMatrix() const
{
    SparseMatrix* result = new SparseMatrix(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (Node* n = rowLists[i].getHead(); n; n = n->nextInRow)
            result->insertElement(n->row, n->col, n->value);
    return result;
}

SparseMatrix* SparseMatrix::denseToSparse(const DenseMatrix& dense)
{
    if (dense.empty() || dense[0].empty()) return nullptr;

    int r = static_cast<int>(dense.size());
    int c = static_cast<int>(dense[0].size());
    for (int i = 0; i < r; ++i)
        if (static_cast<int>(dense[i].size()) != c) return nullptr;

    SparseMatrix* result = new SparseMatrix(r, c);
    for (int i = 0; i < r; ++i)
        for (int j = 0; j < c; ++j)
            if (dense[i][j] != 0) result->insertElement(i, j, dense[i][j]);
    return result;
}

DenseMatrix SparseMatrix::sparseToDense() const
{
    DenseMatrix d(rows, vector<int>(cols, 0));
    for (int i = 0; i < rows; ++i)
        for (Node* n = rowLists[i].getHead(); n; n = n->nextInRow)
            d[n->row][n->col] = n->value;
    return d;
}




