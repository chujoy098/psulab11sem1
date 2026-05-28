#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <initializer_list>
#include "node.cpp"


class DoublyLinkedList
{
public:
    PNode head;
    PNode tail;
    DoublyLinkedList() : head(nullptr), tail(nullptr), size_(0) {}
    DoublyLinkedList(std::initializer_list<int> values)
        : head(nullptr), tail(nullptr), size_(0)
    {
        for (int v : values) pushBack(v);
    }
    ~DoublyLinkedList()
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
            tail       = node;
        }
        ++size_;
    }
    int popFront()
    {
        if (!head) {std::cerr<<("popFront on empty list.");return;}
        int val = head->key;
        PNode dead = head;
        head = head->next;
        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;
        delete dead;
        --size_;
        return val;
    }

    int popBack()
    {
        if (!tail) {std::cerr<<("popBack on empty list.");return;}
        int val  = tail->key;
        PNode dead = tail;
        tail = tail->prev;
        if (tail)
            tail->next = nullptr;
        else
            head = nullptr;
        delete dead;
        --size_;
        return val;
    }

    int  size() const { return size_; }
    bool isEmpty() const { return size_ == 0; }

    void print(const std::string& label = "") const
    {
        if (!label.empty()) std::cout << label << "\n";
        std::cout << "  size=" << size_ << "\n  null <-> ";
        for (PNode cur = head; cur; cur = cur->next)
        {
            std::cout << cur->key;
            if (cur == head) std::cout << "(head)";
            if (cur == tail) std::cout << "(tail)";
            std::cout << (cur->next ? " <-> " : " <-> null");
        }
        std::cout << "\n";
    }


    void writeInterleaved(std::ostream& out, bool firstCall = true)
    {
        if (isEmpty()) return;

        if (!firstCall) out << ' ';
        out << popFront();

        if (isEmpty()) return;

        out << ' ' << popBack();

        writeInterleaved(out, firstCall=false);
    }

private:
    int size_ = 0;
};

void lw65()
{
    const std::string outputFile = "output3.txt";

    std::ofstream fout(outputFile);
    if (!fout)
    {
        std::cerr << "Error: cannot open \"" << outputFile << "\".\n";
        return;
    }

    std::cout << "listwork65\n\n";

    {
        DoublyLinkedList list = {1, 2, 3, 4, 5};
        list.print("Test A – odd (5 elements):");
        std::cout << "  expected : 1 5 2 4 3\n  result   : ";
        list.writeInterleaved(std::cout);
        std::cout << "\n\n";
    }

    {
        DoublyLinkedList list = {1, 2, 3, 4};
        list.print("Test B – even (4 elements):");
        std::cout << "  expected : 1 4 2 3\n  result   : ";
        list.writeInterleaved(std::cout);
        std::cout << "\n\n";
    }

    {
        DoublyLinkedList list = {42};
        list.print("Test C – single element:");
        std::cout << "  expected : 42\n  result   : ";
        list.writeInterleaved(std::cout);
        std::cout << "\n\n";
    }

    {
        DoublyLinkedList list = {7, 3};
        list.print("Test D – two elements:");
        std::cout << "  expected : 7 3\n  result   : ";
        list.writeInterleaved(std::cout);
        std::cout << "\n\n";
    }

    {
        DoublyLinkedList list = {1, 2, 3, 4, 5};
        list.writeInterleaved(fout);
        fout << "\n";
    }

    std::cout << "Written to \"" << outputFile << "\".\n";
    return;
}
