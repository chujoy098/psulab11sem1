#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "node.cpp"
class CyclicList
{
public:
    PNode P1;
    CyclicList() : P1(nullptr), tail(nullptr), cur(nullptr),
    prev(nullptr), size_(0) {}

    ~CyclicList()
    {
        if (!P1) return;
        tail->next = nullptr;
        while (P1)
        {
            PNode tmp = P1;
            P1        = P1->next;
            delete tmp;
        }
    }
    void pushBack(int key)
    {
        PNode node = new Node(key);
        if (!P1)
        {
            P1 = tail = node;
            node->next = P1;
        }
        else
        {
            tail->next = node;
            tail= node;
            tail->next = P1;
        }
        ++size_;
    }
    int  size() const { return size_; }
    bool isEmpty() const { return size_ == 0; }
    int eliminateNext(int K, std::ostream& out)
    {
        if (isEmpty())
            throw std::runtime_error("eliminateNext called on empty list.");

        int value = cur->key;
        out << value << "\n";

        if (size_ == 1)
        {
            delete cur;
            P1 = tail = cur = prev = nullptr;
            --size_;
            return value;
        }
        if (cur == tail) tail = prev;


        PNode dead  = cur;
        prev->next = cur->next;
        cur = prev->next;
        delete dead;
        --size_;

        P1 = tail->next;

        // Advance K-1 more steps
        for (int i = 0; i < K - 1; ++i)
        {
            prev = cur;
            cur  = cur->next;
        }

        return value;
    }

    /* Call once after all pushBack calls, before any eliminateNext calls.
     * Seeds the traversal pointers. */
    void initTraversal()
    {
        if (!P1) return;
        cur  = P1;
        prev = tail;   // prev->next == P1 == cur
    }

    /* Print the current circle state to stdout (for diagnostics). */
    void print(const std::string& label = "") const
    {
        if (!label.empty()) std::cout << label << "\n";
        if (isEmpty()) { std::cout << "  (empty)\n"; return; }

        std::cout << "  P1=" << P1 << "  size=" << size_ << "\n  ";
        PNode start = P1;
        PNode cur   = start;
        do {
            std::cout << cur->key
                      << (cur == cur ? "[cur]" : "")
                      << " -> ";
            cur = cur->next;
        } while (cur != start);
        std::cout << "(back to P1)\n";
    }

private:
    PNode tail;
    PNode cur;
    PNode prev;
    // errors out if i dont name it with a _
    int size_;
};
class FileReader
{
public:
    explicit FileReader(const std::string& filename)
    {
        std::ifstream fin(filename);
        if (!fin)
        {
            std::cerr << ("Cannot open \"" + filename + "\".");
            return;}

            if (!(fin >> n_ >> k_) || n_ <= 0 || k_ < 1){
            std::cerr << (
                "First line must contain N > 0 and K ≥ 1."); return;}
 
        values_.resize(n_);
        for (int i = 0; i < n_; ++i)
            if (!(fin >> values_[i])){
                std::cerr << (
                    "Expected " + std::to_string(n_) + " integers; "
                    "could not read value #" + std::to_string(i + 1) + ".");}
    }
 
    int n()const { return n_; }
    int k()const { return k_; }
    const std::vector<int>& values() const { return values_; }
 
private:
    int n_ = 0, k_ = 0;
    std::vector<int> values_;

};

void lw69()
{
    const std::string inputFile  = "input.txt";
    const std::string outputFile = "output.txt";
        FileReader reader(inputFile);
        const int  N = reader.n();
        const int  K = reader.k();
 
        std::cout << "N=" << N << "  K=" << K << "\n"
                  << "Values: ";
        for (int v : reader.values()) std::cout << v << " ";
        std::cout << "\n\n";
 
        CyclicList list;
        for (int v : reader.values()) list.pushBack(v);
        list.initTraversal();
 
        list.print("Initial circle:");
        std::cout << "\n";
 
        std::ofstream fout(outputFile);
        if (!fout)
            throw std::runtime_error("Cannot open \"" + outputFile + "\".");
 
        std::cout << "Elimination order (step K=" << K << "):\n";
        int step = 1;
        while (!list.isEmpty())
        {
            int val = list.eliminateNext(K, fout);
            std::cout << "  step " << step++ << ": removed " << val;
            if (!list.isEmpty())
            {
                std::cout << "  →  remaining: ";
                PNode start = list.P1, cur = start;
                do { std::cout << cur->key << " "; cur = cur->next; }
                while (cur != start);
            }
            std::cout << "\n";
        }
 
        std::cout << "\nResults written to \"" << outputFile << "\".\n";
    return;
}
