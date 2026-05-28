//CHANGES: Added prev node
class Node
{
public:
    int key;
    Node* prev;
    Node* next;
    Node(int k, Node* p = nullptr, Node* n = nullptr)
        : key(k), prev(p), next(n) {}
};

using PNode = Node*;