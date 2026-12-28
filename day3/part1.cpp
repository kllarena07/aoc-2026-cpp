#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

void is_artificial(set<array<int, 4>> &squares, const vector<vector<char>> &map,
                   const int row, const int col, const int square_size) {
  for (int width = 1; width < square_size; ++width) {
    int u_row = row - width;
    int l_col = col - width;
    int d_row = row + width;
    int r_col = col + width;
    char curr = map[row][col];

    // orientation #1
    if (d_row < square_size && r_col < square_size) {
      char tr = map[row][r_col];
      char bl = map[d_row][col];
      char br = map[d_row][r_col];

      if (curr == '#' && tr == '#' && bl == '#' && br == '#') {
        squares.insert({row, col, d_row, r_col});
      }
    }

    // orientation #2
    if (l_col >= 0 && d_row < square_size) {
      char tl = map[row][l_col];
      char bl = map[d_row][l_col];
      char br = map[d_row][col];

      if (curr == '#' && tl == '#' && bl == '#' && br == '#') {
        squares.insert({row, l_col, d_row, col});
      }
    }

    // orientation #3
    if (u_row >= 0 && l_col >= 0) {
      char tl = map[u_row][l_col];
      char tr = map[u_row][col];
      char bl = map[row][l_col];

      if (curr == '#' && tl == '#' && tr == '#' && bl == '#') {
        squares.insert({u_row, l_col, row, col});
      }
    }

    // orientation #4
    if (u_row >= 0 && r_col < square_size) {
      char tl = map[u_row][col];
      char tr = map[u_row][r_col];
      char br = map[row][r_col];

      if (curr == '#' && tl == '#' && tr == '#' && br == '#') {
        squares.insert({u_row, col, row, r_col});
      }
    }
  }
}

int main() {
  vector<vector<char>> map;
  ifstream f("input.txt");

  if (!f.is_open()) {
    cerr << "Error opening input.txt!\n";
    return 1;
  }

  string line;
  while (getline(f, line)) {
    vector<char> row(line.begin(), line.end());
    map.push_back(row);
  }

  const int square_size = map[0].size();
  set<array<int, 4>> squares;

  for (int i = 0; i < square_size; ++i) {
    for (int j = 0; j < square_size; ++j) {
      is_artificial(squares, map, i, j, square_size);
    }
  }

  cout << squares.size() << '\n';

  return 0;
}
