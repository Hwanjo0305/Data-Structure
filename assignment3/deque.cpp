/* Write your code here */
#include "deque.h"
#include "stack.h"
#include <iostream>

bool Deque::empty() const {
    if(this->list.empty())
        return true;
    else 
        return false;
}

int Deque::size() const {
    return this->list.size();
}

const std::string& Deque::front() const {
    return this->list.front();
}

const std::string& Deque::back() const {
    return this->list.back();
}

void Deque::push_front(const std::string& e) {
    this->list.add_front(e);
}

void Deque::push_back(const std::string& e) {
    this->list.add_back(e);
}

void Deque::pop_front() {
    this->list.remove_front();
}

void Deque::pop_back() {
    this->list.remove_back();
}

void Deque::reverse() {
    Stack s(size());
    int n = size();
    for(int i = 0; i < n; i++) {
        s.push(front());
        pop_front();
    }
    if(empty()) {
        for(int j = 0; j < n; j++) {
            push_back(s.top());
            s.pop();
        }
    }
}