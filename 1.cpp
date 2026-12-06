// avg - выводит среднее по всем оценкам или ошибку при 0м массиве
#include <iostream>
#include <sstream>
#include <vector>

class LabError : public std::exception {};

class ParseError : public LabError {
 public:
  const char* what() const noexcept override {
    return "unknown command or wrong arguments length";
  }
};

class RangeError : public LabError {
 public:
  const char* what() const noexcept override { return "score out of range"; }
};

class StateError : public LabError {
 public:
  const char* what() const noexcept override { return "list is clear"; }
};

std::vector<std::vector<int>> scores;

void avg() {
  if (scores.size() == 0) {
    throw StateError();
  }
  double sum = 0.0;
  for (int i = 0; i < scores.size(); ++i) {
    sum += scores[i][1];
  }
  std::cout << "average: " << sum / scores.size() << "\n";
}

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        continue;
      }

      std::string extra;
      if (command == "add") {
        int id, score;
        char separator;
        if (!(input >> id) || !input.get(separator) ||
            !std::isspace(static_cast<unsigned char>(separator)) ||
            !(input >> score) || (input >> extra)) {
          throw ParseError();
        }
        if (score < 0 || score > 10) {
          throw RangeError{};
        }
        scores.push_back({id, score});
        continue;
      }

      if (input >> extra) {
        throw ParseError();
      }
      if (command == "stop") {
        break;
      } else if (command == "undo") {
        if (scores.size() == 0) {
          throw StateError();
        }
        scores.pop_back();
      } else if (command == "list") {
        if (scores.size() == 0) {
          std::cout << "(empty)\n";
        } else {
          for (int i = 0; i < scores.size(); ++i) {
            if (i != 0) {
              std::cout << ' ';
            }
            std::cout << scores[i][0] << ":" << scores[i][1];
          }
          std::cout << "\n";
        }
      } else if (command == "avg") {
        avg();
      } else {
        throw ParseError();
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}
