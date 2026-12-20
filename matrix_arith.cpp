#include "SparseMatrix.h"

bool sameDimensions(const SparseMatrix* a, const SparseMatrix* b)
{
    return a && b && a->rows == b->rows && a->cols == b->cols;
}

static SparseMatrix* combine(const SparseMatrix* a, const SparseMatrix* b, int sign)
{
    if (!sameDimensions(a, b)) return nullptr;

    MatrixBuilder out = beginBuild(a->rows, a->cols);

    for (int i = 0; i < a->rows; ++i) {
        Node* pa = a->rowHeads[i];
        Node* pb = b->rowHeads[i];

        while (pa || pb) {
            if (pb == nullptr || (pa && pa->col < pb->col)) {
                appendEntry(out, i, pa->col, pa->value);
                pa = pa->nextInRow;
            }
            else if (pa == nullptr || pb->col < pa->col) {
                appendEntry(out, i, pb->col, sign * pb->value);
                pb = pb->nextInRow;
            }
            else {
                int sum = pa->value + sign * pb->value;
                if (sum != 0) appendEntry(out, i, pa->col, sum);
                pa = pa->nextInRow;
                pb = pb->nextInRow;
            }
        }
    }
    return finishBuild(out);
}

SparseMatrix* addMatrices(const SparseMatrix* a, const SparseMatrix* b)
{
    return combine(a, b, +1);
}

SparseMatrix* subtractMatrices(const SparseMatrix* a, const SparseMatrix* b)
{
    return combine(a, b, -1);
}

SparseMatrix* scalarMultiply(const SparseMatrix* a, int k)
{
    if (!a) return nullptr;
    MatrixBuilder out = beginBuild(a->rows, a->cols);
    if (k != 0) {
        for (int i = 0; i < a->rows; ++i)
            for (Node* n = a->rowHeads[i]; n; n = n->nextInRow)
                appendEntry(out, n->row, n->col, n->value * k);
    }
    return finishBuild(out);
}

bool matricesEqual(const SparseMatrix* a, const SparseMatrix* b)
{
    if (!sameDimensions(a, b)) return false;
    if (a->count != b->count) return false;

    for (int i = 0; i < a->rows; ++i) {
        Node* pa = a->rowHeads[i];
        Node* pb = b->rowHeads[i];
        while (pa && pb) {
            if (pa->col != pb->col || pa->value != pb->value) return false;
            pa = pa->nextInRow;
            pb = pb->nextInRow;
        }
        if (pa || pb) return false;
    }
    return true;
}
