#include <iostream>
#include <utility>
#include <vector>

using namespace std;

// Toggles switch start while keeping switches from start+1 to n at 0
void toggleLeftMost(int start, int n, vector<int> &toggles) {
  if (start > n)
    return;
  if (start == n) {
    toggles.push_back(start);
    return;
  }

  toggleLeftMost(start + 1, n, toggles); // flip the right neighbor to 1, so the
                                         // current switch can toggle.
  toggles.push_back(start);              // toggle the current switch
  toggleLeftMost(start + 1, n, toggles); // flip the right neighbor to 0 again.
}

// Turns off all switches from start to n.
void turnOffAll(int start, int n, vector<int> &toggles) {
  if (start > n)
    return;
  if (start == n) {
    toggles.push_back(start); // toggle the rightmost
    return;
  }

  turnOffAll(start + 2, n, toggles); // turn 111111 to 110000, so we can toggle
                                     // the leftmost to be 010000.
  toggles.push_back(start);          // toggled the leftmost
  toggleLeftMost(start + 1, n, toggles); // now we have 010000, we need to
                                         // toggle start+1 to get the solution.
}

pair<int, vector<int>> turnOffSwitches(int n) {
  vector<int> toggles;
  turnOffAll(1, n, toggles);
  return {toggles.size(), toggles};
}

int main() {
  int n;
  while (cin >> n) {
    auto [minMoves, toggles] = turnOffSwitches(n);
    cout << "minMoves: " << minMoves << "\n";
    cout << "toggles: ";
    for (int i = 0; i < minMoves; ++i) {
      cout << toggles[i] << (i + 1 < minMoves ? " " : "");
    }
    cout << "\n";
  }
  return 0;
}