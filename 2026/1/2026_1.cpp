/*

   This year will try with C++, but fallback to Python if too hard.

   I first did Silver a bit differently. Then it didn't work for Gold so did that
   with Python and then modified this code to work on both. 

*/
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
                     //
#include <map>
#include <iterator>
#include <ranges>
#include <utility>
using namespace std;


template<std::ranges::range R>
vector<long long> compute_occurrences_and_result(const R& nums, std::size_t k)
{
    // Counter and map for (key, n_occurrence)
    using Counter = std::map<typename R::value_type, std::size_t>;
    Counter counter;

    for (auto& elem : nums) {
        ++counter[elem];
    }

    // With Entry you can define *new datatypes*
    using Entry = pair<typename R::value_type, size_t>;
    vector<Entry> entries(counter.begin(), counter.end());

    ranges::sort(entries, [](const Entry& a, const Entry& b) {
        return a.second < b.second;
    });
    
    vector<long long> products = {1, 1};
    for (size_t i = 0; i < k; ++i) {
        products[0] *= entries[entries.size() - 1 - i].first;  // most common
        products[1] *= entries[i].first;                       // least common
    }
    return products;
}

int main(int argc, char* argv[]) {

    // Open the text file for reading
    std::ifstream f(std::string(argv[1]) + ".txt");
    if (argc < 2) {
        std::cerr << "Give eithere input or example";
        return 1;
    }

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::istream_iterator<int> start(f), end;
    std::vector<int> data(start, end);
    std::cout << "Read " << data.size() << " numbers" << std::endl;
    
    // Silver and Gold
    vector<long long> counts = compute_occurrences_and_result(data, 3);

    int silver_count = counts[0];
    int gold_count = counts[1];
    
    std::cout <<"Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();
    return 0;
}
