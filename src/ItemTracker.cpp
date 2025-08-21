#include "ItemTracker.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

bool ItemTracker::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        std::string item = trim(line);
        if (!item.empty()) {
            ++freq_[item];
        }
    }
    return true;
}

bool ItemTracker::saveFrequencyDat(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    for (const auto& kv : freq_) {
        out << kv.first << " " << kv.second << "\n";
    }
    return true;
}

int ItemTracker::getCount(const std::string& item) const {
    auto it = freq_.find(item);
    if (it == freq_.end()) return 0;
    return it->second;
}

std::vector<std::pair<std::string, int>> ItemTracker::getAllFrequenciesSorted() const {
    std::vector<std::pair<std::string, int>> v(freq_.begin(), freq_.end());
    // map is already sorted by key, but leaving this here if you switch impls later.
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
        });
    return v;
}

std::string ItemTracker::trim(const std::string& s) {
    auto is_not_space = [](unsigned char ch) { return !std::isspace(ch); };
    auto start = std::find_if(s.begin(), s.end(), is_not_space);
    if (start == s.end()) return "";
    auto end = std::find_if(s.rbegin(), s.rend(), is_not_space).base();
    return std::string(start, end);
}
