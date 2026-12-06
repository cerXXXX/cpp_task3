// filter_priority k - оставить только заявки с приоритетом >= k

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>

struct Request {
    int id;
    int course;
    int priority;
};

class IsCourse {
public:
    explicit IsCourse(int course) : course_(course) {}

    bool operator()(const Request &request) const {
        return request.course == course_;
    }

private:
    int course_;
};

void filterRequests(std::vector<Request> &requests,
                    const std::function<bool(const Request &)> &keep) {
    std::erase_if(requests, [&keep](const Request &request) {
        return !keep(request);
    });
}

void print(const std::vector<Request> &requests) {
    if (requests.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < requests.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        const Request &request = requests[i];
        std::cout << request.id << ':' << request.course << ':' << request.priority;
    }
    std::cout << '\n';
}

bool readInt(std::istringstream &input, int &value) {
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

int main() {
    std::vector<Request> requests;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command)) {
            continue;
        }

        if (command == "quit" && noExtra(input)) {
            break;
        }
        if (command == "add") {
            Request request;
            if (readInt(input, request.id) && readInt(input, request.course) &&
                readInt(input, request.priority) && noExtra(input)) {
                requests.push_back(request);
                continue;
            }
        } else if (command == "print" && noExtra(input)) {
            print(requests);
            continue;
        } else if (command == "filter_course") {
            int course;
            if (readInt(input, course) && noExtra(input)) {
                filterRequests(requests, IsCourse(course));
                continue;
            }
        } else if (command == "sort_priority" && noExtra(input)) {
            std::stable_sort(requests.begin(), requests.end(),
                             [](const Request &left, const Request &right) {
                                 return left.priority > right.priority;
                             });
            continue;
        } else if (command == "filter_priority") {
            int minPriority;
            if (readInt(input, minPriority) && noExtra(input)) {
                filterRequests(requests, [minPriority](const Request &request) {
                    return request.priority >= minPriority;
                });
                continue;
            }
        }
        std::cout << "error\n";
    }
}
