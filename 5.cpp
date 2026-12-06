// PrinterGuard моделирует эксклюзивный доступ к одному принтеру
// (доп) useCount() возвращает число использований за один захват
// при исключении released печатается до error,
// а проверка флага после catch даёт free

#include <iostream>

class PrinterGuard {
public:
    explicit PrinterGuard(std::string name) : name_(std::move(name)) {
        if (busy_) {
            throw std::logic_error("printer is busy");
        }
        std::cout << "acquired " << name_ << '\n';
        busy_ = true;
    }

    ~PrinterGuard() {
        busy_ = false;
        std::cout << "released " << name_ << '\n';
    }

    PrinterGuard(const PrinterGuard &) = delete;
    PrinterGuard &operator=(const PrinterGuard &) = delete;

    void use() {
        if (busy_) {
            ++uses_;
            std::cout << "using " << name_ << '\n';
        }
    }

    std::size_t useCount() const noexcept {
        return uses_;
    }

    static bool isBusy() noexcept {
        return busy_;
    }

private:
    inline static bool busy_ = false;
    std::string name_;
    std::size_t uses_ = 0;
};

void printState() {
    std::cout << (PrinterGuard::isBusy() ? "busy" : "free") << '\n';
}

int main() {
    {
        PrinterGuard printer("lab-printer");
        printer.use();
        if (printer.useCount() != 1) {
            return 1;
        }
    }
    printState();

    try {
        PrinterGuard printer("lab-printer");
        throw std::runtime_error("simulated failure");
    } catch (const std::runtime_error &error) {
        std::cout << "error: " << error.what() << '\n';
    }
    printState();
    return PrinterGuard::isBusy() ? 1 : 0;
}
