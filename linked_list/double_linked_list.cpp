#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *next;
    Node *prev;

    Node(int x) {
        val = x;
        next = NULL;
        prev = NULL;
    }
};


class LinkedList {
private:
    Node *head;
    Node *tail;
public:
    LinkedList() {
        head = NULL;
        tail = NULL;
    }

    ~LinkedList() {
        while (head != NULL) {
            Node* temp = head->next;
            delete head;
            head = temp;
        }
    }

    void print() {
        for (Node *temp = head; temp != NULL; temp = temp->next) {
            cout << temp->val << " ";
        }

        cout << endl;
    }

    void insert_end(int x) {
        Node *new_node = new Node(x);
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
    }

    void insert_front(int x) {
        Node *new_node = new Node(x);
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
    }

    void delete_end() {
        if (head == NULL) {
            return;
        }

        Node *temp = tail->prev;
        delete tail;
        tail = temp;

        if (temp == NULL) {
            head = NULL;
        } else {
            tail->next = NULL;
        }
    }

    void delete_front() {
        if (head == NULL) {
            return;
        }
        Node *temp = head->next;
        delete head;
        head = temp;

        if (head == NULL) {
            tail = NULL;
        } else {
            head->prev = NULL;
        }
    }

};

int main() {

    LinkedList ll;
    ll.print();
    ll.insert_end(10);
    ll.insert_end(20);
    ll.insert_end(30);
    ll.print();
    ll.insert_front(-10);
    ll.insert_front(-20);
    ll.insert_front(-30);
    ll.print();
    ll.insert_end(10);
    ll.print();
    ll.delete_end();
    ll.print();
    ll.insert_front(10);
    ll.print();
    ll.delete_front();
    ll.print();
    ll.insert_front(20);
    ll.print();
    return 0;
}