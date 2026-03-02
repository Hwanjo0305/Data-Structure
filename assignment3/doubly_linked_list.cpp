/* Write your code here */
#include "doubly_linked_list.h"
#include "container_exception.h"

DoublyLinkedList::DoublyLinkedList() {
    this->header = new Node();
    this->trailer = new Node();
    header->next = trailer;
    trailer->prev = header;
    header->prev = nullptr;
    trailer->next = nullptr;
}

bool DoublyLinkedList::empty() const {
    if(header->next == trailer)
        return true;
    else
        return false;
}

const std::string& DoublyLinkedList::front() const {
    if(empty()) {
        throw ContainerEmpty("The list is empty");
    } else 
        return header->next->ele;
}

const std::string& DoublyLinkedList::back() const {
    if(empty()) {
        throw ContainerEmpty("The list is empty");
    } else
        return trailer->prev->ele;
}

void DoublyLinkedList::add_front(const std::string& e) {
    Node* new_node = new Node();
    new_node->ele = e;
    new_node->prev = header;
    new_node->next = header->next;
    header->next->prev = new_node;
    header->next = new_node;
}

void DoublyLinkedList::add_back(const std::string& e) {
    Node* new_node = new Node();
    new_node->ele = e;
    new_node->next = trailer;
    new_node->prev = trailer->prev;
    trailer->prev->next = new_node;
    trailer->prev = new_node;
}

void DoublyLinkedList::remove_front() {
    if(empty()) {
        throw ContainerEmpty("The list is empty"); 
    } else {
        Node* old_front = header->next;
        header->next = old_front->next;
        old_front->next->prev = header;
        delete old_front;
    }
}

void DoublyLinkedList::remove_back() {
    if(empty()) {
        throw ContainerEmpty("The list is empty");
    } else {
        Node* old_back = trailer->prev;
        trailer->prev = old_back->prev;
        old_back->prev->next = trailer;
        delete old_back;
    }
}

int DoublyLinkedList::size() const {
    int size = 0;
    Node* index = header->next;
    while(index != trailer) {
        size++;
        index = index->next;
    }
    return size;
}

DoublyLinkedList::~DoublyLinkedList() {
    while(!empty()) {
        remove_front();
    }
    delete header;
    delete trailer;
}