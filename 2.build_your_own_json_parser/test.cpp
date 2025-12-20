#include <cstdlib>   // for system()
#include <iostream>
using namespace std;

int main() {
    cout << "Running tests..." << endl;
    cout << "Step 1 and Step 2" << endl << endl;
    system("./run.sh");   // Linux / macOS
    
    cout << endl;
    return 0;
}
