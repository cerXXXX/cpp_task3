// PairElement требует, чтобы тип поддерживал сравнение на равенство
// и вывод в ostream, например, Pair<std::vector<int>, int> не скомпилируется,
// т.к. vector<int> не выводится в ostream
// (доп) swapped() возвращает новую пару с переставленными полями и их типами

#include <iostream>
#include <sstream>
#include <vector>

template <typename T>
concept PairElement = std::equality_comparable<T> &&
    requires(std::ostream &out, const T &value) {
        { out << value } -> std::same_as<std::ostream &>;
    };

template <PairElement T1, PairElement T2>
class Pair {
public:
    T1 first;
    T2 second;

    Pair(T1 first, T2 second)
        : first(std::move(first)), second(std::move(second)) {}

    bool operator==(const Pair &other) const {
        return first == other.first && second == other.second;
    }

    friend std::ostream &operator<<(std::ostream &out, const Pair &pair) {
        return out << '(' << pair.first << ", " << pair.second << ')';
    }

    Pair<T2, T1> swapped() const
        requires std::copy_constructible<T1> && std::copy_constructible<T2>
    {
        return {second, first};
    }
};

bool readArg(std::istringstream &input, std::string &value) {
    return static_cast<bool>(input >> value);
}

bool readArg(std::istringstream &input, int &value) {
    std::string token;
    if (!(input >> token)) {
        return false;
    }
    std::istringstream number(token);
    return (number >> value) && number.eof();
}

bool noExtra(std::istringstream &input) {
    std::string extra;
    return !(input >> extra);
}

template <PairElement T1, PairElement T2>
bool handleJournal(const std::string &command, std::istringstream &input,
                   std::vector<Pair<T1, T2>> &journal) {
    if (command == "put") {
        T1 first;
        T2 second;
        if (!readArg(input, first) || !readArg(input, second) || !noExtra(input)) {
            return false;
        }
        journal.emplace_back(std::move(first), std::move(second));
        return true;
    }

    if (command == "print" && noExtra(input)) {
        for (std::size_t i = 0; i < journal.size(); ++i) {
            if (i != 0) {
                std::cout << ' ';
            }
            std::cout << journal[i];
        }
        std::cout << '\n';
        return true;
    }

    if (command == "eq") {
        int i, j;
        if (!readArg(input, i) || !readArg(input, j) || !noExtra(input) ||
            i < 0 || j < 0 || static_cast<std::size_t>(i) >= journal.size() ||
            static_cast<std::size_t>(j) >= journal.size()) {
            return false;
        }
        std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << '\n';
        return true;
    }

    return false;
}

bool findRoom(std::istringstream &input,
              const std::vector<Pair<std::string, int>> &rooms) {
    std::string name;
    if (!(input >> name) || !noExtra(input)) {
        return false;
    }
    for (const auto &room : rooms) {
        if (room.first == name) {
            std::cout << room << '\n';
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, journal;
        if (!(input >> command)) {
            continue;
        }
        if (command == "quit" && noExtra(input)) {
            break;
        }

        bool ok = false;
        if (input >> journal) {
            if (journal == "room") {
                ok = command == "find" ? findRoom(input, rooms)
                                       : handleJournal(command, input, rooms);
            } else if (journal == "course") {
                ok = handleJournal(command, input, courses);
            }
        }
        if (!ok) {
            std::cout << "error\n";
        }
    }
}
