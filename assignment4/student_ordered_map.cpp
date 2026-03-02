/* add whatever you want*/
#include "student_ordered_map.h"

int tossing_coin() {
    int headsCount = 0;
    while (true) {
        double randValue = static_cast<double>(std::rand()) / RAND_MAX; // random value
        if (randValue < 0.5) { // head
            headsCount++;
        } else { // tail
            break;
        }
    }
    return headsCount;
}

StudentOrderedMap::StudentOrderedMap() {
    s0_min = new Node{0, -1, nullptr, nullptr, nullptr, nullptr}; // sentinal nodes
    s0_max = new Node{0, 101, nullptr, nullptr, nullptr, nullptr};
    s0_min->next = s0_max;
    s0_max->prev = s0_min;
}

void StudentOrderedMap::add_student(int student_id, int score) {
    int i = tossing_coin();

    while (i >= height) { 
        Node* new_min = new Node{0, -1, nullptr, nullptr, s0_min, nullptr}; // set each new nodes' below node as sentinal nodes
        Node* new_max = new Node{0, 101, nullptr, nullptr, s0_max, nullptr};
        new_min->next = new_max;
        new_max->prev = new_min;
        s0_min->above = new_min;
        s0_max->above = new_max;
        s0_min = new_min;
        s0_max = new_max;
        height++;
    }

    Node* current = s0_min;
    while (current->below != nullptr) {
        current = current->below;
    }
    Node* level_node = current;

    Node* below_node = nullptr;

    for (int level = 0; level <= i; level++) {
        if (current == nullptr) break;
        while (current->next != nullptr &&
               (current->next->score < score || 
               (current->next->score == score && current->next->student_id < student_id))) {
            current = current->next;
        }

        Node* new_node = new Node{student_id, score, current, current->next, below_node, nullptr};
        if (current->next != nullptr) {
            current->next->prev = new_node;
        }
        current->next = new_node;

        if (below_node != nullptr) {
            below_node->above = new_node;
        }
        below_node = new_node;

        current = level_node->above;
        level_node = current;
    }
}



int StudentOrderedMap::get_student(int score) const {
    Node* cursor = s0_min;
    while(cursor->below != nullptr) {
        cursor = cursor->below;
    }

    while(cursor->next != nullptr) {
        if(cursor->score == score) {
            return cursor->student_id;
        }
        cursor = cursor->next;
    }
    throw std::runtime_error("There is no such student!");
}



void StudentOrderedMap::update_score(int student_id, int new_score) {
    int count;
    bool found = false;
    Node* lat = s0_min;
    Node* hor = lat;
    Node* target;
    while(lat != nullptr && found != true) {
        while(hor->next != nullptr) {
            if(hor->student_id == student_id) {
                target = hor;
                found = true;
            }
            hor = hor->next;
        }
        lat = lat->below;
        hor = lat;
    }
    if(found) {
        while(target != nullptr) {
            count++;
            target = target->below;
        }
        remove_student(student_id);
        Node* current = s0_min;
        while (current->below != nullptr) {
            current = current->below;
        }

        Node* level_node = current;
        Node* below_node = nullptr;
        for(int j = 0; j < count; j++) {
            if (current == nullptr) break;
            while (current->next != nullptr &&
                (current->next->score < new_score || 
                (current->next->score == new_score && current->next->student_id < student_id))) {
                current = current->next;
            }

            Node* new_node = new Node{student_id, new_score, current, current->next, below_node, nullptr};
            if (current->next != nullptr) {
                current->next->prev = new_node;
            }
            current->next = new_node;

            if (below_node != nullptr) {
                below_node->above = new_node;
            }
            below_node = new_node;

            current = level_node->above;
            level_node = current;
        }
    } else {
        throw std::runtime_error("There is no such student!");
    }
}

void StudentOrderedMap::remove_student(int student_id) {
    bool found = false;
    Node* lat = s0_min;
    Node* hor = lat;
    Node* target;
    while(lat != nullptr && found != true) {
        while(hor->next != nullptr) {
            if(hor->student_id == student_id) {
                target = hor;
                found = true;
            }
            hor = hor->next;
        }
        lat = lat->below;
        hor = lat;
    }
    if(found) {
        while(target != nullptr) {
            Node* temp;
            target->prev->next = target->next;
            target->next->prev = target->prev;
            temp = target;
            target = target->below;
            delete temp;
        }
    } else {
        throw std::runtime_error("There is no such student!");
    }
}

StudentOrderedMap::~StudentOrderedMap() {
    Node* level_cursor = s0_min;
    while (level_cursor->above != nullptr) {
        level_cursor = level_cursor->above;
    }

    while (level_cursor != nullptr) {
        Node* node_cursor = level_cursor;
        Node* next_level = level_cursor->below;

        while (node_cursor != nullptr) {
            Node* next_node = node_cursor->next;
            delete node_cursor;
            node_cursor = next_node;
        }

        level_cursor = next_level;
    }

    s0_min = nullptr;
    s0_max = nullptr;
    height = 0;
}

void StudentOrderedMap::print_all_levels() const { // for debugging
    Node* level_cursor = s0_min;

    while (level_cursor->above != nullptr) {
        level_cursor = level_cursor->above;
    }

    int level = height;
    while (level_cursor != nullptr) {
        std::cout << "Level " << level << ": ";
        Node* node_cursor = level_cursor;

        while (node_cursor != nullptr) {
            std::cout << "[" << node_cursor->student_id << ", " << node_cursor->score << "]";
            if (node_cursor->next != nullptr) {
                std::cout << " -> ";
            }
            node_cursor = node_cursor->next;
        }

        std::cout << std::endl;
        level_cursor = level_cursor->below;
        level--;
    }
}
