#include <cstdlib>
#include <iostream>
#ifndef STUDENT_ORDERED_MAP_H
#define STUDENT_ORDERED_MAP_H

class StudentOrderedMap { // do not change this line
public:
    struct Node { // do not change this line
        int student_id; // do not change this line
        int score; // do not change this line
        Node* prev = nullptr;
        Node* next = nullptr;
        Node* below = nullptr;
        Node* above = nullptr;
        /* add whatever you want */
    };
    int height = 0;
    Node* s0_min;
    Node* s0_max;


    StudentOrderedMap()
    ;

    void add_student(int student_id, int score)  // do not change this line
    ;

    void update_score(int student_id, int new_score) // do not change this line
    ;

    int get_student(int score) const // do not change this line
    ;

    void remove_student(int student_id) // do not change this line
    ;

    ~StudentOrderedMap()
    ;

    void print_all_levels() const;
    /* add whatever you want*/
};

int tossing_coin();

#endif