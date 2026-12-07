#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

constexpr int N = 3;

int64_t part_1(const std::unordered_map<int, int> *mp) {
    auto compare_tuple = [](const std::tuple<int, int> &t1, const std::tuple<int, int> &t2) {
        return std::get<1>(t2) < std::get<1>(t1);
    };

    std::priority_queue<std::tuple<int, int>, std::vector<std::tuple<int, int>>,
                        decltype(compare_tuple)>
        pq{compare_tuple};

    for (auto iter : *mp) {
        pq.push(std::make_tuple(std::get<0>(iter), std::get<1>(iter)));

        if (pq.size() > N) {
            pq.pop();
        }
    }

    int64_t result = 1;

    // We assume that any ties for spots 1-3 would not matter as it isn't specified in the problem.

    while (!pq.empty()) {
        result *= std::get<0>(pq.top());
        pq.pop();
    }

    return result;
}

// Same thing as Part 1 but instead of getting the top 3 we get the bottom 3. To achieve this we
// just flip the comparison operator used to construct the priority queue. We could solve both
// problems faster by iterating through the map one time and solving both P1 and P2 simulatinously.
// I am doing it separately to keep it cleaner.
int64_t part_2(const std::unordered_map<int, int> *mp) {
    auto compare_tuple = [](const std::tuple<int, int> &t1, const std::tuple<int, int> &t2) {
        return std::get<1>(t2) > std::get<1>(t1);
    };

    std::priority_queue<std::tuple<int, int>, std::vector<std::tuple<int, int>>,
                        decltype(compare_tuple)>
        pq{compare_tuple};

    for (auto iter : *mp) {
        pq.push(std::make_tuple(std::get<0>(iter), std::get<1>(iter)));

        if (pq.size() > N) {
            pq.pop();
        }
    }

    int64_t result = 1;

    while (!pq.empty()) {
        result *= std::get<0>(pq.top());
        pq.pop();
    }

    return result;
}

int main(int argc, char *argv[]) {
    // Part 1: Reading input
    if (argc != 2) {
        std::cerr << "Provide a valid filepath." << std::endl;
        return 1;
    }

    std::ifstream input_file(argv[1]);

    if (!input_file.is_open()) {
        std::cerr << "Provide valid filepath." << std::endl;
        return 1;
    }

    std::unordered_map<int, int> *mp = new std::unordered_map<int, int>();
    std::string curr_line;

    while (std::getline(input_file, curr_line)) {
        try {
            (*mp)[std::stoi(curr_line)] += 1;
        } catch (const std::invalid_argument &e) {
            std::cerr << "Caught an error in input conversion (invalid value): " << e.what()
                      << std::endl;
            return 1;
        } catch (const std::out_of_range &e) {
            std::cerr << "Caught an error in input conversion (out of range value): " << e.what()
                      << std::endl;
            return 1;
        } catch (...) {
            std::cerr << "Caught an unkown exception." << std::endl;
            return 1;
        }
    }

    // Part 2.1: Part One Solution

    int64_t p1_result = part_1(mp);

    // Part 2.2: Part Two Solution

    int64_t p2_result = part_2(mp);

    std::cout << "P1: " << p1_result << std::endl;
    std::cout << "P2: " << p2_result << std::endl;

    delete mp;

    return 0;
}
