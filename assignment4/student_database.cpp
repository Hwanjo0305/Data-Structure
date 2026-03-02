/* add whatever you want*/
#include "student_database.h"

void StudentDatabase::add_student(int student_id, int score) {
    map.add_student(student_id,score);
    orderedmap.add_student(student_id,score);
}

int StudentDatabase::get_score(int student_id) const {
    return map.get_score(student_id);
}

int StudentDatabase::get_student(int score) const {
    return orderedmap.get_student(score);
}

void StudentDatabase::update_score(int student_id, int score) {
    map.update_score(student_id,score);
    orderedmap.update_score(student_id,score);
}

void StudentDatabase::remove_student(int student_id) {
    map.remove_student(student_id);
    orderedmap.remove_student(student_id);
}

int** StudentDatabase::get_top_k_students(int k) {
    int total_students = 0;
    StudentOrderedMap::Node* cursor = orderedmap.s0_max;
    while (cursor->below != nullptr) {
        cursor = cursor->below;
    }

    StudentOrderedMap::Node* temp_cursor = cursor->prev;

    while (temp_cursor->prev != nullptr) {
        total_students++;
        temp_cursor = temp_cursor->prev;
    }

    int** students = new int*[total_students];
    for (int i = 0; i < total_students; i++) {
        students[i] = new int[2];
    }

    temp_cursor = cursor->prev;
    for (int i = 0; i < total_students; i++) {
        students[i][0] = temp_cursor->student_id;
        students[i][1] = temp_cursor->score;
        temp_cursor = temp_cursor->prev;
    }

    // order by bubble sort
    for (int i = 0; i < total_students - 1; i++) {
        for (int j = 0; j < total_students - i - 1; j++) {
            if (students[j][1] < students[j + 1][1] ||
                (students[j][1] == students[j + 1][1] && students[j][0] > students[j + 1][0])) {
                // Swap
                int temp_id = students[j][0];
                int temp_score = students[j][1];
                students[j][0] = students[j + 1][0];
                students[j][1] = students[j + 1][1];
                students[j + 1][0] = temp_id;
                students[j + 1][1] = temp_score;
            }
        }
    }
    
    int** array = new int*[k];
    for (int i = 0; i < k; i++) {
        array[i] = new int[2];
        if (i < total_students) {
            array[i][0] = students[i][0];
            array[i][1] = students[i][1];
        } else {
            array[i][0] = -1;
            array[i][1] = -1;
        }
    }

    for (int i = 0; i < total_students; i++) {
        delete[] students[i];
    }
    delete[] students;

    return array;
}

int StudentDatabase::get_rank(int score) const {
    int total_students = 0;
    int n = 0;
    bool found = false;

    StudentOrderedMap::Node* cursor = orderedmap.s0_max;
    while (cursor->below != nullptr) {
        cursor = cursor->below;
    }

    StudentOrderedMap::Node* temp_cursor = cursor->prev;

    while (temp_cursor->prev != nullptr) {
        total_students++;
        temp_cursor = temp_cursor->prev;
    }

    int* scores = new int[total_students];
    int* rank = new int[total_students];
    temp_cursor = cursor->prev;
    for (int i = 0; i < total_students; i++) {
        scores[i] = temp_cursor->score;
        temp_cursor = temp_cursor->prev;
    }

    for (int j = 0; j < total_students; j++) {
        if(scores[j]==score) {
            found = true;
            n = j;
            break;
        } 
    }

    if(found) {
        rank[0] = 1;
        for (int j = 1; j < total_students; j++) {
            if(scores[j-1]==scores[j]) {
                rank[j] = rank[j-1];
            } else {
                rank[j] = rank[j-1] + 1;
            }
        }
        int result = rank[n];
        delete[] scores;
        delete[] rank;
        return result;
    } else {
        delete[] scores;
        delete[] rank;
        throw std::runtime_error("There is no such score!");
    }
    
}