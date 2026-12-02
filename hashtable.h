#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "array.h"
#include <fstream>
using namespace std;

class Hash : public Data {
private:
    Hash *Table[20];
    int ID;
    double GPA;
    string Name;
    Hash *next;

public:
    Hash() {
        for (int i = 0; i < 20; i++) {
            Table[i] = nullptr;
        }

        this->ID = 0;
        this->GPA = 0;
        this->Name = "";
        this->next = nullptr;
    }

    Hash(int ID, double GPA, string Name) {
        this->ID = ID;
        this->GPA = GPA;
        this->Name = Name;
        this->next = nullptr;
    }

    int hashing(int ID) {
        return ID % 20;
    }

    void insert(int ID, double GPA, string Name) {
        if (duplication(ID)) {
            return;
        }

        Hash *newTable = new Hash(ID, GPA, Name);
        int key = hashing(ID);

        if (Table[key] == nullptr) {
            Table[key] = newTable;
        }
        else {
            Hash *current = Table[key];

            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newTable;
        }
    }

    void init() {
        clearTable();

        for (int i = 0; i < count; i++) {
            insert(Data::ID[i], Data::GPA[i], Data::Name[i]);
        }
    }

    void print() {
        for (int i = 0; i < 20; i++) {
            Hash *current = Table[i];

            cout << i + 1 << ": ";

            while (current != nullptr) {
                cout << current->Name << " " << current->ID << " " << current->GPA << " ---> ";
                current = current->next;
            }

            cout << endl;
        }
    }

        void guestPrint() {
        for (int i = 0; i < 20; i++) {
            Hash *current = Table[i];

            cout << i + 1 << ": ";

            while (current != nullptr) {
                cout << current->Name << " ---> " ;
                current = current->next;
            }

            cout << endl;
        }
    }


    bool Search(int ID) {
        int key = hashing(ID);
        Hash *current = Table[key];

        while (current != nullptr) {
            if (current->ID == ID) {
                cout << "Found student\n";
                cout << "Name: " << current->Name << endl;
                cout << "GPA: " << current->GPA << endl;
                cout << "ID: " << current->ID << endl;
                return true;
            }

            current = current->next;
        }

        cout << "Student was not found\n";
        return false;
    }

   bool Delete(int ID) {
    int key = hashing(ID);

    Hash *temp = Table[key];
    Hash *previous = nullptr;

    while (temp != nullptr) {
        if (temp->ID == ID) {
            if (previous == nullptr) {
                Table[key] = temp->next;
            }
            else {
                previous->next = temp->next;
            }

            temp->next = nullptr; 
            delete temp;

            cout << ID << " Student was deleted " << endl;
            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    cout << ID << " was not found\n";
    return false;
}

    bool duplication(int ID) {
        int key = hashing(ID);
        Hash *current = Table[key];

        while (current != nullptr) {
            if (current->ID == ID) {
                cout << "ID is already in use\n";
                return true;
            }

            current = current->next;
        }

        return false;
    }

bool pop() {
    
    Hash *current = Table[0];
    Hash *previous = nullptr;
    
    if (current == nullptr) {
        return false;
    }

    while (current->next != nullptr) {
        previous = current;
        current = current->next;
    }

    if (previous == nullptr) {
        Table[0] = nullptr;
    }
    else {
        previous->next = nullptr;
    }

    delete current;
    return true;
}
    bool isEmpty() {
        for (int i = 0; i < 20; i++) {
            if (Table[i] != nullptr) {
                return false;
            }
        }

        return true;
    }

    void clearTable() {
        for (int i = 0; i < 20; i++) {
            Hash *current = Table[i];

            while (current != nullptr) {
                Hash *temp = current;
                current = current->next;
                delete temp;
            }

            Table[i] = nullptr;
        }
    }

    bool updatingFile() {
        ofstream F("file.txt");

        if (!F) {
            cout << "File failed to update\n";
            return false;
        }

        bool first = true;

        for (int i = 0; i < 20; i++) {
            Hash *current = Table[i];

            while (current != nullptr) {
                if (!first) {
                    F << endl;
                }

                F << current->Name << endl;
                F << current->GPA << endl;
                F << current->ID;

                first = false;
                current = current->next;
            }
        }

        F.close();
        return true;
    }

    ~Hash() {
        clearTable();
    }
};

#endif