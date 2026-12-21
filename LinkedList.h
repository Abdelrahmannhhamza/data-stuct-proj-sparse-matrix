#ifndef LINKED_LIST_H
#define LINKED_LIST_H

struct Node {
    int   row;
    int   col;
    int   value;
    Node* nextInRow;
    Node* nextInCol;
};

class LinkedList {
public:
    LinkedList(bool isRowList = true);

    Node* getHead() const;
    Node* next(Node* n) const;
    Node* find(int index) const;
    void  insert(Node* n);
    bool  remove(Node* n);
    void  clear();

private:
    int  position(Node* n) const;
    void setNext(Node* n, Node* nextNode);

    Node* head;
    bool  isRowList;
};

#endif
