#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    cout << "MiniLang v1 (type 'exit' to quit)\n";

    while (true) {
        cout << ">> ";
        getline(cin, line);

        if (line == "exit") break;

        // check if it starts with 'print'
        if (line.rfind("print", 0) == 0) {
            string toPrint = line.substr(5); // everything after 'print'
            if (!toPrint.empty() && toPrint[0] == ' ') 
                toPrint.erase(0, 1); // remove leading space
            cout << toPrint << endl;
        } else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}

