// ===============================================================
// FILE: main.cpp
// PROJECT: CS210 Project Three – Corner Grocer Item Tracker
// AUTHOR: Eric Shadwick (student) | Helper: GPT-5 Thinking
//
// PURPOSE (high level):
//   - Console UI that drives ItemTracker (data layer).
//   - Reads a daily list of purchased items (one per line).
//   - Builds frequencies, immediately writes frequency.dat (backup).
//   - Provides a menu:
//       1) Look up single item frequency
//       2) Print all items + counts (alphabetical)
//       3) Print histogram (asterisks == count)
//       4) Exit
//
// INPUT FILE REQUIREMENTS:
//   - Exact name: CS210_Project_Three_Input_File.txt
//   - One item per line (e.g., "Zucchini", "Peaches", ...).
//   - Case-sensitive match for lookups (e.g., "Peaches" != "peaches").
//     (Can be changed later to case-insensitive if requested.)
//
// WHERE THE PROGRAM LOOKS FOR THE FILE (IMPORTANT):
//   - The program looks in the *current working directory* at runtime.
//   - Choose ONE of these setups and stick to it:
//       A) Put the file in the *project root* and set
//          Project Properties → Debugging → Working Directory = $(ProjectDir)
//       B) Keep the file in the *output folder* (x64\Debug or x64\Release) and set
//          Working Directory = $(OutDir)
//   - (Belt & Suspenders) Auto-copy on build so Debug/Release always have the file:
//          Project → Properties → Build Events → Post-Build Event → Command Line:
//              xcopy /Y /D "$(ProjectDir)CS210_Project_Three_Input_File.txt" "$(OutDir)"
//
// QUICK TEST CHECKS AFTER LAUNCH:
//   - It should immediately create "frequency.dat" in the working directory.
//   - Option 1: "Zucchini" → 10; "Cranberries" → 10; "Limes" → 1 (for the provided list).
//   - Option 2/3: counts & histogram match the expected list you were given.
//
// TROUBLESHOOTING (don’t guess—measure):
//   - Set kProbeAtStartup = true (below) to print the *actual* CWD and whether
//     the input file is FOUND/NOT FOUND at runtime. Turn it off before submitting.
//
// CODE ORGANIZATION NOTES:
//   - main.cpp: UI + file/WD probe + simple input sanitizing.
//   - ItemTracker.{h,cpp}: data layer (map<string,int> + I/O). No UI code in there.
//
// STYLE / RUBRIC NOTES:
//   - Readable names, small functions, inline comments explain *why* not just *what*.
//   - No dynamic memory, no raw new/delete. STL only.
//   - Defensive error messages for missing input and failed writes.
//
// ===============================================================

#include <iostream>
#include <limits>
#include <algorithm>   // std::find_if
#include <cctype>      // std::isspace
#include <fstream>     // file probe
#include <string>

#ifdef _WIN32
#include <direct.h>  // _getcwd  (MSVC)
#include <limits.h>  // _MAX_PATH
#else
#include <unistd.h>  // getcwd   (POSIX)
#endif

#include "ItemTracker.h"

// ===== CONFIG FLAGS =====
// Relative filename (do not add paths; let the working directory do its job)
static const char* kInputPath = "CS210_Project_Three_Input_File.txt";

// When true, prints the current working directory and whether the input file is visible.
// Turn OFF (false) for your final submission to keep output clean.
static const bool  kProbeAtStartup = true;


// Debug probe: show where the program is *actually* running and if the file is visible there.
void ProbeWorkingDirectory() {
    if (!kProbeAtStartup) return;

#ifdef _WIN32
    char cwdBuf[_MAX_PATH];
    if (_getcwd(cwdBuf, _MAX_PATH)) {
        std::cout << "CWD: " << cwdBuf << "\n";
    }
    else {
        std::cout << "CWD: (unable to determine)\n";
    }
#else
    char cwdBuf[4096];
    if (getcwd(cwdBuf, sizeof(cwdBuf))) {
        std::cout << "CWD: " << cwdBuf << "\n";
    }
    else {
        std::cout << "CWD: (unable to determine)\n";
    }
#endif

    std::ifstream test(kInputPath);
    std::cout << "Looking for '" << kInputPath << "': "
        << (test.good() ? "FOUND" : "NOT FOUND") << "\n";
    // Note: If NOT FOUND, fix your Working Directory setting or move/copy the file accordingly.
}


// UI: prints the main menu each loop.
void printMenu() {
    std::cout << "\n===== Corner Grocer Item Tracker =====\n"
        << "1. Look up frequency for a specific item\n"
        << "2. Print frequency list (item count)\n"
        << "3. Print histogram\n"
        << "4. Exit\n"
        << "Select an option (1-4): ";
}


// UI: robustly get a valid menu choice (filters non-numeric input and OOR values).
int getMenuChoice() {
    int choice;
    while (true) {
        if (std::cin >> choice) {
            if (choice >= 1 && choice <= 4) return choice;
            std::cout << "Please enter a number 1–4: ";
        }
        else {
            // If the user types junk (letters, etc.), clear and retry without crashing.
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number 1–4: ";
        }
    }
}


// UI: safely read a full line (after a previous formatted extract).
// We intentionally flush the leftover newline before getline().
std::string getLineSafe(const std::string& prompt) {
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover newline
    std::string line;
    std::getline(std::cin, line);
    return line;
}


int main() {
    // 1) (Optional) Show where we’re running and if the input file is visible there.
    ProbeWorkingDirectory();

    // 2) Data layer: owns the frequency map and file I/O.
    ItemTracker tracker;

    // 3) Build frequencies from the input file *once* at startup.
    //    If you see this error at runtime:
    //      - Your Working Directory is wrong, or
    //      - The file name is misspelled / double extension (…txt.txt), or
    //      - The file isn’t in the folder the program is running from.
    if (!tracker.loadFromFile(kInputPath)) {
        std::cerr << "ERROR: Could not open input file '" << kInputPath << "'.\n"
            << "Make sure it exists in the working directory and try again.\n";
        return 1; // Non-zero exit → launch failed (expected by rubric for error handling).
    }

    // 4) Backup immediately: write frequency.dat without user involvement.
    //    This is a simple text file: each line is "Item Count".
    if (!tracker.saveFrequencyDat("frequency.dat")) {
        // Non-fatal: we can still continue with the menu if backup fails.
        std::cerr << "WARNING: Could not write 'frequency.dat'. Continuing without backup.\n";
    }

    // 5) Menu loop: simple state machine; each branch is pure output/no side effects except I/O.
    while (true) {
        printMenu();
        int choice = getMenuChoice();

        if (choice == 1) {
            // ---- Option 1: Query a single item count ----
            std::string item = getLineSafe("Enter item to look up (exact match): ");

            // Trim leading/trailing whitespace so accidental spaces don’t yield false zeros.
            auto trim = [](std::string s) {
                auto is_not_space = [](unsigned char ch) { return !std::isspace(ch); };
                auto start = std::find_if(s.begin(), s.end(), is_not_space);
                if (start == s.end()) return std::string(); // all spaces
                auto end = std::find_if(s.rbegin(), s.rend(), is_not_space).base();
                return std::string(start, end);
                };
            item = trim(item);

            if (item.empty()) {
                std::cout << "No item entered.\n";
                continue; // back to menu
            }

            // Exact-match lookup (case-sensitive by design per assignment).
            int count = tracker.getCount(item);
            std::cout << item << " " << count << "\n";

        }
        else if (choice == 2) {
            // ---- Option 2: Print all items + counts (alphabetical) ----
            // ItemTracker returns a stable, sorted snapshot suitable for direct printing.
            auto all = tracker.getAllFrequenciesSorted();
            for (const auto& kv : all) {
                std::cout << kv.first << " " << kv.second << "\n";
            }

        }
        else if (choice == 3) {
            // ---- Option 3: Text histogram (one line per item) ----
            // Asterisks are intentionally plain text to satisfy rubric (no color dependencies).
            auto all = tracker.getAllFrequenciesSorted();
            for (const auto& kv : all) {
                std::cout << kv.first << " ";
                for (int i = 0; i < kv.second; ++i) std::cout << '*';
                std::cout << "\n";
            }

        }
        else if (choice == 4) {
            // ---- Option 4: Exit ----
            std::cout << "Exiting. Goodbye!\n";
            break;
        }
    }

    return 0;
}
