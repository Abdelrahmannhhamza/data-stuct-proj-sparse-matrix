#include "dsh.h"
#include <iostream>
using namespace std;

SparseMatrix::SparseMatrix(int r, int c) {
    rows = r;
    cols = c;
    rowHead = new Node*[rows];
    colHead = new Node*[cols];
    for (int i = 0; i < rows; i++) rowHead[i] = nullptr;
    for (int j = 0; j < cols; j++) colHead[j] = nullptr;
}

SparseMatrix::~SparseMatrix() {
    for (int i = 0; i < rows; i++) {
        Node* cur = rowHead[i];
        while (cur != nullptr) {
            Node* next = cur->right;
            delete cur;
            cur = next;
        }
    }
    delete[] rowHead;
    delete[] colHead;
}

bool SparseMatrix::isValid(int row, int col) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        cout << "Error: (" << row << ", " << col << ") is out of range\n";
        return false;
    }
    return true;
}

Node* SparseMatrix::getRowHead(int i) { return rowHead[i]; }
Node* SparseMatrix::getColHead(int j) { return colHead[j]; }
int SparseMatrix::getRows() { return rows; }
int SparseMatrix::getCols() { return cols; }

void SparseMatrix::insert(int row, int col, int value) {
    if (!isValid(row, col)) return;

    if (value == 0) {
        remove(row, col);
        return;
    }

    Node* prev = nullptr;
    Node* cur = rowHead[row];
    while (cur != nullptr && cur->col < col) {
        prev = cur;
        cur = cur->right;
    }

    if (cur != nullptr && cur->col == col) {
        cur->value = value;
        return;
    }

    Node* node = new Node;
    node->row = row;
    node->col = col;
    node->value = value;

    node->right = cur;
    if (prev == nullptr) rowHead[row] = node;
    else prev->right = node;

    prev = nullptr;
    cur = colHead[col];
    while (cur != nullptr && cur->row < row) {
        prev = cur;
        cur = cur->down;
    }

    node->down = cur;
    if (prev == nullptr) colHead[col] = node;
    else prev->down = node;
}

void SparseMatrix::update(int row, int col, int value) {
    if (!isValid(row, col)) return;

    if (get(row, col) == 0) {
        cout << "Error: nothing to update at (" << row << ", " << col << ")\n";
        return;
    }

    insert(row, col, value);
}

void SparseMatrix::remove(int row, int col) {
    if (!isValid(row, col)) return;

    Node* prev = nullptr;
    Node* target = rowHead[row];
    while (target != nullptr && target->col < col) {
        prev = target;
        target = target->right;
    }

    if (target == nullptr || target->col != col) return;

    if (prev == nullptr) rowHead[row] = target->right;
    else prev->right = target->right;

    prev = nullptr;
    Node* cur = colHead[col];
    while (cur != target) {
        prev = cur;
        cur = cur->down;
    }

    if (prev == nullptr) colHead[col] = target->down;
    else prev->down = target->down;

    delete target;
}

int SparseMatrix::get(int row, int col) {
    if (!isValid(row, col)) return 0;

    Node* cur = rowHead[row];
    while (cur != nullptr && cur->col < col)
        cur = cur->right;

    if (cur != nullptr && cur->col == col) return cur->value;
    return 0;
}

void SparseMatrix::search(int value) {
    bool found = false;
    for (int i = 0; i < rows; i++) {
        for (Node* cur = rowHead[i]; cur != nullptr; cur = cur->right) {
            if (cur->value == value) {
                cout << value << " found at (" << cur->row << ", " << cur->col << ")\n";
                found = true;
            }
        }
    }
    if (!found) cout << value << " not found\n";
}
