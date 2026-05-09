#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <fstream>

using namespace std;
using namespace std::chrono;

// Resource Structure
struct Resource {
    int id;
    int priority;
    char data[64]; // Simulating actual payload for memory analysis
    Resource(int _id, int _p) : id(_id), priority(_p) {}
};

// ======================================================
// 1. ARRAY POOL (Mark-and-Sweep logic)
// ======================================================
class ArrayPool {
public:
    Resource** buffer;
    int capacity;
    int currentSize;
    int activeCount;

    ArrayPool() : capacity(100), currentSize(0), activeCount(0) {
        buffer = new Resource*[capacity];
        for(int i=0; i<capacity; i++) buffer[i] = nullptr;
    }

    void insert(int id, int p) {
        if (currentSize == capacity) {
            int oldCap = capacity;
            capacity *= 2; // Resizing logic
            Resource** newBuf = new Resource*[capacity];
            for (int i = 0; i < oldCap; i++) newBuf[i] = buffer[i];
            for (int i = oldCap; i < capacity; i++) newBuf[i] = nullptr;
            delete[] buffer;
            buffer = newBuf;
        }
        buffer[currentSize++] = new Resource(id, p);
        activeCount++;
    }

    void markDelete(int id) {
        for (int i = 0; i < currentSize; i++) {
            if (buffer[i] && buffer[i]->id == id) {
                delete buffer[i];
                buffer[i] = nullptr; // Mark as null
                activeCount--;
                return;
            }
        }
    }

    bool search(int id) {
        for (int i = 0; i < currentSize; i++) {
            if (buffer[i] && buffer[i]->id == id) return true;
        }
        return false;
    }

    void cleanup() { // Compaction
        int writeIdx = 0;
        for (int readIdx = 0; readIdx < currentSize; readIdx++) {
            if (buffer[readIdx] != nullptr) {
                buffer[writeIdx++] = buffer[readIdx];
            }
        }
        for (int i = writeIdx; i < currentSize; i++) buffer[i] = nullptr;
        currentSize = writeIdx;
    }

    size_t getMemory() { return capacity * sizeof(Resource*); }

    ~ArrayPool() {
        for (int i = 0; i < currentSize; i++) if(buffer[i]) delete buffer[i];
        delete[] buffer;
    }
};

// ======================================================
// 2. LINKED LIST POOL
// ======================================================
struct ListNode {
    Resource* res;
    ListNode* next;
    ListNode(Resource* r) : res(r), next(nullptr) {}
};

class LinkedListPool {
public:
    ListNode* head;
    int count;

    LinkedListPool() : head(nullptr), count(0) {}

    void insert(int id, int p) {
        ListNode* newNode = new ListNode(new Resource(id, p));
        newNode->next = head;
        head = newNode;
        count++;
    }

    void remove(int id) {
        ListNode **curr = &head;
        while (*curr) {
            ListNode *entry = *curr;
            if (entry->res->id == id) {
                *curr = entry->next;
                delete entry->res;
                delete entry;
                count--;
                return;
            }
            curr = &entry->next;
        }
    }

    bool search(int id) {
        ListNode* curr = head;
        while(curr) {
            if(curr->res->id == id) return true;
            curr = curr->next;
        }
        return false;
    }

    size_t getMemory() { return count * (sizeof(ListNode) + sizeof(Resource)); }
};

// ======================================================
// 3. HEAP POOL (Priority Based)
// ======================================================
class HeapPool {
public:
    vector<Resource*> heap;

    void insert(int id, int p) {
        heap.push_back(new Resource(id, p));
        push_heap(heap.begin(), heap.end(), [](Resource* a, Resource* b) {
            return a->priority > b->priority; // Min-heap
        });
    }

    void extractMin() {
        if (heap.empty()) return;
        pop_heap(heap.begin(), heap.end(), [](Resource* a, Resource* b) {
            return a->priority > b->priority;
        });
        delete heap.back();
        heap.pop_back();
    }

    bool search(int id) {
        for(auto r : heap) if(r->id == id) return true;
        return false;
    }

    size_t getMemory() { return heap.capacity() * sizeof(Resource*); }
};

// ======================================================
// MAIN BENCHMARKING ENGINE
// ======================================================
void runTest(int N) {
    ArrayPool ap;
    LinkedListPool lp;
    HeapPool hp;

    cout << "\n--- Size: " << N << " ---" << endl;
    cout << left << setw(15) << "Feature" << setw(15) << "Array" << setw(15) << "List" << setw(15) << "Heap" << endl;

    // INSERTION TIMING
    auto s1 = high_resolution_clock::now();
    for(int i=0; i<N; i++) ap.insert(i, i);
    auto e1 = high_resolution_clock::now();

    auto s2 = high_resolution_clock::now();
    for(int i=0; i<N; i++) lp.insert(i, i);
    auto e2 = high_resolution_clock::now();

    auto s3 = high_resolution_clock::now();
    for(int i=0; i<N; i++) hp.insert(i, i);
    auto e3 = high_resolution_clock::now();

    cout << setw(15) << "Insert (us)" 
         << setw(15) << duration_cast<microseconds>(e1-s1).count() 
         << setw(15) << duration_cast<microseconds>(e2-s2).count() 
         << setw(15) << duration_cast<microseconds>(e3-s3).count() << endl;

    // DELETE/EXTRACT TIMING
    s1 = high_resolution_clock::now();
    for(int i=0; i<N/10; i++) ap.markDelete(i*5);
    e1 = high_resolution_clock::now();

    s2 = high_resolution_clock::now();
    for(int i=0; i<N/10; i++) lp.remove(i*5);
    e2 = high_resolution_clock::now();

    s3 = high_resolution_clock::now();
    for(int i=0; i<N/10; i++) hp.extractMin();
    e3 = high_resolution_clock::now();

    cout << setw(15) << "Delete (us)" 
         << setw(15) << duration_cast<microseconds>(e1-s1).count() 
         << setw(15) << duration_cast<microseconds>(e2-s2).count() 
         << setw(15) << duration_cast<microseconds>(e3-s3).count() << endl;

    // SEARCH TIMING
    s1 = high_resolution_clock::now(); ap.search(N-1); e1 = high_resolution_clock::now();
    s2 = high_resolution_clock::now(); lp.search(N-1); e2 = high_resolution_clock::now();
    s3 = high_resolution_clock::now(); hp.search(N-1); e3 = high_resolution_clock::now();

    cout << setw(15) << "Search (us)" 
         << setw(15) << duration_cast<microseconds>(e1-s1).count() 
         << setw(15) << duration_cast<microseconds>(e2-s2).count() 
         << setw(15) << duration_cast<microseconds>(e3-s3).count() << endl;

    // STRUCTURAL ATTRIBUTES
    cout << setw(15) << "Memory (Bytes)" << setw(15) << ap.getMemory() << setw(15) << lp.getMemory() << setw(15) << hp.getMemory() << endl;
    cout << setw(15) << "Cleanup Req?" << setw(15) << "Yes (MS)" << setw(15) << "No" << setw(15) << "No" << endl;
    cout << setw(15) << "Priority Sup?" << setw(15) << "No" << setw(15) << "No" << setw(15) << "Yes" << endl;
    cout << setw(15) << "Cache Locality" << setw(15) << "Excellent" << setw(15) << "Poor" << setw(15) << "Good" << endl;
}

int main() {
    vector<int> sizes = {100, 500, 1000, 2500, 5000, 10000, 25000, 50000};
    for(int n : sizes) runTest(n);
    return 0;
}