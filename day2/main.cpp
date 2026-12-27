#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
  ifstream f("input.txt");

  if (!f.is_open()) {
    cerr << "Error opening the file!";
    return 1;
  }

  unordered_map<char, unordered_map<char, int>> um = {
      {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
      {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
      {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
      {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
      {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
      {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}},
  };

  string s;

  while (getline(f, s)) {
    vector<char> path_choices(s.begin(), s.end());
    char curr_step = 'r';
    int accumulator = 0;

    while (path_choices.size() > 0) {
      // find the largest step to take relative to the current position
      int curr_max = 0;
      int index_to_remove = 0;
      for (int i = 0; i < path_choices.size(); ++i) {
        char choice = path_choices[i];
        int distance = um.find(curr_step)->second.find(choice)->second;

        if (distance > curr_max) {
          curr_max = distance;
          index_to_remove = i;
        }
      }
      accumulator += curr_max;
      curr_step = path_choices[index_to_remove];
      path_choices.erase(path_choices.begin() + index_to_remove);
      // remove it from the list and go again
    }

    cout << accumulator << '\n';
  }

  f.close();

  return 0;
}
