#include <iostream>
#include <string>
#include <initializer_list>
#include <limits>
#include "node.cpp"

class List
{
public:
    PNode head;
    PNode tail;

    List() : head(nullptr), tail(nullptr), size_(0) {}

    List(std::initializer_list<int> values)
        : head(nullptr), tail(nullptr), size_(0)
    {
        for (int v : values) pushBack(v);
    }

    ~List()
    {
        PNode cur = head;
        while (cur)
        {
            PNode tmp = cur;
            cur       = cur->next;
            delete tmp;
        }
    }

    void pushBack(int key)
    {
        PNode node = new Node(key, tail, nullptr);
        if (!tail)
            head = tail = node;
        else
        {
            tail->next = node;
            tail = node;
        }
        ++size_;
    }

    int size() const { return size_; }

private:
    int size_ = 0;

public:

    void printBetween(std::ostream& out = std::cout) const
    {
        if (size_ < 3)
        {
            out << "(list has fewer than 3 elements – "
                   "no elements can lie between min and max)\n";
            return;
        }

        PNode minNode = head;
        PNode maxNode = head;

        for (PNode cur = head->next; cur; cur = cur->next)
        {
            if (cur->key < minNode->key) minNode = cur;
            if (cur->key > maxNode->key) maxNode = cur;
        }

        PNode first = nullptr;
        PNode second = nullptr;

        for (PNode cur = head; cur; cur = cur->next)
        {
            if (cur == minNode || cur == maxNode)
            {
                if (!first) { first = cur; }
                else { second = cur; break; }
            }
        }
        out << "min=" << minNode->key << "  max=" << maxNode->key << "\n";
        out << "Elements between them (in list order):\n  ";

        bool anyPrinted = false;
        for (PNode cur = first->next; cur != second; cur = cur->next)
        {
            out << cur->key << " ";
            anyPrinted = true;
        }

        if (!anyPrinted)
            out << "(min and max are adjacent – nothing between them)";

        out << "\n";
    }
    void print(const std::string& label = "") const
    {
        if (!label.empty()) std::cout << label << "\n";
        std::cout << "  head=" << head << "  tail=" << tail
                  << "  size=" << size_ << "\n  ";

        if (!head) { std::cout << "(empty)\n"; return; }

        std::cout << "null <-> ";
        for (PNode cur = head; cur; cur = cur->next)
        {
            std::cout << cur->key;
            if (cur == head) std::cout << "(head)";
            if (cur == tail) std::cout << "(tail)";
            std::cout << (cur->next ? " <-> " : " <-> null");
        }
        std::cout << "\n";
    }
};

void lw41()
{
    std::cout << "listwork41. list where we output all els between min and max\n\n";
    {
        List list = {7, 2, 1, 4, 9, 6, 5}; //I remain too lazy to generate inputs
        list.print("Test A – list:");
        std::cout << "\n";
        list.printBetween();
    }

    std::cout << "\n";

    {
        List list = {3, 9, 4, 6, 2, 8, 1}; //it would probably be faster to generate inputs actually
        list.print("Test B – list:");
        std::cout << "\n";
        list.printBetween();
    }

    std::cout << "\n";

    {
        List list = {4, 6, 1, 9, 3, 7}; //but i don't really care
        list.print("Test C – adjacent min & max:");
        std::cout << "\n";
        list.printBetween();
    }

    std::cout << "\n";

    {
        List list = {1, 5, 3, 8, 6, 9};
        list.print("Test D – min at head, max at tail:");
        std::cout << "\n";
        list.printBetween();
    }

    return;
}