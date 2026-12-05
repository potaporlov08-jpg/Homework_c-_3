//Моя команда: filter_priority min_p — оставляет только заявки с приоритетом >= min_p.
//Функтор: IsCourse (проверяет соответствие заявки заданному курсу).
//Лямбда 1: компаратор для сортировки по убыванию приоритета (без захвата).
//Лямбда 2: предикат для фильтрации по приоритету (с захватом переменной min_p).
//std::function: используется в функции apply_filter для приема произвольного предиката.

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <functional>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
  int target_course;
public:
  explicit IsCourse(int c) : target_course(c) {}
  bool operator()(const Request& r) const {
    return r.course == target_course;
  }
};

void apply_filter(std::vector<Request>& requests, std::function<bool(const Request&)> pred) {
  requests.erase(
    std::remove_if(requests.begin(), requests.end(), [&pred](const Request& r) {
      return !pred(r);
      }),
    requests.end()
  );
}

int main() {
  std::vector<Request> requests;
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
    else if (cmd == "add") {
      int id, course, priority;
      if (ss >> id >> course >> priority) {
        requests.push_back({ id, course, priority });
      }
      else {
        std::cout << "error\n";
      }
    }
    else if (cmd == "print") {
      if (requests.empty()) {
        std::cout << "(empty)\n";
      }
      else {
        for (size_t i = 0; i < requests.size(); ++i) {
          std::cout << requests[i].id << ":" << requests[i].course << ":" << requests[i].priority;
          if (i + 1 < requests.size()) {
            std::cout << " ";
          }
        }
        std::cout << "\n";
      }
    }
    else if (cmd == "filter_course") {
      int c;
      if (ss >> c) {
        apply_filter(requests, IsCourse(c));
      }
      else {
        std::cout << "error\n";
      }
    }
    else if (cmd == "filter_priority") {
      int min_p;
      if (ss >> min_p) {
        auto min_p_pred = [min_p](const Request& r) {
          return r.priority >= min_p;
          };
        apply_filter(requests, min_p_pred);
      }
      else {
        std::cout << "error\n";
      }
    }
    else if (cmd == "sort_priority") {
      auto comp = [](const Request& a, const Request& b) {
        return a.priority > b.priority;
        };
      std::sort(requests.begin(), requests.end(), comp);
    }
    else {
      std::cout << "error\n";
    }
  }

  return 0;
}
