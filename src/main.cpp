#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    int choice;

    while (true) {
        cout << "\n====== OS PROJECT MENU ======\n";
        cout << "1) Chat using Sockets\n";
        cout << "0) Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system("./build/server &");
                system("./build/client");
                break;

            
            case 0:
                return 0;

            default:
                cout << "Invalid choice!" << endl;
        }
    }
}
