#ifndef ITEM_TRACKER_H
#define ITEM_TRACKER_H

#include <string>
#include <map>
#include <vector>

class ItemTracker {
public:
    // Loads items from a text file (one item per line, leading/trailing spaces ignored).
    // Returns true on success, false if the file couldn't be opened.
    bool loadFromFile(const std::string& path);

    // Writes "item count" lines to frequency.dat (backup), returns true on success.
    bool saveFrequencyDat(const std::string& path = "frequency.dat") const;

    // Returns the count for a specific item (exact match).
    int getCount(const std::string& item) const;

    // Returns a sorted snapshot of all frequencies (key = item, value = count), alphabetical by item.
    std::vector<std::pair<std::string, int>> getAllFrequenciesSorted() const;

private:
    std::map<std::string, int> freq_; // Using map to keep it simple and sorted by key.
    static std::string trim(const std::string& s);
};

#endif // ITEM_TRACKER_H

