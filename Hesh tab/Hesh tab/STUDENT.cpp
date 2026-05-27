#include "STUDENT.h"

STUDENT::STUDENT() {
    fullName[0] = '\0';
    groupNumber = 0;
    for (int i = 0; i < 5; ++i) grades[i] = 0;
}

STUDENT::STUDENT(const char* name, int group, int* marks) {
    strcpy_s(fullName, 50, name);
    groupNumber = group;
    for (int i = 0; i < 5; ++i) grades[i] = marks[i];
}

STUDENT::STUDENT(const STUDENT& other) {
    strcpy_s(fullName, 50, other.fullName);
    groupNumber = other.groupNumber;
    for (int i = 0; i < 5; ++i) grades[i] = other.grades[i];
}

STUDENT::~STUDENT() {}

STUDENT& STUDENT::operator=(const STUDENT& other) {
    if (this != &other) {
        strcpy_s(fullName, 50, other.fullName);
        groupNumber = other.groupNumber;
        for (int i = 0; i < 5; ++i) grades[i] = other.grades[i];
    }
    return *this;
}

double STUDENT::averageGrade() const {
    double sum = 0;
    for (int i = 0; i < 5; ++i) sum += grades[i];
    return sum / 5.0;
}

// Вычисляем ключ как среднее арифметическое ASCII-кодов только фамилии
int STUDENT::hashKey() const {
    int sum = 0;
    int len = strlen(fullName);
    if (len == 0) return 0;
    for (int i = 0; i < len; ++i) {
        sum += static_cast<int>(fullName[i]);
    }
    return sum / len;   // целая часть среднего
}

std::ostream& operator<<(std::ostream& os, const STUDENT& s) {
    os << s.fullName << " " << s.groupNumber;
    for (int i = 0; i < 5; ++i) os << " " << s.grades[i];
    return os;
}

std::istream& operator>>(std::istream& is, STUDENT& s) {
    is >> s.fullName >> s.groupNumber;
    for (int i = 0; i < 5; ++i) is >> s.grades[i];
    return is;
}