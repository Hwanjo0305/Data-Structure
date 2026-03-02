#include "doubly_linked_list.h"
#include "stack.h"
#include "deque.h"
#include "container_exception.h"
#include <iostream>

int main() {
    try {
        
        // DoublyLinkedList Tests
        DoublyLinkedList dll;
        dll.add_front("First");
        dll.add_back("Second");
        dll.add_back("Third");
        std::cout << "Front: " << dll.front() << "\n"; // Output: First
        std::cout << "Back: " << dll.back() << "\n";  // Output: Second
        std::cout << "Size: "  << dll.size() << "\n";
        dll.remove_front();
        dll.remove_back();
        dll.remove_back();
        //dll.remove_back();

        // Stack Tests
        Stack stack(5);
        stack.push("One");
        std::cout << "Top: " << stack.top() << "\n";
        stack.push("Two");
        std::cout << "Top: " << stack.top() << "\n";
        stack.push("Three");
        std::cout << "Top: " << stack.top() << "\n";
        stack.push("Four");
        std::cout << "Top: " << stack.top() << "\n";
        stack.push("Five");
        //stack.push("Two");
        std::cout << "Size: " << stack.size() << "\n";
        std::cout << "Top: " << stack.top() << "\n"; // Output: Two
        stack.pop();
        std::cout << "Size: " << stack.size() << "\n";
        std::cout << "Top: " << stack.top() << "\n"; // Output: One

        // Deque Tests
        Deque deque;
        std::cout << deque.empty() << "\n";
        std::cout << "Size: " << deque.size() << "\n";
        deque.push_front("One");
        deque.push_back("Two");
        deque.push_back("Three");
        deque.push_back("Four");
        deque.push_back("Five");
        //std::cout << "Front: " << deque.front() << "\n"; // Output: One
        //std::cout << "Back: " << deque.back() << "\n";  // Output: Two
        //std::cout << "Size: " << deque.size() << "\n";
        //std::cout << "Front: " << deque.front() << "\n";
        //std::cout << "Size: " << deque.size() << "\n";
        //deque.pop_back();
        //std::cout << "Size: " << deque.size() << "\n";
        //std::cout << deque.empty() << "\n";
        // Deque Reverse
        deque.reverse();
        std::cout << "Front after reverse: " << deque.front() << "\n"; // Output: Two
        std::cout << "Back after reverse: " << deque.back() << "\n";
        //deque.pop_front();
        //deque.pop_front();
        //deque.pop_front(); // This throws an error


    } catch (const ContainerException& e) { // Exception Handling
        std::cerr << e.what() << std::endl;
    }
}