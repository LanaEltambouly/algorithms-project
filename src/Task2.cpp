#include "vector"
#include <format>
#include <iostream>
#include <utility>

using namespace std;

int n, mr1, mc1, mr2, mc2;
struct cell {
  int row;
  int col;
};

vector<vector<bool>> occupied;
vector<pair<cell, cell>> tiles;
bool valid(int r, int c) { return r >= 0 && r < n && c >= 0 && c < n; }

bool dfs(cell c) {
  if (c.row == n) {
    return true; // all the board was processed, Thus, we declare that we found
                 // a solution
  }

  if (occupied[c.row][c.col]) { // if the cell was already occupied move to
                                // the next one.
    return dfs({(c.row + (((c.col + 1) % n) == 0)), ((c.col + 1) % n)});
  } else {
    // Try placing dominoe horizontally
    if (valid(c.row, c.col + 1) && !occupied[c.row][c.col + 1]) {
      occupied[c.row][c.col] = true;
      occupied[c.row][c.col + 1] = true;
      tiles.push_back({{c.row, c.col}, {c.row, c.col + 1}});
      if (dfs({(c.row + (((c.col + 1) % n) == 0)), ((c.col + 1) % n)})) {
        return true;
      }
      // Backtrack if not successful
      occupied[c.row][c.col] = false;
      occupied[c.row][c.col + 1] = false;
      tiles.pop_back();
    }

    // Try placing dominoe vertically
    if (valid(c.row + 1, c.col) && !occupied[c.row + 1][c.col]) {
      occupied[c.row + 1][c.col] = true;
      occupied[c.row][c.col] = true;
      tiles.push_back({{c.row, c.col}, {c.row + 1, c.col}});
      if (dfs({(c.row + (((c.col + 1) % n) == 0)), ((c.col + 1) % n)})) {
        return true;
      }
      // Backtrack if not successful
      occupied[c.row][c.col] = false;
      occupied[c.row + 1][c.col] = false;
      tiles.pop_back();
    }
  }

  // If no valid tiling found, return false to we backtrack.
  return false;
}

int main() {
  int tc = 0;
  while (cin >> n >> mr1 >> mc1 >> mr2 >> mc2) {
    cout << "TEST CASE " << ++tc << ":\n";
    occupied.assign(n, vector<bool>(n, false));
    tiles.clear();

    occupied[mr1][mc1] = true;
    occupied[mr2][mc2] = true;
    if (n <= 0) {
      cout << "NO POSSIBLE TILING\n\n";
      continue;
    }

    if (n % 2 != 0) {
      cout << "NO POSSIBLE TILING\n\n";
      continue;
    }

    bool possible = dfs({0, 0});

    if (possible) {
      for (pair<cell, cell> i : tiles) {
        cout << format("TILE - CELLS: ({}, {}) <-> ({}, {})", i.first.row,
                       i.first.col, i.second.row, i.second.col)
             << "\n";
      }
    } else {
      cout << "NO POSSIBLE TILING\n";
    }
    cout << "\n\n";
  }

  return 0;
}