#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

int main() {
  ifstream f("input.txt");

  if (!f.is_open()) {
    cerr << "Error opening the file!";
    return 1;
  }

  vector<int> vi = {};

  string s;

  while (getline(f, s)) {
    int parsed_val = stoi(s);
    vi.push_back(parsed_val);
  }

  f.close();

  // print value for print debug testign
  // cout << "[";
  // for (size_t i = 0; i < vi.size(); ++i) {
  //   if (i > 0)
  //     cout << ", ";
  //   cout << vi[i];
  // }
  // cout << "]\n";

  map<int, unordered_set<int>, less<int>> um;
  int count = 0;

  for (int target_val : vi) {
    for (int search_val : vi) {
      if (search_val == target_val)
        ++count;
    }

    um[count].insert(target_val);

    count = 0;
  }

  // for (const auto &[key, us] : um) {
  //   cout << key << ": {";
  //   const char *separator = "";
  //   for (int value : us) {
  //     cout << separator << value;
  //     separator = ", ";
  //   }
  //   cout << "}\n";
  // }

  int accumulator = 1;
  int acc_count = 0;

  for (const auto &[key, us] : um) {
    if (acc_count == 3) {
      break;
    }
    for (const auto val : us) {
      accumulator *= val;
      ++acc_count;

      if (acc_count == 3) {
        break;
      }
    }
  }

  cout << accumulator << "\n";

  return 0;
}
