#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>

constexpr char STARTING_POINT = 'r';
const std::map<char, int> INDEX = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};

int solver(const std::string *robot_program) {
    char current_waypoint = STARTING_POINT;
    int current_index = INDEX.at(current_waypoint);

    int result = 0;

    for (size_t i = 0; i < robot_program->size(); i++) {
        char new_waypoint = robot_program->at(i);
        int new_index = INDEX.at(new_waypoint);

        if (new_index == current_index) {
            result += INDEX.size();
        } else if (new_index > current_index) {
            result += new_index - current_index;
        } else {
            result += INDEX.size() - (current_index - new_index);
        }

        current_waypoint = new_waypoint;
        current_index = new_index;
    }

    return result;
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Invalid number of arguments. Please provide an input file." << std::endl;
        return 1;
    }

    std::fstream input_file(argv[1]);

    if (!input_file.is_open()) {
        std::cerr << "Invalid input file provided." << std::endl;
        return 1;
    }

    std::string robot_program;
    std::getline(input_file, robot_program);

    for (char c : robot_program) {
        if (!INDEX.contains(c)) {
            std::cerr << "Invalid input robot program." << std::endl;
            return 1;
        }
    }

    int result = solver(&robot_program);

    std::cout << "Result: " << result << std::endl;

    return 0;
}
