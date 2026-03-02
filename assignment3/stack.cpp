/* Write your code here */
#include "stack.h"
#include "container_exception.h"

Stack::Stack(int size) {
    this->capacity = size;
    this->top_index = 0; 
    this->data = new std::string[size];
}

bool Stack::empty() const {
    if(this->top_index == 0) {
        return true;
    } else
        return false;
}

const std::string& Stack::top() const {
    return this->data[top_index-1];
}

void Stack::push(const std::string& e) {
    if(capacity <= top_index) {
        throw ContainerOverflow("The Stack is full!");
    } else {
        this->data[top_index] = e;
        this->top_index++;
    }
}

void Stack::pop() {
    if(empty()) {
        throw ContainerEmpty("The Stack is empty!");
    } else {
        this->top_index--;
        this->data[top_index] = "\0";
    }
}

int Stack::size() const {
    return top_index;
}

Stack::~Stack() {
    this->capacity = 0;
    this->top_index = 0;
    delete[] data;
}