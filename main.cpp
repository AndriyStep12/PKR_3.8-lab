#include <iostream>
#include <fstream>

using namespace std;

struct Node {
    double data;
    Node* prev;
    Node* next;
};

Node* createNode(double value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

void pushBack(Node*& head, Node*& tail, double value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

bool readDequeFromFile(const string& filename, Node*& head, Node*& tail) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    double value;
    while (file >> value) {
        pushBack(head, tail, value);
    }

    file.close();
    return true;
}

int countElements(Node* head) {
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

void printDeque(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

double calculateEvenExpression(Node* head, Node* tail, int n) {
    double result = 0;
    Node* left = head;
    Node* right = tail;

    for (int i = 0; i < n / 2; ++i) {
        result += (left->data - right->data);
        left = left->next;
        right = right->prev;
    }
    return result;
}

double calculateOddSum(Node* head) {
    double sum = 0;
    Node* current = head;
    while (current != nullptr) {
        sum += current->data;
        current = current->next;
    }
    return sum;
}

void clearDeque(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
}

int main() {

    Node* head = nullptr;
    Node* tail = nullptr;

    string filename = "input.txt";

    if (!readDequeFromFile(filename, head, tail)) {
        cerr << "Error: Could not open the file " << filename << endl;
        cerr << "Please create an input.txt file in the program directory and add numbers to it." << endl;
        return 1;
    }

    if (head == nullptr) {
        cout << "The deque is empty (the file contains no data)." << endl;
        return 0;
    }

    int n = countElements(head);
    cout << "Number of elements in the deque: " << n << endl;

    cout << "Deque elements: ";
    printDeque(head);

    if (n % 2 == 0) {
        double result = calculateEvenExpression(head, tail, n);
        cout << "The number of elements is even." << endl;
        cout << "Result of the expression (x1 - xn) + ... : " << result << endl;
    }
    else {
        double sum = calculateOddSum(head);
        cout << "The number of elements is odd." << endl;
        cout << "Sum of all elements: " << sum << endl;
    }

    clearDeque(head, tail);

    return 0;
}