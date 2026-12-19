#ifndef DSH_H
#define DSH_H

struct Node {
    int row, col, value;
    Node* right;
    Node* down;
};

class SparseMatrix {
public:
    SparseMatrix(int r, int c);
    ~SparseMatrix();

    void insert(int row, int col, int value);
    void update(int row, int col, int value);
    void remove(int row, int col);
    int get(int row, int col);
    void search(int value);

    Node* getRowHead(int i);
    Node* getColHead(int j);
    int getRows();
    int getCols();
    bool isValid(int row, int col);

private:
    int rows, cols;
    Node** rowHead;
    Node** colHead;
};

#endif
