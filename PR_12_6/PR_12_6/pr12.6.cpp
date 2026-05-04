#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

struct Element {
    int data;
    Element* next;
};

void enqueue(Element*& head, Element*& tail, int value) {
    Element* newNode = new Element;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

void splitIntoQueues(int arr[], int size,
    Element*& h1, Element*& t1,
    Element*& h2, Element*& t2) {
    for (int i = 0; i < size; i++) {

        if ((i + 1) % 2 != 0) {
            enqueue(h1, t1, arr[i]);
        }
        else {
            enqueue(h2, t2, arr[i]);
        }
    }
}

void printQueue(Element* head) {
    if (head == nullptr) {
        cout << "Черга порожня." << endl;
        return;
    }
    Element* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

void printQueuePointers(Element* head, Element* tail, string queueName) {
    cout << "Черга [" << queueName << "]:" << endl;
    cout << "  Вказівник на початок (head): " << head << endl;
    cout << "  Вказівник на кінець (tail):  " << tail << endl;
}

void clearQueue(Element*& head, Element*& tail) {
    while (head != nullptr) {
        Element* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int numbers[10] = { 10, 21, 32, 43, 54, 65, 76, 87, 98, 109 };

    Element* headOdd = nullptr;
    Element* tailOdd = nullptr;

    Element* headEven = nullptr;
    Element* tailEven = nullptr;

    splitIntoQueues(numbers, 10, headOdd, tailOdd, headEven, tailEven);

    cout << "--- Результати формування черг ---" << endl;

    cout << "\nЕлементи першої черги (непарні позиції): ";
    printQueue(headOdd);
    printQueuePointers(headOdd, tailOdd, "Odd Positions");

    cout << "\nЕлементи другої черги (парні позиції): ";
    printQueue(headEven);
    printQueuePointers(headEven, tailEven, "Even Positions");

    clearQueue(headOdd, tailOdd);
    clearQueue(headEven, tailEven);

    return 0;
}