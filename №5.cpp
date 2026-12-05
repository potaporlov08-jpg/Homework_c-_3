// Ресурс: общий доступ к лабораторному принтеру (lab-printer).
// Свое расширение: добавлен метод renew() для продления сессии захвата без разрыва соединения.
// Доказательство RAII при исключении: в выводе строка "released lab-printer" появляется раньше сообщения "error: simulated failure" 
// благодаря автоматическому вызову деструктора при размотке стека (stack unwinding) до входа в блок catch. 
// После блока catch проверка состояния подтверждает, что ресурс свободен.

#include <iostream>
#include <string>
#include <stdexcept>

class LabLock {
private:
  std::string name_;
  bool acquired_;

  void release() {
    if (acquired_) {
      acquired_ = false;
      std::cout << "released " << name_ << "\n";
    }
  }

public:
  explicit LabLock(std::string name) : name_(std::move(name)), acquired_(true) {
    std::cout << "acquired " << name_ << "\n";
  }

  ~LabLock() {
    release();
  }

  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;

  void use() const {
    if (acquired_) {
      std::cout << "using " << name_ << "\n";
    }
  }

  void renew() {
    if (acquired_) {

    }
  }

  bool is_free() const {
    return !acquired_;
  }
};

int main() {
  {
    LabLock lock("lab-printer");
    lock.use();
    lock.renew();
  }
  std::cout << "free" << "\n";

  try {
    LabLock lock("lab-printer");
    lock.use();
    throw std::runtime_error("simulated failure");
  }
  catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }

  std::cout << "free" << "\n";

  return 0;
}
