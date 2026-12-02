//nicholas vassylenko3
#include <iostream>
#include "array.h"
#include "hashtable.h"
#include "net.h"
using namespace std;





int main() {
    cout << "For project Purposes enter "1" for username and password\n";
    cout << "Enter UserName: ";
    string username, password;
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    Net use(username, password);
    if(use.signIn() == true){
        use.AdminMenu();
    }
    else{
        use.guestMode();
    }

    return 0;
}
