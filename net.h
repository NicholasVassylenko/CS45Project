#ifndef NET_H
#define NET_H

#include <iostream>
#include <string>
#include <limits>
#include "hashtable.h"
#include <cstdlib>
#include "array.h"

using namespace std;

class Net : public Hash {
private:
    string password, username;

public:
    Net() {
        password = "";
        username = "";
    }

    Net(string password, string username) {
        this->password = password;
        this->username = username;
    }

    bool signIn() {
        return password == "1" && username == "1";
    }

    int getInt(string prompt, int min, int max) {
        int value;

        while (true) {
            cout << prompt;
            cin >> value;

            if (cin.fail() || value < min || value > max) {
                cout << "Invalid input. Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    double getDouble(string prompt, double min, double max) {
        double value;

        while (true) {
            cout << prompt;
            cin >> value;

            if (cin.fail() || value < min || value > max) {
                cout << "Invalid input. Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    string getString(string prompt) {
        string value;

        while (true) {
            cout << prompt;
            getline(cin, value);

            if (value.empty()) {
                cout << "Input cannot be empty. Try again.\n";
            }
            else {
                return value;
            }
        }
    }
    void tableOptionsGuest(){
                int input = 0;
        string name;
        double gpa;
        int id;

        cout << "Welcome to Guest Table options\n";
        cout << "________________________\n";

        while (input != 3) {
            cout << "1: Search For Student\n";
            cout << "2: Print Students\n";
            cout << "3: Leave Program\n";

            input = getInt("Choose an option: ", 1, 3);

            if (input == 1) {
                if (isEmpty() == true) {
                    cout << "Student Records are empty\n";
                }
                else {
                    id = getInt("Enter the ID of the student you are searching for: ", 1, 999999);
                    Search(id);
                }
            }
            else if (input == 2) {
                if (isEmpty() == true) {
                    cout << "Student Records are empty\n";
                }
                else {
                    guestPrint();
                }
            }
            else if (input == 3) {
                cout << "Leaving program\n";
                    exit(0);
            }
        }
    }

    void tableOptions() {
        int input = 0;
        string name;
        double gpa;
        int id;

        cout << "Welcome to Table options\n";
        cout << "________________________\n";

        while (input != 6) {
            cout << "1: Search For Student\n";
            cout << "2: Delete Students\n";
            cout << "3: Delete Top of Table\n";
            cout << "4: Insert Student\n";
            cout << "5: Print Students\n";
            cout << "6: Leave Program\n";

            input = getInt("Choose an option: ", 1, 6);

            if (input == 1) {
                if (isEmpty() == true) {
                    cout << "Student Records are empty\n";
                }
                else {
                    id = getInt("Enter the ID of the student you are searching for: ", 1, 999999);
                    Search(id);
                }
            }
           else if (input == 2) {
    if (isEmpty() == true) {
        cout << "Student Records are empty\n";
    }
    else {
        id = getInt("Enter the ID of the student you want to delete: ", 1, 999999);

        if (Delete(id)) {
            updatingFile();
        }
    }
}
            else if (input == 3) {
    if (isEmpty() == true) {
        cout << "Student Records are empty\n";
    }
    else {
        cout << "Deleting top of the table\n";

        if (pop()) {
            updatingFile();
        }
    }
}
            else if (input == 4) {
                cout << "Inserting new Student\n";

                name = getString("Enter name of new Student: ");
                gpa = getDouble("Enter GPA of new Student: ", 0.0, 4.0);
                id = getInt("Enter ID of new Student: ", 1, 999999);

                insert(id, gpa, name);
                updatingFile();
            }
            else if (input == 5) {
                if (isEmpty() == true) {
                    cout << "Student Records are empty\n";
                }
                else {
                    print();
                }
            }
            else if (input == 6) {
                cout << "Leaving program\n";
                    exit(0);
            }
        }
    }

    void AdminMenu() {
        int input = 0;
        int nestedinput = 0;

        cout << "Welcome to Admin Menu\n";
        cout << "Student records\n";
        cout << "_____________________\n";

        cout << "1: Load data\n";
        cout << "2: Delete Data\n";
        cout << "3: Exit Program\n";

        input = getInt("Choose an option: ", 1, 3);

        if (input == 1) {
            cout << "Would you like to sort students in Ascending or Descending?\n";
            cout << "1: Ascending order\n";
            cout << "2: Descending order\n";

            nestedinput = getInt("Choose an option: ", 1, 2);

            fileTransfer(nestedinput);

            cout << "Students have successfully been added from file\n";

            nestedinput = 0;

            while (nestedinput != 4) {
                cout << "1: View Student records\n";
                cout << "2: Delete Data\n";
                cout << "3: Move Students to Table\n";
                cout << "4: Exit Program\n";

                nestedinput = getInt("Choose an option: ", 1, 4);

                if (nestedinput == 1) {
                    printArrays();
                }
                else if (nestedinput == 2) {
                    cout << "Deleted all student records\n";
                    deleteData();

                    cout << "Moving to Table\n";
                    tableOptions();
                }
                else if (nestedinput == 3) {
                    init();

                    cout << "Students have been moved to Table\n";
                    tableOptions();
                }
                else if (nestedinput == 4) {
                    cout << "Leaving Program\n";
                       exit(0);
                }
            }
        }
        else if (input == 2) {
            cout << "Deleted all student records\n";
            deleteData();

            cout << "Moving to Table\n";
            tableOptions();
        }
        else if (input == 3) {
            cout << "Leaving Program\n";
                exit(0);
        }
    }

    void guestMode(){
        int input = 0;
        int nestedinput = 0;
        cout << "Welcome to Guest Menu Student Records\n";
        cout << "_____________________________________\n";
        cout << "1: Load Data\n2: Exit Menu\n";
        input = getInt("Choose an option: ", 1, 2);
            if (input == 1) {
            cout << "Would you like to sort students in Ascending or Descending?\n";
            cout << "1: Ascending order\n";
            cout << "2: Descending order\n";

            nestedinput = getInt("Choose an option: ", 1, 2);

            fileTransfer(nestedinput);

            cout << "Students have successfully been added from file\n";

            nestedinput = 0;

            while (nestedinput != 3) {
                cout << "1: View Student records\n";
                cout << "2: Move Students to Table\n";
                cout << "3: Exit Program\n";

                nestedinput = getInt("Choose an option: ", 1, 3);

                if (nestedinput == 1) {
                    printGuestArrays();
                }
                else if (nestedinput == 2) {
                    init();

                    cout << "Students have been moved to Table\n";
                    tableOptionsGuest();
                }
                else if (nestedinput == 3) {
                    cout << "Leaving Program\n";
                        exit(0);
                }
            }
        }
    }
};

#endif