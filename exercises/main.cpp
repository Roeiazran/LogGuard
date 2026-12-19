#include "exercises.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>


int main() {

    while (true) {
        std::cout << "\nExercises:\n"
                  << "  1. Lifetime and RAII (M03)\n"
                  << "  2. Copy and move (M06)\n"
                  << "  3. Unique ownership (M06)\n"
                  << "  4. Shared ownership (M06)\n"
                  << "  5. STL algorithms (M07)\n"
                  << "  6. Polymorphism (M09)\n"
                  << "  7. Templates (M09)\n"
                  << "  0. Quit\n"
                  << "Choose an exercise: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                // End of input (Ctrl+D or a closed pipe): stop instead of looping forever.
                std::cout << '\n';
                return EXIT_SUCCESS;
            }
            // Not a number: clear the error state and discard the rest of the line.
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            runLifetime();
            break;
        case 2:
            runCopyMove();
            break;
        case 3:
            runUniqueOwnership();
            break;
        case 4:
            runSharedOwnership();
            break;
        case 5:
            runStlAlgorithms();
            break;
        case 6:
            runPolymorphism();
            break;
        case 7:
            runTemplates();
            break;
        case 0:
            return EXIT_SUCCESS;
        default:
            std::cerr << "Unknown exercise: " << choice << '\n';
            break;
        }
    }
}
