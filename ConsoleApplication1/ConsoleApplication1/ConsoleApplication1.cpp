#include <iostream>
using namespace std;


template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;
    Node(T value, Node<T>* p = nullptr, Node<T>* n = nullptr)
        : data(value), prev(p), next(n) {
    }
};


template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}
    ~DoublyLinkedList() { DeleteAll(); }

    
    void AddToHead(T value) {
        Node<T>* newNode = new Node<T>(value, nullptr, head);
        if (head) head->prev = newNode;
        else tail = newNode;
        head = newNode;
    }

    
    void AddToTail(T value) {
        Node<T>* newNode = new Node<T>(value, tail, nullptr);
        if (tail) tail->next = newNode;
        else head = newNode;
        tail = newNode;
    }

    
    void DeleteFromHead() {
        if (!head) return;
        Node<T>* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
    }

    void DeleteFromTail() {
        if (!tail) return;
        Node<T>* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
    }

   
    void DeleteAll() {
        while (head) DeleteFromHead();
    }

   
    void Show() const {
        Node<T>* current = head;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    
    void InsertAt(int pos, T value) {
        if (pos < 0) return;
        if (pos == 0) { AddToHead(value); return; }

        Node<T>* current = head;
        int index = 0;
        while (current && index < pos) { current = current->next; index++; }

        if (!current) { AddToTail(value); return; }

        Node<T>* newNode = new Node<T>(value, current->prev, current);
        current->prev->next = newNode;
        current->prev = newNode;
    }

    
    void DeleteAt(int pos) {
        if (pos < 0 || !head) return;
        Node<T>* current = head;
        int index = 0;
        while (current && index < pos) { current = current->next; index++; }
        if (!current) return;

        if (current->prev) current->prev->next = current->next;
        else head = current->next;

        if (current->next) current->next->prev = current->prev;
        else tail = current->prev;

        delete current;
    }

    
    int Find(T value) {
        Node<T>* current = head;
        int index = 0;
        while (current) {
            if (current->data == value) return index;
            current = current->next;
            index++;
        }
        return -1;
    }

    
    int FindAndReplace(T oldValue, T newValue) {
        Node<T>* current = head;
        int count = 0;
        while (current) {
            if (current->data == oldValue) { current->data = newValue; count++; }
            current = current->next;
        }
        return (count > 0) ? count : -1;
    }

    
    void Reverse() {
        Node<T>* current = head;
        Node<T>* temp = nullptr;

        while (current) {
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev;
        }

        if (temp) head = temp->prev;
    }
};


int main() {
    DoublyLinkedList<int> list;

    list.AddToHead(10);
    list.AddToHead(20);
    list.AddToTail(5);
    cout << "Список після додавання: ";
    list.Show();

    list.InsertAt(1, 15);
    cout << "Після вставки 15 на позицію 1: ";
    list.Show();

    list.DeleteAt(2);
    cout << "Після видалення елемента на позиції 2: ";
    list.Show(); 

    cout << "Позиція елемента 15: " << list.Find(15) << endl; 

    list.FindAndReplace(15, 100);
    cout << "Після заміни 15 на 100: ";
    list.Show(); 

    list.Reverse();
    cout << "Перевернутий список: ";
    list.Show(); 

    list.DeleteAll();
    cout << "Після видалення всіх елементів: ";
    list.Show(); 
}