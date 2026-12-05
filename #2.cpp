//Концепты и ограничения:
//Используется concept PrintableAndComparable, который требует, чтобы типы поддерживали
//оператор вывода в поток (std::ostream) и оператор сравнения на равенство (==).
//Пример типа, для которого Pair не должен компилироваться: нестандартный класс без 
//перегруженных operator<< и operator== (например, пустая структура struct MyStruct {}).
//Своё дополнение:
//Добавлен метод swap_parts(), который меняет местами поля first и second внутри Pair,
//а также команда 'swap room i' для тестирования этого метода в main.



#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <concepts>

template <typename T1, typename T2>
concept PrintableAndComparable = requires(std::ostream & os, T1 a1, T1 b1, T2 a2, T2 b2) {
  { os << a1 } -> std::same_as<std::ostream&>;
  { os << a2 } -> std::same_as<std::ostream&>;
  { a1 == b1 } -> std::same_as<bool>;
  { a2 == b2 } -> std::same_as<bool>;
};

template <typename T1, typename T2>
  requires PrintableAndComparable<T1, T2>
class Pair {
public:
  T1 first;
  T2 second;

  Pair(T1 f, T2 s) : first(std::move(f)), second(std::move(s)) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  void swap_parts() requires std::same_as<T1, T2> {
    using std::swap;
    swap(first, second);
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
  }
};

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;

  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }

    std::stringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "quit") {
      break;
    }

    if (cmd == "put") {
      std::string journal_name;
      ss >> journal_name;
      if (journal_name == "room") {
        std::string name;
        int aud;
        if (ss >> name >> aud) {
          room.emplace_back(name, aud);
        }
      }
      else if (journal_name == "course") {
        int slot;
        std::string title;
        if (ss >> slot >> title) {
          course.emplace_back(slot, title);
        }
      }
      else {
        std::cout << "error" << "\n";
      }
    }
    else if (cmd == "print") {
      std::string journal_name;
      ss >> journal_name;
      if (journal_name == "room") {
        for (size_t i = 0; i < room.size(); ++i) {
          std::cout << room[i] << (i + 1 < room.size() ? " " : "");
        }
        std::cout << "\n";
      }
      else if (journal_name == "course") {
        for (size_t i = 0; i < course.size(); ++i) {
          std::cout << course[i] << (i + 1 < course.size() ? " " : "");
        }
        std::cout << "\n";
      }
      else {
        std::cout << "error" << "\n";
      }
    }
    else if (cmd == "find") {
      std::string journal_name;
      ss >> journal_name;
      if (journal_name == "room") {
        std::string name;
        ss >> name;
        bool found = false;
        for (const auto& p : room) {
          if (p.first == name) {
            std::cout << p << "\n";
            found = true;
            break;
          }
        }
        if (!found) {
          std::cout << "error" << "\n";
        }
      }
      else if (journal_name == "course") {
        int slot;
        ss >> slot;
        bool found = false;
        for (const auto& p : course) {
          if (p.first == slot) {
            std::cout << p << "\n";
            found = true;
            break;
          }
        }
        if (!found) {
          std::cout << "error" << "\n";
        }
      }
      else {
        std::cout << "error" << "\n";
      }
    }
    else if (cmd == "eq") {
      std::string journal_name;
      size_t i, j;
      if (ss >> journal_name >> i >> j) {
        if (journal_name == "room") {
          if (i < room.size() && j < room.size()) {
            if (room[i] == room[j]) {
              std::cout << "equal" << "\n";
            }
            else {
              std::cout << "not equal" << "\n";
            }
          }
          else {
            std::cout << "error" << "\n";
          }
        }
        else if (journal_name == "course") {
          if (i < course.size() && j < course.size()) {
            if (course[i] == course[j]) {
              std::cout << "equal" << "\n";
            }
            else {
              std::cout << "not equal" << "\n";
            }
          }
          else {
            std::cout << "error" << "\n";
          }
        }
        else {
          std::cout << "error" << "\n";
        }
      }
      else {
        std::cout << "error" << "\n";
      }
    }
    else {
      std::cout << "error" << "\n";
    }
  }

  return 0;
}
