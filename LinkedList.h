#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include <iostream>

// Templated node that stores a pointer of type T and the link to the next node.
template <typename T>
struct Node {
    T data;
    Node<T>* next;

    Node(T item) : data(item), next(nullptr) {}
};

// Templated circular linked list that stores items of type T.
// Used to manage a playlist of Media* objects.
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;  // Used for playCurrent() and playNext()

public:
    // Constructor; Initializes an empty list
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}

    // Destructor: Walk the circular list once and delete all nodes and stored data
    ~LinkedList() {
        if (!head) return;

        Node<T>* temp = head;

        // Traverses list once around
        do {
            Node<T>* nextNode = temp->next;
            delete temp->data;   // delete stored media (Song*, Podcast*)
            delete temp;         // delete the node
            temp = nextNode;
        } while (temp != head);

        head = tail = current = nullptr;
        std::cout << "[All playlist items deleted]\n";
    }

    // Inserts a new item at the end of the list and maintains circular structure
    void insert(T item) {
        Node<T>* newNode = new Node<T>(item);

        // Case 1: List is empty
        if (!head) {
            head = tail = newNode;
            newNode->next = newNode;  // Points back to itself
            current = head;
            return;
        }

        // Case 2: List not empty, adds node after tail
        tail->next = newNode;
        newNode->next = head;
        tail = newNode;
    }

    // Displays all items in the list once around the circle
    void displayList() const {
        if (!head) {
            std::cout << "[Playlist is empty]\n";
            return;
        }

        std::cout << "--- Playlist ---\n";

        Node<T>* temp = head;
        int index = 1;

        do {
            std::cout << index++ << ". " << temp->data->toString() << "\n";
            temp = temp->next;
        } while (temp != head);

        std::cout << "----------------\n";
    }

    // Plays the current item in the list
    void playCurrent() const {
        if (!current) {
            std::cout << "[Playlist is empty]\n";
            return;
        }
        current->data->play();
    }

    // Moves to the next item and plays
    void playNext() {
        if (!current) return;
        current = current->next;
        current->data->play();
    }
};

#endif