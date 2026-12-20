#include "SparseMatrix.h"

SparseMatrix* SparseMatrix::transposeMatrix() const
{
    SparseMatrix* result = new SparseMatrix(cols, rows);
    for (int j = 0; j < cols; ++j)
        for (Node* n = colLists[j].getHead(); n; n = n->nextInCol)
            result->insertElement(n->col, n->row, n->value);
    return result;
}

bool SparseMatrix::canMultiply(const SparseMatrix* other) const
{
    return other && cols == other->rows;
}

SparseMatrix* SparseMatrix::multiplyMatrices(const SparseMatrix* other) const
{
    if (!canMultiply(other)) return nullptr;

    SparseMatrix* result = new SparseMatrix(rows, other->cols);

    for (int i = 0; i < rows; ++i) {
        Node* rowA = rowLists[i].getHead();
        if (!rowA) continue;

        for (int j = 0; j < other->cols; ++j) {
            Node* colB = other->colLists[j].getHead();
            if (!colB) continue;

            int   sum = 0;
            Node* pa  = rowA;
            Node* pb  = colB;
            while (pa && pb) {
                if (pa->col < pb->row)      pa = pa->nextInRow;
                else if (pb->row < pa->col) pb = pb->nextInCol;
                else {
                    sum += pa->value * pb->value;
                    pa = pa->nextInRow;
                    pb = pb->nextInCol;
                }
            }
            if (sum != 0) result->insertElement(i, j, sum);
        }
    }
    return result;
}
