#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <cstring>

class STUDENT {
public:
    char fullName[50];   // только фамилия (без инициалов)
    int groupNumber;
    int grades[5];

    STUDENT();
    STUDENT(const char* name, int group, int* marks);
    STUDENT(const STUDENT& other);
    ~STUDENT();

    STUDENT& operator=(const STUDENT& other);

    double averageGrade() const;
    int hashKey() const;   // по фамилии

    friend std::ostream& operator<<(std::ostream& os, const STUDENT& s);
    friend std::istream& operator>>(std::istream& is, STUDENT& s);
};

#endif