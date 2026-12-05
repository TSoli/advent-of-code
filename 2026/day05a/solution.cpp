#include <aoc/io.h>

#include <iostream>
#include <numeric>
#include <sstream>
#include <unordered_set>

using namespace std;

long pressButton(long current, const string &button) {
  if (button == "bksp") {
    string num = to_string(current);
    num = num.substr(0, num.length() - 1);
    if (num.empty())
      return 0;

    return stol(num);
  }

  if (button == "oct") {
    ostringstream oss;
    oss << oct << current;
    return stol(oss.str());
  }

  if (button.starts_with('*')) {
    long num{stol(button.substr(1))};
    return num * current;
  }

  if (button.starts_with('/')) {
    long num{stol(button.substr(1))};
    return current / num;
  }

  if (button.find("->") != string::npos) {
    char old{button[0]};
    char replace{button.back()};

    string result;
    for (const char c : to_string(current)) {
      result += c == old ? replace : c;
    }

    return stol(result);
  }

  // append the number
  return stol(to_string(current) + button);
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);

  vector<string> buttons;
  string button;
  while (inf >> button) {
    buttons.push_back(button.substr(1, button.length() - 2));
  }

  unordered_set<long> results;
  long r0, r1, r2, r3;
  r0 = 0;
  results.insert(0);

  for (const auto &button : buttons) {
    r1 = pressButton(r0, button);
    results.insert(r1);

    for (const auto &button : buttons) {
      r2 = pressButton(r1, button);
      results.insert(r2);

      for (const auto &button : buttons) {
        r3 = pressButton(r2, button);
        results.insert(r3);
      }
    }
  }

  cout << "Answer: " << accumulate(results.begin(), results.end(), 0) << endl;
  return 0;
}
