#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <exception>

class Error : public std::exception {
protected:
  std::string msg;
public:
  explicit Error(std::string m) : msg(std::move(m)) {}
  const char* what() const noexcept override {
    return msg.c_str();
  }
};

class ParseErr : public Error {
public:
  explicit ParseErr(std::string m) : Error(std::move(m)) {}
};

class RangeErr : public Error {
public:
  explicit RangeErr(std::string m) : Error(std::move(m)) {}
};

class StateErr : public Error {
public:
  explicit StateErr(std::string m) : Error(std::move(m)) {}
};

struct Item {
  int id;
  int score;
};

class Journal {
private:
  std::vector<Item> items;

public:
  void add(int id, int score) {
    if (score < 0 || score > 10) {
      throw RangeErr("score out of range");
    }
    items.push_back({ id, score });
  }

  void undo() {
    if (items.empty()) {
      throw StateErr("nothing to undo");
    }
    items.pop_back();
  }

  void list() const {
    if (items.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (size_t i = 0; i < items.size(); ++i) {
      std::cout << items[i].id << ":" << items[i].score;
      if (i + 1 < items.size()) {
        std::cout << " ";
      }
    }
    std::cout << "\n";
  }

  void avg() const {
    if (items.empty()) {
      throw StateErr("journal is empty");
    }
    double sum = 0;
    for (const auto& item : items) {
      sum += item.score;
    }
    std::cout << sum / items.size() << "\n";
  }
};

int main() {
  Journal j;
  std::string line;

  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }

    std::stringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "stop") {
      break;
    }

    try {
      if (cmd == "add") {
        int id, score;
        if (!(ss >> id >> score)) {
          throw ParseErr("missing arguments");
        }
        j.add(id, score);
      } else if (cmd == "undo") {
        j.undo();
      } else if (cmd == "list") {
        j.list();
      } else if (cmd == "avg") {
        j.avg();
      } else {
        throw ParseErr("unknown command");
      }
    }
    catch (const Error& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }

  return 0;
}
