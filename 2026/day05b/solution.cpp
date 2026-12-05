#include <aoc/io.h>

#include <iostream>
#include <numeric>
#include <sstream>
#include <unordered_set>

using namespace std;
const int kMaxLen{4};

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
    if (oss.str().length() > kMaxLen)
      return current;

    return stol(oss.str());
  }

  if (button.starts_with('*')) {
    long num{stol(button.substr(1))};
    long result = num * current;

    if (to_string(result).length() > kMaxLen)
      return current;

    return result;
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
  long result = stol(to_string(current) + button);

  if (to_string(result).length() > kMaxLen)
    return current;

  return result;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);

  vector<string> buttons;
  string button;
  while (inf >> button) {
    buttons.push_back(button.substr(1, button.length() - 2));
  }

  unordered_set<long> visited;
  unordered_set<long> neighbours;
  neighbours.insert(0);

  while (!neighbours.empty()) {
    long current{*neighbours.begin()};
    neighbours.erase(neighbours.begin());
    visited.insert(current);

    for (const auto &button : buttons) {
      long neighbour{pressButton(current, button)};
      if (!visited.contains(neighbour)) {
        neighbours.insert(neighbour);
      }
    }
  }

  cout << "Answer: " << accumulate(visited.begin(), visited.end(), 0) << endl;
  return 0;
}
