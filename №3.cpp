//Copy-and-swap реализован в операторе присваивания копированием (создает временную копию и вызывает swap).
//Move-and-swap реализован в операторе присваивания перемещением (создает временный объект через move и вызывает swap).
//При self-move (move a a) срабатывает проверка (this != &other), и объект остается в исходном валидном состоянии без изменений.

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <cstring>
#include <algorithm>

class Draft {
private:
  char* data_;
  size_t size_;
  size_t capacity_;

  void reallocate(size_t new_capacity) {
    char* new_data = new char[new_capacity + 1];
    if (size_ > 0 && data_ != nullptr) {
      std::memcpy(new_data, data_, size_);
    }
    new_data[size_] = '\0';
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

public:
  Draft() : data_(nullptr), size_(0), capacity_(0) {}

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) : data_(nullptr), size_(other.size_), capacity_(other.size_) {
    if (size_ > 0 && other.data_ != nullptr) {
      data_ = new char[capacity_ + 1];
      std::memcpy(data_, other.data_, size_);
      data_[size_] = '\0';
    }
  }

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    swap(temp);
    return *this;
  }

  Draft(Draft&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void append(const char* s) {
    if (!s) return;
    size_t len = std::strlen(s);
    if (size_ + len > capacity_) {
      size_t new_cap = std::max(capacity_ * 2, size_ + len);
      if (new_cap == 0) new_cap = 1;
      reallocate(new_cap);
    }
    std::memcpy(data_ + size_, s, len);
    size_ += len;
    data_[size_] = '\0';
  }

  void append(const std::string& s) {
    append(s.c_str());
  }

  void clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size_ == 0 || d.data_ == nullptr) {
      os << "(empty)";
    }
    else {
      os << d.data_;
    }
    return os;
  }
};

int main() {
  std::map<std::string, Draft> drafts;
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
    else if (cmd == "new") {
      std::string name;
      if (ss >> name) {
        drafts[name] = Draft();
      }
    }
    else if (cmd == "append") {
      std::string name, text;
      if (ss >> name >> text) {
        if (drafts.find(name) != drafts.end()) {
          drafts[name].append(text);
        }
      }
    }
    else if (cmd == "copy") {
      std::string dst, src;
      if (ss >> dst >> src) {
        if (drafts.find(src) != drafts.end() && drafts.find(dst) != drafts.end()) {
          drafts[dst] = drafts[src];
        }
      }
    }
    else if (cmd == "move") {
      std::string dst, src;
      if (ss >> dst >> src) {
        if (drafts.find(src) != drafts.end() && drafts.find(dst) != drafts.end()) {
          drafts[dst] = std::move(drafts[src]);
        }
      }
    }
    else if (cmd == "show") {
      std::string name;
      if (ss >> name) {
        auto it = drafts.find(name);
        if (it != drafts.end()) {
          std::cout << it->second << "\n";
        }
        else {
          std::cout << "(empty)\n";
        }
      }
    }
  }

  return 0;
}
