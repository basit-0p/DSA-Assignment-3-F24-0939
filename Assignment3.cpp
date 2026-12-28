// Data Structures and Algorithms - Assignment 3
// Emergency Ambulance Dispatch System
// Student: Abdul Basit, Roll Number: F24-0939, Section A
// All required data structures are implemented manually (no STL containers).

#include <ctime>
#include <iostream>
#include <string>

using namespace std;

// ---------------- Record ----------------
struct Record {
    string id;
    string patientName;
    string pickupArea;
    string emergency;
    int priority;  // 1 = highest, 2 = medium, 3 = normal
};

void printRecord(const Record& r) {
    cout << r.id << " | " << r.patientName << " | " << r.pickupArea
         << " | " << r.emergency << " | Priority " << r.priority;
}

string compactRecord(const Record& r) {
    return r.id + "(P" + to_string(r.priority) + ")";
}

// Personalized parameters: RR = 39, T = 3, U = 9
// N = 8 + (39 mod 5) = 12
// Priority(k) = ((k * (U + 2) + T) mod 3) + 1
int priorityFor(int k) {
    const int T = 3;
    const int U = 9;
    return ((k * (U + 2) + T) % 3) + 1;
}

void buildRecords(Record records[], int n) {
    string names[12] = {"Abdul Basit", "Ahmed Raza", "Fatima Noor", "Bilal Khan",
                        "Ayesha Malik", "Usman Tariq", "Zainab Ali", "Hassan Shah",
                        "Maryam Iqbal", "Ali Hamza", "Sana Fatima", "Omar Farooq"};
    string areas[12] = {"Main Bazaar, Haripur", "Khalabat Township", "University Road, Haripur",
                        "Darband Road, Haripur", "GT Road, Haripur", "Khanpur Road",
                        "Sikandar Pur, Haripur", "Sarai Saleh", "Hattar Road",
                        "Kot Najibullah", "Dingi Village", "Panian, Haripur"};
    string emergencies[12] = {"Chest pain", "Road accident injury", "Asthma attack",
                              "Leg fracture", "High fever", "Heart palpitations",
                              "Burn injury", "Severe abdominal pain", "Breathing difficulty",
                              "Head injury", "Pregnancy emergency", "Stroke symptoms"};
    for (int k = 1; k <= n; k++) {
        records[k - 1].id = "39" + string(k < 10 ? "0" : "") + to_string(k);
        records[k - 1].patientName = names[k - 1];
        records[k - 1].pickupArea = areas[k - 1];
        records[k - 1].emergency = emergencies[k - 1];
        records[k - 1].priority = priorityFor(k);
    }
}

Record vipRecord() {
    Record vip;
    vip.id = "3999";
    vip.patientName = "Muhammad Iqbal (VIP)";
    vip.pickupArea = "Civil Hospital Road, Haripur";
    vip.emergency = "Cardiac arrest";
    vip.priority = 1;
    return vip;
}

// ---------------- Banner ----------------
void showBanner() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    char dateBuffer[32];
    char timeBuffer[32];
    strftime(dateBuffer, sizeof(dateBuffer), "%d-%m-%Y", local);
    strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", local);

    cout << "========================================================\n";
    cout << "        DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 3\n\n";
    cout << "Student Name : Abdul Basit\n";
    cout << "Roll Number  : F24-0939\n";
    cout << "Date         : " << dateBuffer << "\n";
    cout << "Time         : " << timeBuffer << "\n";
    cout << "========================================================\n";
    cout << "Emergency Ambulance Dispatch System\n";
}

// ---------------- Part 1: Queue using singly linked list ----------------
class Queue {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };
    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    ~Queue() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void enqueue(const Record& r) {
        Node* node = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    bool dequeue(Record& removed) {
        if (isEmpty()) return false;
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) rearNode = nullptr;
        delete temp;
        count--;
        return true;
    }

    bool front(Record& result) const {
        if (isEmpty()) return false;
        result = frontNode->data;
        return true;
    }

    bool rear(Record& result) const {
        if (isEmpty()) return false;
        result = rearNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue (front -> rear), size = " << count << ":\n";
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next) {
            cout << "  ";
            printRecord(cur->data);
            cout << "\n";
        }
    }
};

void queueDemo(const Record records[], int n) {
    cout << "\n----- Part 1: Queue Using a Singly Linked List -----\n";
    Queue q;
    for (int i = 0; i < n; i++) q.enqueue(records[i]);
    cout << "Inserted all " << n << " records in original order.\n";
    q.display();

    for (int i = 1; i <= 3; i++) {
        Record removed;
        q.dequeue(removed);
        cout << "\nDequeue " << i << " (served first, FIFO): ";
        printRecord(removed);
        cout << "\n";
        Record f, r;
        if (q.front(f)) {
            cout << "  Front now: " << compactRecord(f) << "\n";
        }
        if (q.rear(r)) {
            cout << "  Rear now : " << compactRecord(r) << "\n";
        }
        cout << "  Queue size now: " << q.size() << "\n";
    }
    cout << "\nQueue after 3 dequeues:\n";
    q.display();

    cout << "\nEmpty queue test:\n";
    Queue emptyQueue;
    Record dummy;
    if (!emptyQueue.dequeue(dummy)) {
        cout << "  Dequeue attempted on an empty queue: nothing to remove, "
                "queue is empty (isEmpty = true). No crash.\n";
    }
    if (!emptyQueue.front(dummy)) {
        cout << "  Front of empty queue: no record available.\n";
    }
}

// ---------------- Part 2: Priority queue using sorted singly linked list ----------------
class PriorityQueue {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };
    Node* head;
    int count;

public:
    PriorityQueue() : head(nullptr), count(0) {}
    ~PriorityQueue() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    bool isEmpty() const { return head == nullptr; }

    // Stable insertion: a new record goes after all existing records with
    // the same priority, so equal-priority records keep arrival order.
    void insert(const Record& r) {
        Node* node = new Node(r);
        if (head == nullptr || r.priority < head->data.priority) {
            node->next = head;
            head = node;
        } else {
            Node* cur = head;
            while (cur->next != nullptr && cur->next->data.priority <= r.priority) {
                cur = cur->next;
            }
            node->next = cur->next;
            cur->next = node;
        }
        count++;
    }

    bool serve(Record& removed) {
        if (isEmpty()) return false;
        Node* temp = head;
        removed = temp->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    void displayCompact() const {
        if (isEmpty()) {
            cout << "(empty)";
            return;
        }
        bool first = true;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (!first) cout << " -> ";
            cout << compactRecord(cur->data);
            first = false;
        }
    }

    int size() const { return count; }
};

void priorityQueueDemo(const Record records[], int n) {
    cout << "\n----- Part 2: Priority Queue Using a Sorted Singly Linked List -----\n";
    cout << "Priority 1 is served first. Equal priority keeps arrival order (stable).\n";
    PriorityQueue pq;
    for (int i = 0; i < n; i++) {
        pq.insert(records[i]);
        cout << "After inserting " << compactRecord(records[i]) << ": ";
        pq.displayCompact();
        cout << "\n";
    }
    cout << "\nServing all records one at a time:\n";
    string order;
    Record served;
    int step = 1;
    while (pq.serve(served)) {
        cout << "  Served " << step << ": ";
        printRecord(served);
        cout << "\n";
        if (!order.empty()) order += ", ";
        order += served.id;
        step++;
    }
    cout << "Serving order: " << order << "\n";
}

// ---------------- Part 3: Deque using doubly linked list ----------------
class Deque {
private:
    struct Node {
        Record data;
        Node* prev;
        Node* next;
        Node(const Record& r) : data(r), prev(nullptr), next(nullptr) {}
    };
    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Deque() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    ~Deque() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
    Deque(const Deque&) = delete;
    Deque& operator=(const Deque&) = delete;

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void insertFront(const Record& r) {
        Node* node = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            node->next = frontNode;
            frontNode->prev = node;
            frontNode = node;
        }
        count++;
    }

    void insertRear(const Record& r) {
        Node* node = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            node->prev = rearNode;
            rearNode->next = node;
            rearNode = node;
        }
        count++;
    }

    bool deleteFront(Record& removed) {
        if (isEmpty()) return false;
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode != nullptr) {
            frontNode->prev = nullptr;
        } else {
            rearNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(Record& removed) {
        if (isEmpty()) return false;
        Node* temp = rearNode;
        removed = temp->data;
        rearNode = rearNode->prev;
        if (rearNode != nullptr) {
            rearNode->next = nullptr;
        } else {
            frontNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void displayCompact() const {
        if (isEmpty()) {
            cout << "(empty)";
            return;
        }
        bool first = true;
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next) {
            if (!first) cout << " <-> ";
            cout << compactRecord(cur->data);
            first = false;
        }
    }

    void display() const {
        cout << "Deque (front -> rear), size = " << count << ":\n";
        if (isEmpty()) {
            cout << "  Deque is empty.\n";
            return;
        }
        for (Node* cur = frontNode; cur != nullptr; cur = cur->next) {
            cout << "  ";
            printRecord(cur->data);
            cout << "\n";
        }
    }
};

void dequeDemo(const Record records[], int n) {
    cout << "\n----- Part 3: Deque Using a Doubly Linked List -----\n";
    Deque dq;
    for (int i = 0; i < n; i++) {
        dq.insertRear(records[i]);
        cout << "insertRear " << compactRecord(records[i]) << ": ";
        dq.displayCompact();
        cout << "\n";
    }

    Record vip = vipRecord();
    dq.insertFront(vip);
    cout << "\ninsertFront VIP " << compactRecord(vip) << ":\n";
    dq.displayCompact();
    cout << "\n";

    Record removed;
    dq.deleteRear(removed);
    cout << "\ndeleteRear removed most recent original record " << compactRecord(removed) << ":\n";
    dq.displayCompact();
    cout << "\n";

    dq.deleteFront(removed);
    cout << "\ndeleteFront removed " << compactRecord(removed) << " (front-end deletion demo):\n";
    dq.displayCompact();
    cout << "\n";

    dq.insertFront(vip);
    cout << "\ninsertFront VIP " << compactRecord(vip) << " again (front-end insertion demo):\n";
    dq.display();
}

// ---------------- Part 4: Searching ----------------
int linearSearch(const Record arr[], int n, const string& target, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == target) return i;
    }
    return -1;
}

// Own sorting implementation (selection sort), ascending by record ID.
void sortById(Record arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].id < arr[minIndex].id) minIndex = j;
        }
        if (minIndex != i) {
            Record temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}

int binarySearch(const Record arr[], int n, const string& target, int& comparisons) {
    comparisons = 0;
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;
        cout << "    Iteration " << comparisons << ": low = " << low
             << " (" << arr[low].id << "), mid = " << mid
             << " (" << arr[mid].id << "), high = " << high
             << " (" << arr[high].id << ")\n";
        if (arr[mid].id == target) return mid;
        if (target < arr[mid].id) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

void searchingDemo(const Record records[], int n) {
    cout << "\n----- Part 4: Searching in Unsorted and Sorted Arrays -----\n";
    Record arr[12];
    for (int i = 0; i < n; i++) arr[i] = records[i];

    cout << "Array of records (original order): ";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i].id;
    }
    cout << "\n";

    int comparisons = 0;
    int index = linearSearch(arr, n, "3904", comparisons);
    cout << "\nLinear Search for existing ID 3904: ";
    if (index >= 0) {
        cout << "found at index " << index << " (";
        printRecord(arr[index]);
        cout << ")";
    } else {
        cout << "not found";
    }
    cout << ", comparisons = " << comparisons << "\n";

    index = linearSearch(arr, n, "3900", comparisons);
    cout << "Linear Search for missing ID 3900: "
         << (index >= 0 ? "found" : "not found")
         << ", comparisons = " << comparisons << "\n";

    sortById(arr, n);
    cout << "\nArray sorted in ascending order of ID (own selection sort): ";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i].id;
    }
    cout << "\n";

    cout << "\nBinary Search for existing ID 3904:\n";
    index = binarySearch(arr, n, "3904", comparisons);
    cout << "  Result: ";
    if (index >= 0) {
        cout << "found at index " << index << " (";
        printRecord(arr[index]);
        cout << ")";
    } else {
        cout << "not found";
    }
    cout << ", comparisons = " << comparisons << "\n";

    cout << "\nBinary Search for missing ID 3900:\n";
    index = binarySearch(arr, n, "3900", comparisons);
    cout << "  Result: " << (index >= 0 ? "found" : "not found")
         << ", comparisons = " << comparisons << "\n";
}

// ---------------- Main / menu ----------------
int main() {
    const int N = 12;
    Record records[12];
    buildRecords(records, N);

    showBanner();

    int choice = -1;
    while (choice != 0) {
        cout << "\n----- Menu -----\n";
        cout << "1. Part 1: Queue demo\n";
        cout << "2. Part 2: Priority Queue demo\n";
        cout << "3. Part 3: Deque demo\n";
        cout << "4. Part 4: Searching demo\n";
        cout << "5. AUTO-DEMO: run all required practical sequences in order\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            string junk;
            cin >> junk;
            cout << "Invalid input. Please enter a number from the menu.\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: queueDemo(records, N); break;
            case 2: priorityQueueDemo(records, N); break;
            case 3: dequeDemo(records, N); break;
            case 4: searchingDemo(records, N); break;
            case 5:
                cout << "\n========== AUTO-DEMO START ==========\n";
                queueDemo(records, N);
                priorityQueueDemo(records, N);
                dequeDemo(records, N);
                searchingDemo(records, N);
                cout << "\n========== AUTO-DEMO END ==========\n";
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Please select 0 to 5.\n";
                break;
        }
    }
    return 0;
}
