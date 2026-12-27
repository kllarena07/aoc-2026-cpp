#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main() {
  ifstream f("input.txt");

  if (!f.is_open()) {
    cerr << "Error opening input.txt!\n";
    return 1;
  }

  string line;
  while (getline(f, line)) {
    // TODO: Process each line for part 1.
  }

  return 0;
}
