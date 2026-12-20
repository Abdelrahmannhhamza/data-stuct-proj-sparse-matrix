#include "SparseMatrix.h"

bool SparseMatrix::sameDimensions(const SparseMatrix* other) const
{
    return other && rows == other->rows && cols == other->cols;
}

SparseMatrix* SparseMatrix::combine(const SparseMatrix* other, int sign) const
{
    if (!sameDimensions(other)) return nullptr;

    SparseMatrix* result = new SparseMatrix(rows, cols);

    for (int i = 0; i < rows; ++i) {
        Node* pa = rowLists[i].getHead();
        Node* pb = other->rowLists[i].getHead();

        while (pa || pb) {
            if (pb == nullptr || (pa && pa->col < pb->col)) {
                result->insertElement(i, pa->col, pa->value);
                pa = pa->nextInRow;
            }
            else if (pa == nullptr || pb->col < pa->col) {
                result->insertElement(i, pb->col, sign * pb->value);
                pb = pb->nextInRow;
            }
            else {
                int sum = pa->value + sign * pb->value;
                if (sum != 0) result->insertElement(i, pa->col, sum);
                pa = pa->nextInRow;
                pb = pb->nextInRow;
            }
        }
    }
    return result;
}

SparseMatrix* SparseMatrix::addMatrices(const SparseMatrix* other) const
{
    return combine(other, +1);
}

SparseMatrix* SparseMatrix::subtractMatrices(const SparseMatrix* other) const
{
    return combine(other, -1);
}

SparseMatrix* SparseMatrix::scalarMultiply(int k) const
{
    SparseMatrix* result = new SparseMatrix(rows, cols);
    if (k != 0) {
        for (int i = 0; i < rows; ++i)
            for (Node* n = rowLists[i].getHead(); n; n = n->nextInRow)
                result->insertElement(n->row, n->col, n->value * k);
    }
    return result;
}

bool SparseMatrix::matricesEqual(const SparseMatrix* other) const
{
    if (!sameDimensions(other)) return false;
    if (count != other->count) return false;

    for (int i = 0; i < rows; ++i) {
        Node* pa = rowLists[i].getHead();
        Node* pb = other->rowLists[i].getHead();
        while (pa && pb) {
            if (pa->col != pb->col || pa->value != pb->value) return false;
            pa = pa->nextInRow;
            pb = pb->nextInRow;
        }
        if (pa || pb) return false;
    }
    return true;
}
