#include "LinkedList.h"

LinkedList::LinkedList(bool isRowList)
    : head(nullptr), isRowList(isRowList)
{
}

Node* LinkedList::getHead() const
{
    return head;
}

Node* LinkedList::next(Node* n) const
{
    if (isRowList) return n->nextInRow;
    return n->nextInCol;
}

void LinkedList::setNext(Node* n, Node* nextNode)
{
    if (isRowList) n->nextInRow = nextNode;
    else           n->nextInCol = nextNode;
}

int LinkedList::position(Node* n) const
{
    if (isRowList) return n->col;
    return n->row;
}

Node* LinkedList::find(int index) const
{
    for (Node* cur = head; cur && position(cur) <= index; cur = next(cur))
        if (position(cur) == index) return cur;
    return nullptr;
}

void LinkedList::insert(Node* n)
{
    Node* prev = nullptr;
    Node* cur  = head;
    while (cur && position(cur) < position(n)) {
        prev = cur;
        cur  = next(cur);
    }

    setNext(n, cur);
    if (prev) setNext(prev, n);
    else      head = n;
}

bool LinkedList::remove(Node* n)
{
    Node* prev = nullptr;
    Node* cur  = head;
    while (cur && cur != n) {
        prev = cur;
        cur  = next(cur);
    }
    if (!cur) return false;

    if (prev) setNext(prev, next(cur));
    else      head = next(cur);
    setNext(cur, nullptr);
    return true;
}

void LinkedList::clear()
{
    head = nullptr;
}
