#include <aoc/io.h>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using ll = long long;

const ll kInit{2026};

struct Range {
  ll start;
  ll end;

  auto operator<=>(const Range&) const = default;
};

ll performOperation(ll value, const vector<string>& instruction) {
  auto op{instruction[3]};
  if (op == "+") {
    value -= stoll(instruction[4]);
  } else {
    // op == -
    value = stoll(instruction[2]) - value;
  }
  return value;
  return 0;
}

// clip the range based on the condition to where the values would be holds
// (true or false range)
bool clip(Range& r, const vector<string>& p, bool holds) {
  ll y{stoll(p[8])};
  bool less{p[7] == "<"};
  if (less == holds) {
    r.end = min(r.end, less ? y - 1 : y);
  } else {
    r.start = max(r.start, less ? y : y + 1);
  }
  return r.start <= r.end;
}

vector<Range> combineRanges(const vector<Range>& ranges) {
  auto sorted{ranges};
  ranges::sort(sorted);
  vector<Range> nextRanges;
  int i{0};
  while (i < sorted.size()) {
    auto currRange{sorted[i++]};
    while (i < sorted.size() && currRange.end >= sorted[i].start - 1) {
      currRange.end = max(currRange.end, sorted[i++].end);
    }

    nextRanges.push_back(currRange);
  }

  return nextRanges;
}

vector<Range> processInstructions(const vector<string>& instructions,
                                  ll initValue) {
  vector<Range> values{{initValue, initValue}};
  int i{0};
  for (const auto instruction : instructions) {
    auto parts{aoc::getListString(instruction, " ")};
    vector<Range> nextValues;
    for (const auto& value : values) {
      ll a{performOperation(value.start, parts)};
      ll b{performOperation(value.end, parts)};
      Range inverse{min(a, b), max(a, b)};

      if (parts.size() <= 5) {
        nextValues.push_back(inverse);
        continue;
      }

      if (clip(inverse, parts, true)) {
        nextValues.push_back(inverse);
      }

      Range unchanged{value};
      if (clip(unchanged, parts, false)) {
        nextValues.push_back(unchanged);
      }
    }

    nextValues = combineRanges(nextValues);
    values = nextValues;
  }
  return values;
}

ll sumRanges(const vector<Range>& ranges) {
  ll total{0};
  for (const auto& range : ranges) {
    total += range.end - range.start + 1;
  }

  return total;
}

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};

  ranges::reverse(lines);
  vector<Range> values{processInstructions(lines, kInit)};

  cout << "Answer: " << sumRanges(values) << endl;
  return 0;
}
