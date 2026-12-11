#include <bits/stdc++.h>

const int N = 1000; // total barrels
const int D = 5;    // no. of effective testing days
const int S = 6; // states for each tester: Die on day 0/1/2/3/4 or survive 

using Schedule =
    std::vector<std::vector<std::vector<int>>>; // indecies of barrel of each
                                                // tester on someday
                                                // schedule[testerIdx][dayIdx]
void buildSchedule(int left, int right, int testerIdx, int testers,
                   Schedule &schedule) {

  if (left >= right || testerIdx == testers)
    return;

  for (int s = 0; s < S; s++) {                     // s branches
    int range = ((right - left + 1) + (S - 1)) / S; // ceiling rule
    int l = left + range * s;
    int r = std::min(right, l + range - 1); // clipping out of boundries
    if (l <= right) {
      buildSchedule(l, r, testerIdx + 1, testers, schedule);
      if (s < D) {
        for (int i = l; i <= r; i++) {
          if (i < N)
            schedule[testerIdx][s].push_back(i);
        }
      }
    }
  }
}

// override operator of struct so it's callable
struct Decoder {
  int testers;

  int operator()(const std::vector<int> &outcomes) const { // inner vector
    return decodeRecursive(0, N - 1, 0, outcomes);
  }

private:
  // decode a full path in the tree with the outcome at the end to reach the index of the poisoned barrel between it's testers using their states in outcome
  //so it must return the poisoned barrel index 
  int decodeRecursive(int left, int right, int testerIdx,
                      const std::vector<int> &outcomes) const {
    if (left == right || testerIdx == testers)
      return left;

    int range = ((right - left + 1) + (S - 1)) / S; // ceiling rule
    int l = left + range * outcomes[testerIdx];
    int r = std::min(right, l + range - 1); // clipping
    // Recurse
    return decodeRecursive(l, r, testerIdx + 1, outcomes);
  }
};

// instead of pow as it's floating point may cause overflow
bool enoughTests(int testers);

// possible: means it's possible to pinpoint the single poisoned barrel
// within 35 days using that number of testers. schedule: If possible,the
// exact testing plan—which barrels each tester drinks from, and on which
// day(s). decoder: A function takes the outcomes(which testers died and on
// which day) and returns the exact index of the poisoned barrel.
//  returns (possible: bool, schedule, decoder)
//  Tuple return type
std::tuple<bool, Schedule, Decoder> designWineTests(int testers) {
  // check feasibility
  if (enoughTests(testers)) {
    // build schedule
    Schedule schedule(testers, std::vector<std::vector<int>>(D));
    buildSchedule(0, N - 1, 0, testers, schedule);
    // run decoder on outcomes
    return {true, schedule, Decoder{testers}};
  }
  return {false, Schedule{}, Decoder{testers}};
}

bool enoughTests(int testers) {
  if (testers < 0)
    return false;

  uint64_t capacity = 1;

  for (int i = 0; i < testers; i++) {
    if (capacity >= (N + S - 1) / S) // ceiling rule (division rather than mult) s power testers >= n
      return true;                   // early check before multiplication

    capacity *= S;
  }
  return capacity >= N;
}

std::vector<int> generateOutcomes(const Schedule &schedule, int testers,
                                  int poisonedBarrel) {
  // return state for each tester acc to this poisoned barrel 
  std::vector<int> outcomes(testers, D); //assume all survived 
  for (int t = 0; t < testers; t++) {
    for (int d = 0; d < D; d++) {
      if (std::find(schedule[t][d].begin(), schedule[t][d].end(),
                    poisonedBarrel) != schedule[t][d].end()) {
        outcomes[t] = d; // store the day at the level index
        // level index is the tester index
        break; //** 
      }
    }
  }
  return outcomes;
}

void checkTesters(int testers, int poisonedBarrel) {
  auto [possible, schedule, decoder] = designWineTests(testers);
  std::cout << "Testers: " << testers << (possible ? " Possible\n" : " Impossible\n");
  if (!possible) {
    std::cout << "\n";
    return;
  }

  // build schedule 
  for (int t = 0; t < testers; t++) {
    if (schedule[t][0].empty())
      continue;
    std::cout << "  Tester " << t << " barrel counts: ";
    for (int d = 0; d < D; d++) {
      std::cout << "Day" << d << "=" << schedule[t][d].size()
                << (d + 1 < D ? ", " : "\n");
    }
  }

  // test outcome
  auto out = generateOutcomes(schedule, testers, poisonedBarrel);
  std::cout << "  Test barrel " << poisonedBarrel << " using outcomes [";
  for (int t = 0; t < testers; t++)
    std::cout << out[t] << (t + 1 < testers ? "," : "");
  std::cout << "], decoded: " << decoder(out) << "\n";

  // Try every barrel outcome as poisoned one
  for (int b = 0; b < N; b++) {
    if (decoder(generateOutcomes(schedule, testers, b)) != b) {
      std::cout << "  Failed at barrel " << b << "\n\n";
      return;
    }
  }
  std::cout << "  All " << N << " barrels identified correctly.\n\n";
}

int main() {
  checkTesters(10, 600);
  checkTesters(8, 250);
  checkTesters(3, 470);
  return 0;
}