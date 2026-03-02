#include "student_map.h"
#include <stdexcept>
/* add whatever you want*/

StudentMap::StudentMap() {
    table = new Node*[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i] = nullptr; // reset all table[i] with nullptr
    }
}

void StudentMap::add_student(int student_id, int score){
    int index = student_id % TABLE_SIZE;
    Node* new_node = new Node{student_id, score, nullptr};
    if (table[index] == nullptr) {
        table[index] = new_node;
    } else {
        Node* current = table[index];
        while (current->next != nullptr) {
            current = current->next; // move current to the end
        }
        current->next = new_node; // set the next of the current node to the new_node
    }
}

void StudentMap::update_score(int student_id, int new_score) {
    int index = student_id % TABLE_SIZE;
    Node* current = table[index];
    while (current != nullptr) {
        if (current->student_id == student_id) {
            current->score = new_score;
            return;
        }
        current = current->next;
    }
    throw std::runtime_error("There is no such student!"); // updating non-existing student
}

int StudentMap::get_score(int student_id) const {
    int index = student_id % TABLE_SIZE;
    Node* current = table[index];
    while (current != nullptr) {
        if (current->student_id == student_id) {
            return current->score;
        }
        current = current->next;
    }
    throw std::runtime_error("There is no such student!"); // getting non-existing student

}

void StudentMap::remove_student(int student_id) {
    int index = student_id % TABLE_SIZE;
    Node* current = table[index];
    Node* prev = nullptr;
    while (current != nullptr) {
        if (current->student_id == student_id) {
            if (prev == nullptr) {
                table[index] = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
    throw std::runtime_error("There is no such student!"); // removing non-existing student
}

StudentMap::~StudentMap() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        Node* current = table[i];
        while (current != nullptr) { // delete until current node is nullptr
            Node* next = current->next; 
            delete current;
            current = next;
        }
    }
    delete[] table;
}