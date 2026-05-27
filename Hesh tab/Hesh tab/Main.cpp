#include <iostream>
#include <fstream>
#include <cstring>
#include "STUDENT.h"

using namespace std;

const int TABLE_SIZE = 11;
const int RECORDS_COUNT = 10;

int hashFunc(int key) {
    return key % TABLE_SIZE;
}

void buildHashTable(STUDENT students[], int hashTable[][2]) {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        hashTable[i][0] = -1;
        hashTable[i][1] = -1;
    }

    for (int idx = 0; idx < RECORDS_COUNT; ++idx) {
        int key = students[idx].hashKey();
        int i1 = 0;
        int pos;
        do {
            pos = (hashFunc(key) + i1 * i1) % TABLE_SIZE;
            i1++;
        } while (hashTable[pos][0] != -1 && i1 < TABLE_SIZE);

        if (hashTable[pos][0] == -1) {
            hashTable[pos][0] = key;
            hashTable[pos][1] = idx;
        }
        else {
            cerr << "Error: Hash table overflow for key " << key << endl;
        }
    }
}

int searchIndex(const char* surname, int hashTable[][2]) {
    STUDENT tmp;
    strcpy_s(tmp.fullName, 50, surname);
    int key = tmp.hashKey();

    int i1 = 0;
    int pos;
    do {
        pos = (hashFunc(key) + i1 * i1) % TABLE_SIZE;
        if (hashTable[pos][0] == key) {
            return hashTable[pos][1];
        }
        i1++;
    } while (i1 < TABLE_SIZE && hashTable[pos][0] != -1);

    return -1;
}

int main() {
    ifstream fin("students.txt");
    if (!fin) {
        cout << "File students.txt not found!" << endl;
        return 1;
    }

    STUDENT students[RECORDS_COUNT];
    for (int i = 0; i < RECORDS_COUNT && fin >> students[i]; ++i) {
        
    }
    fin.close();

    ofstream fout("students.bin", ios::binary);
    if (!fout) {
        cout << "Failed to create students.bin" << endl;
        return 1;
    }
    fout.write(reinterpret_cast<char*>(students), RECORDS_COUNT * sizeof(STUDENT));
    fout.close();
    cout << "Data written to students.bin" << endl;

    int hashTable[TABLE_SIZE][2];
    buildHashTable(students, hashTable);

    char searchSurname[50];
    cout << "\nEnter student's surname to search: ";
    cin.getline(searchSurname, 50);

    int idx = searchIndex(searchSurname, hashTable);
    if (idx != -1) {
        ifstream finBin("students.bin", ios::binary);
        finBin.seekg(idx * sizeof(STUDENT), ios::beg);
        STUDENT found;
        finBin.read(reinterpret_cast<char*>(&found), sizeof(STUDENT));
        finBin.close();
        cout << "Student found: " << found << endl;
    }
    else {
        cout << "Student with surname \"" << searchSurname << "\" not found." << endl;
    }

    ifstream finBin2("students.bin", ios::binary);
    if (!finBin2) {
        cout << "Failed to open students.bin for reading." << endl;
        return 1;
    }
    STUDENT binStudents[RECORDS_COUNT];
    finBin2.read(reinterpret_cast<char*>(binStudents), RECORDS_COUNT * sizeof(STUDENT));
    int readCount = finBin2.gcount() / sizeof(STUDENT);
    finBin2.close();

    cout << "\nStudents with average grade > 4.0:" << endl;
    bool foundAny = false;
    for (int i = 0; i < readCount; ++i) {
        if (binStudents[i].averageGrade() > 4.0) {
            cout << binStudents[i].fullName << ", group " << binStudents[i].groupNumber << endl;
            foundAny = true;
        }
    }
    if (!foundAny) cout << "No such students." << endl;

    return 0;
}