#include <iostream>
#include <string>
using namespace std;

struct Node {
    int info;
    Node* next;
};

// ==================== ÂÂ²Ä ====================

int inputInt(const string& msg) {
    int x;
    cout << msg;
    cin >> x;
    return x;
}

// ==================== ÑÒÂÎÐÅÍÍß ====================

void pushBack(Node*& head, int value) {
    Node* newNode = new Node{ value, nullptr };

    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* cur = head;
    while (cur->next != head)
        cur = cur->next;

    cur->next = newNode;
    newNode->next = head;
}

void createList(Node*& head, int n) {
    for (int i = 0; i < n; i++) {
        int val = inputInt("Åëåìåíò " + to_string(i + 1) + ": ");
        pushBack(head, val);
    }
}

// ==================== ÂÈÂ²Ä ====================

void printList(Node* head) {
    if (!head) {
        cout << "Ñïèñîê ïîðîæí³é\n";
        return;
    }

    Node* cur = head;
    do {
        cout << cur->info << " -> ";
        cur = cur->next;
    } while (cur != head);

    cout << "(head)\n";
}

// ==================== ²ÒÅÐÀÖ²ß ====================

bool containsIter(Node* head, int value) {
    if (!head) return false;

    Node* cur = head;
    do {
        if (cur->info == value)
            return true;
        cur = cur->next;
    } while (cur != head);

    return false;
}

bool isSubsetIter(Node* L1, Node* L2) {
    if (!L1) return true;

    Node* cur = L1;
    do {
        if (!containsIter(L2, cur->info))
            return false;
        cur = cur->next;
    } while (cur != L1);

    return true;
}

// ==================== Î×ÈÙÅÍÍß ====================

void destroyList(Node*& head) {
    if (!head) return;

    Node* cur = head->next;
    while (cur != head) {
        Node* temp = cur;
        cur = cur->next;
        delete temp;
    }

    delete head;
    head = nullptr;
}

// ==================== MAIN ====================

int main() {
    setlocale(LC_ALL,"Ukrainian");
    Node* L1 = nullptr, * L2 = nullptr;

    cout << "=== L1 ===\n";
    int n1 = inputInt("Ê-ñòü åëåìåíò³â: ");
    createList(L1, n1);

    cout << "\n=== L2 ===\n";
    int n2 = inputInt("Ê-ñòü åëåìåíò³â: ");
    createList(L2, n2);

    cout << "\nL1:\n";
    printList(L1);

    cout << "\nL2:\n";
    printList(L2);

    if (isSubsetIter(L1, L2))
        cout << "\nL1 ? L2\n";
    else
        cout << "\nL1 ÍÅ º ï³äìíîæèíîþ L2\n";

    destroyList(L1);
    destroyList(L2);

    return 0;
}