// Copy-and-swap: operator=(const Draft &)
// создаёт копию и обменивает с ней буфер
// Move-and-swap: operator=(Draft &&)
// переносит буфер во временный объект и обменивает его

#include <cstring>
#include <iostream>
#include <map>
#include <sstream>

class Draft {
public:
    Draft() = default;

    ~Draft() {
        delete[] data_;
    }

    Draft(const Draft &other) {
        if (other.size_ != 0) {
            data_ = new char[other.size_];
            std::memcpy(data_, other.data_, other.size_);
            size_ = capacity_ = other.size_;
        }
    }

    Draft(Draft &&other) noexcept {
        swap(other);
    }

    Draft &operator=(const Draft &other) {
        Draft copy(other);
        swap(copy);
        return *this;
    }

    Draft &operator=(Draft &&other) noexcept {
        if (this != &other) {
            Draft moved(std::move(other));
            swap(moved);
        }
        return *this;
    }

    void append(const std::string &text) {
        if (text.empty()) {
            return;
        }
        if (text.size() > std::numeric_limits<std::size_t>::max() - size_) {
            throw std::length_error("draft is too long");
        }
        reserve(size_ + text.size());
        std::memcpy(data_ + size_, text.data(), text.size());
        size_ += text.size();
    }

    void clear() noexcept {
        size_ = 0;
    }

    friend std::ostream &operator<<(std::ostream &out, const Draft &draft) {
        if (draft.size_ == 0) {
            return out << "(empty)";
        }
        return out << std::string_view(draft.data_, draft.size_);
    }

private:
    char *data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void swap(Draft &other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void reserve(std::size_t required) {
        if (required <= capacity_) {
            return;
        }
        const auto maxSize = std::numeric_limits<std::size_t>::max();
        const auto newCapacity = capacity_ <= maxSize / 2
            ? std::max(required, capacity_ * 2)
            : required;

        char *newData = new char[newCapacity];
        if (size_ != 0) {
            std::memcpy(newData, data_, size_);
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }
};

bool noExtra(std::istringstream &input) {
    std::string extra;
    return !(input >> extra);
}

int main() {
    std::map<std::string, Draft> drafts;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, name, arg;
        if (!(input >> command)) {
            continue;
        }
        if (command == "quit") {
            if (noExtra(input)) {
                break;
            }
        } else if (input >> name) {
            if (command == "new" && noExtra(input)) {
                drafts.try_emplace(name).first->second.clear();
                continue;
            }

            auto draft = drafts.find(name);
            if (draft != drafts.end()) {
                if (command == "show" && noExtra(input)) {
                    std::cout << draft->second << '\n';
                    continue;
                }
                if ((command == "append" || command == "copy" || command == "move") &&
                    (input >> arg) && noExtra(input)) {
                    if (command == "append") {
                        draft->second.append(arg);
                        continue;
                    }
                    auto source = drafts.find(arg);
                    if (source != drafts.end()) {
                        if (command == "copy") {
                            draft->second = source->second;
                        } else {
                            draft->second = std::move(source->second);
                        }
                        continue;
                    }
                }
            }
        }
        std::cout << "error\n";
    }
}
