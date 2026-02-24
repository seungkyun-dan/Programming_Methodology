#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int data) : data(data), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() {
        clear();
    }

    // Clear all nodes
    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

    // Read element at index
    int read(int index) {
        Node* current = head;
        int count = 0;
        while (current != nullptr) {
            if (count == index) {
                return current->data;
            }
            count++;
            current = current->next;
        }
        throw std::out_of_range("Index out of range");
    }

    // Write (update) element at index
    void write(int index, int data) {
        Node* current = head;
        int count = 0;
        while (current != nullptr) {
            if (count == index) {
                current->data = data;
                return;
            }
            count++;
            current = current->next;
        }
        throw std::out_of_range("Index out of range");
    }

    // Add to the end of the list
    void add(int data) {
        Node* newNode = new Node(data);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    // Add to the beginning of the list
    void push_front(int data) {
        Node* newNode = new Node(data);
        newNode->next = head;
        head = newNode;
    }

    // Search for an element
    bool search(int data) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == data) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Insert at a specific index
    void insert(int index, int data) {
        if (index == 0) {
            push_front(data);
            return;
        }

        Node* current = head;
        int count = 0;
        while (current != nullptr) {
            if (count == index - 1) {
                Node* newNode = new Node(data);
                newNode->next = current->next;
                current->next = newNode;
                return;
            }
            count++;
            current = current->next;
        }
        throw std::out_of_range("Index out of range");
    }

    // Remove by value
    void remove(int data) {
        Node* current = head;
        Node* prev = nullptr;
        while (current != nullptr) {
            if (current->data == data) {
                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    // Print the list
    void print() const {
        Node* temp = head;
        while (temp != nullptr) {
            std::cout << temp->data << " ";
            temp = temp->next;
        }
        std::cout << std::endl;
    }
};

int main() {
    LinkedList list;
    list.add(10);
    list.add(20);
    list.add(30);
    list.insert(1, 15);  // Insert 15 after 10
    list.print();  // Outputs: 10 15 20 30

    list.remove(20);
    list.print();  // Outputs: 10 15 30

    std::cout << "Search for 15: " << (list.search(15) ? "Found" : "Not Found") << std::endl;
    std::cout << "Read at index 1: " << list.read(1) << std::endl;

    list.write(1, 25);
    list.print();  // Outputs: 10 25 30

    return 0;
}