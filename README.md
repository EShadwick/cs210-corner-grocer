# Corner Grocer Item Tracker — CS 210 Portfolio Artifact

> C++ • File I/O • Unordered Map • CLI Menu • Defensive Programming

## Project Summary
The Corner Grocer Item Tracker ingests a plain‑text list of purchased grocery items (one item per line), counts frequencies for each unique item, and provides a command‑line menu to:
1) Search for a single item’s purchase count
2) Print all items with counts (alphabetical)
3) Print a histogram with `*` scaled to counts
4) Exit

On startup the program also writes a `frequency.dat` file mirroring in‑memory counts for easy plotting/analysis.

## Build & Run
### Visual Studio 2022
Add files from `src/`, ensure `data/CS210_Project_Three_Input_File.txt` is in the working directory, then Build → Start Without Debugging.

### g++
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/*.cpp -o CornerGrocer
./CornerGrocer
```

## Sample Output
```
CWD: /mnt/data/CG_extracted
Looking for 'CS210_Project_Three_Input_File.txt': FOUND

===== Corner Grocer Item Tracker =====
1. Look up frequency for a specific item
2. Print frequency list (item count)
3. Print histogram
4. Exit
Select an option (1-4): Apples 4
Beets 3
Broccoli 7
Cantaloupe 2
Cauliflower 6
Celery 6
Cranberries 10
Cucumbers 9
Garlic 8
Limes 1
Onions 4
Peaches 5
Pears 1
Peas 8
Potatoes 5
Pumpkins 2
Radishes 3
Spinach 5
Yams 5
Zucchini 10

===== Corner Grocer Item Tracker =====
1. Look up frequency for a specific item
2. Print frequency list (item count)
3. Print histogram
4. Exit
Select an option (1-4): Apples ****
Beets ***
Broccoli *******
Cantaloupe **
Cauliflower ******
Celery ******
Cranberries **********
Cucumbers *********
Garlic ********
Limes *
Onions ****
Peaches *****
Pears *
Peas ********
Potatoes *****
Pumpkins **
Radishes ***
Spinach *****
Yams *****
Zucchini **********

===== Corner Grocer Item Tracker =====
1. Look up frequency for a specific item
2. Print frequency list (item count)
3. Print histogram
4. Exit
Select an option (1-4): Exiting. Goodbye!
```

## Reflection (Module Eight prompts)
- **What went well:** clear separation of UI/data logic, robust input, deterministic sorted output.
- **Enhancements:** unit tests (Catch2), CMake, CLI flags, `unordered_map::reserve()`, safer `std::filesystem` path handling.
- **Challenges & solutions:** names with spaces/mixed case → `getline` + trim; sorted presentation separate from `unordered_map` storage.
- **Transferable skills:** associative containers, file I/O, CLI design, defensive programming, documentation.
- **Maintainability:** single-responsibility functions, const-correctness, named constants, consistent naming/layout.
