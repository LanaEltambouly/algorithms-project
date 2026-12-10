#include <bits/stdc++.h>

struct Square {
  int row;
  int col;
  int length;
};

std::vector<Square> generateSquares(int n) {
  std::vector<Square> squares;
  // if n = 3: 9 of size 1 + 4 of size 2 + 1 of size 3
  for (int l = 1; l <= n; l++) {
    for (int r = 0; r < n; r++) {
      for (int c = 0; c < n; c++) {
        if (r + l <= n && c + l <= n)
          squares.push_back({r, c, l});
      }
    }
  }
  return squares;
}

struct Toothpick {
  char orientation; // 'H' or 'V'
  int row;
  int col;
};

std::vector<Toothpick> generateToothpicks(int n) {
  std::vector<Toothpick> toothpicks;
  // generate H [n+1][n]
  for (int r = 0; r < n + 1; r++) {
    for (int c = 0; c < n; c++) {
      toothpicks.push_back({'H', r, c});
    }
  }
  // generate V [n][n+1]
  for (int r = 0; r < n; r++) {
    for (int c = 0; c < n + 1; c++) {
      toothpicks.push_back({'V', r, c});
    }
  }
  return toothpicks;
}

// return the indices of all toothpicks belonging to this square
std::vector<int> getPerimeter(const Square &s, int n) { //********
  std::vector<int> perimeter;
  int r = s.row;
  int c = s.col;
  int l = s.length;

  int Hcount = (n + 1) * n;
  // Top and bottom horizontal toothpicks
  for (int i = 0; i < l; i++) {
    perimeter.push_back(r * n + (c + i));       // Top
    perimeter.push_back((r + l) * n + (c + i)); // Bottom
  }
  // Left and right vertical toothpicks
  for (int i = 0; i < l; i++) {
    perimeter.push_back(Hcount + (r + i) * (n + 1) + c);       // Left
    perimeter.push_back(Hcount + (r + i) * (n + 1) + (c + l)); // Right
  }
  return perimeter;
}

//preprocessing to compute perimeters only once before DP 
std::vector<std::vector<int>>
computePerimeters(int n, const std::vector<Square> &squares) {
  std::vector<std::vector<int>> perimeters(squares.size());
   for (int i = 0; i < squares.size(); i++) {
    perimeters[i] = getPerimeter(squares[i], n);
  }
  return perimeters;
}

// get all affected squares to every specific toothpick removal --> coverages
std::vector<uint64_t> getCoverages(const std::vector<Toothpick> &toothpicks,const std::vector<std::vector<int>> &perimeters) {
  std::vector<uint64_t> coverages(toothpicks.size(), 0);
  for (int i = 0; i < perimeters.size(); i++) {
    for (int tp : perimeters[i]) {
      coverages[tp] |= (1ULL << i);
    }
  }
  return coverages;
}

// our Base Case to reach all squares are intact
bool allSquaresBroken(uint64_t mask, int totalSquares) {
  return (mask == ((1ULL << totalSquares) - 1));
}

// return index of an intact square
int selectUnbrokenSquare(uint64_t mask, int totalSquares) {
  // return position of the (First) Least Significant Zero
  for (int i = 0; i < totalSquares; i++) {
    if ((mask & (1ULL << i)) == 0)
      return i;
  }
  return -1;
}

// DP Logic and Recurrence
// OPTIMIZATION TO USE HASHING FOR LOOKUP TABLES, MAKING IT SPARSE & EASY TO
// SEARCH // avoids allocating 2^totalSquares
int solveDP(uint64_t mask, int totalSquares,
            const std::vector<std::vector<int>> &perimeters,
            const std::vector<uint64_t> &coverages,
            std::unordered_map<uint64_t, std::pair<int, int>> &memo) {
  // memo[mask] = { minimum additional toothpicks needed to break all remaining
  // squares, best toothpick index to remove first in an optimal solution  }
  //BaseCase:
  if (allSquaresBroken(mask, totalSquares)) {
    return 0;
  }
  // check if it's already computed
  auto it = memo.find(mask);
  if (it != memo.end())
    return it->second.first;

  // else compute it
  // select square to remove it's perimeter toothpicks
  int i = selectUnbrokenSquare(mask, totalSquares);
  int mini = INT_MAX; 
  int bestToothpick_idx = -1;
  // remove the toothpick has mini remaining removals
  for (const int &t : perimeters[i]) {
    uint64_t newMask = mask | coverages[t];
    if (newMask != mask) {
      // Recursive call
      int removals = solveDP(newMask, totalSquares, perimeters, coverages, memo);
      // Update mini
      if (removals < mini) {
        mini = removals;
        bestToothpick_idx = t;
      }
    }
  }
  memo[mask] = {1 + mini,  bestToothpick_idx};
  return memo[mask].first;
}

// solve our DP with the optimum toothpick index to remove at any state
std::vector<Toothpick> reconstructSolution(
    int totalSquares,
    const std::unordered_map<uint64_t, std::pair<int, int>> &memo,
    const std::vector<uint64_t> &coverages,
    const std::vector<Toothpick> &toothpicks) {
  std::vector<Toothpick> removedToothpicks;
  uint64_t mask = 0;
  while (!allSquaresBroken(mask, totalSquares)) {
    int index = memo.at(mask).second;
    removedToothpicks.push_back(toothpicks[index]);
    mask |= coverages[index];
  }
  return removedToothpicks;
}

std::vector<Toothpick> breakAllSquares(int n) {
  std::vector<Square> squares = generateSquares(n);
  std::vector<Toothpick> toothpicks = generateToothpicks(n);
  std::vector<std::vector<int>> perimeters = computePerimeters(n, squares);
  std::vector<uint64_t> coverages = getCoverages(toothpicks, perimeters);
  int totalSquares = squares.size();
  std::unordered_map<uint64_t, std::pair<int, int>> memo;
  uint64_t initialMask = 0;
  int minimumToothpicksRemovals = solveDP(initialMask, totalSquares, perimeters, coverages, memo);
  return reconstructSolution(totalSquares, memo, coverages, toothpicks);
}

// time for main
int main() {
  int t = 3;
  while(t--){
    int n;
    std::cin >> n;
    if (n < 0 || n > 5)
      return 0;
    // our maximum n is 5 for 64-bit mask only enough for 64 bits
    // at n = 5 --> 55 blocks, at n = 6 --> 91 blocks
    std::vector<Toothpick> removedToothpicks = breakAllSquares(n);
    std::cout << "Minimum number of toothpicks: " << removedToothpicks.size()
              << '\n';

    for (const Toothpick &tp : removedToothpicks) {
      std::cout << tp.orientation << " (" << tp.row << ", " << tp.col << ")\n";
    }
  }
  return 0;
}