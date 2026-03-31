#include <iostream>
#include <cstdio>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct LinkedList {
    Node* head;
    int size;

    LinkedList() : head(nullptr), size(0) {}

    void initialize() {
        int n;
        scanf("%d", &n);
        int *a = new int[n];
        for(int i = 0; i < n; i++) scanf("%d", &a[i]);

        // Build linked list
        if (n > 0) {
            head = new Node(a[0]);
            Node* curr = head;
            for (int i = 1; i < n; i++) {
                curr->next = new Node(a[i]);
                curr = curr->next;
            }
            size = n;
        }

        delete[] a;
    }

    // Insert value x after position i (1-indexed)
    void insert(int i, int x) {
        if (i == 0) {
            // Insert at beginning
            Node* newNode = new Node(x);
            newNode->next = head;
            head = newNode;
        } else {
            // Find the i-th node
            Node* curr = head;
            for (int j = 1; j < i && curr != nullptr; j++) {
                curr = curr->next;
            }
            if (curr != nullptr) {
                Node* newNode = new Node(x);
                newNode->next = curr->next;
                curr->next = newNode;
            }
        }
        size++;
    }

    // Delete element at position i (1-indexed)
    void erase(int i) {
        if (i == 1) {
            // Delete first node
            if (head != nullptr) {
                Node* temp = head;
                head = head->next;
                delete temp;
                size--;
            }
        } else {
            // Find the (i-1)-th node
            Node* curr = head;
            for (int j = 1; j < i - 1 && curr != nullptr; j++) {
                curr = curr->next;
            }
            if (curr != nullptr && curr->next != nullptr) {
                Node* temp = curr->next;
                curr->next = temp->next;
                delete temp;
                size--;
            }
        }
    }

    // Swap odd-even positions (1-indexed): 1↔2, 3↔4, 5↔6, ...
    // Must use O(1) extra space
    void swap() {
        if (head == nullptr || head->next == nullptr) return;

        Node* prev = nullptr;
        Node* curr = head;
        head = head->next; // New head will be the second node

        while (curr != nullptr && curr->next != nullptr) {
            Node* first = curr;
            Node* second = curr->next;
            Node* nextPair = second->next;

            // Swap the pair
            second->next = first;
            first->next = nextPair;

            // Connect previous pair to current pair
            if (prev != nullptr) {
                prev->next = second;
            }

            prev = first;
            curr = nextPair;
        }
    }

    // Move first i elements backwards by x positions
    // Example: a1->a2->a3->a4->a5, move first 2 by 2 positions: a3->a4->a1->a2->a5
    // Must use O(1) extra space
    void moveback(int i, int x) {
        if (i == 0 || x == 0 || head == nullptr) return;

        // Find the i-th node and (i+x)-th node
        Node* lastOfFirst = head;
        for (int j = 1; j < i && lastOfFirst != nullptr; j++) {
            lastOfFirst = lastOfFirst->next;
        }

        if (lastOfFirst == nullptr) return;

        Node* beforeTarget = lastOfFirst;
        for (int j = 0; j < x && beforeTarget != nullptr; j++) {
            beforeTarget = beforeTarget->next;
        }

        if (beforeTarget == nullptr) return;

        // Now perform the move
        Node* firstSegment = head;
        Node* secondSegmentStart = lastOfFirst->next;
        Node* afterTarget = beforeTarget->next;

        // Reconnect
        head = secondSegmentStart;
        beforeTarget->next = firstSegment;
        lastOfFirst->next = afterTarget;
    }

    // Query element at position i (1-indexed)
    int query(int i) {
        Node* curr = head;
        for (int j = 1; j < i && curr != nullptr; j++) {
            curr = curr->next;
        }
        if (curr != nullptr) {
            return curr->data;
        }
        return -1; // Should not happen with valid input
    }

    // Print all elements
    void printAll() {
        Node* curr = head;
        bool first = true;
        while (curr != nullptr) {
            if (!first) printf(" ");
            printf("%d", curr->data);
            first = false;
            curr = curr->next;
        }
        printf("\n");
    }

    // Clean up all dynamically allocated memory
    void ClearMemory() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = nullptr;
        size = 0;
    }
};

int main() {
    LinkedList List;
    int m, op, i, x;
    List.initialize();
    scanf("%d", &m);
    while(m--) {
        scanf("%d", &op);
        if(op == 1) {
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        }
        else if(op == 2) {
            scanf("%d", &i);
            List.erase(i);
        }
        else if(op == 3) {
            List.swap();
        }
        else if(op == 4) {
            scanf("%d%d",&i, &x);
            List.moveback(i, x);
        }
        else if(op == 5) {
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        }
        else if(op == 6) {
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
