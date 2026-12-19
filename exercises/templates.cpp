#include "exercises.hpp"
#include "parser.hpp"

#include <cstddef>
#include <iostream>
#include <map>
#include <string>


namespace {

    // Function template: works for any T that supports <.
    template <typename T>
    const T& largerOf(const T& a, const T& b) {
        return (a < b) ? b : a;
    }


    // Class template: counts occurrences of any key type that std::map accepts.
    template <typename Key>
    class Counter {

        private:
        std::map<Key, std::size_t> _counts;

        public:
        void add(const Key& key) {
            ++_counts[key];
        }

        std::size_t count(const Key& key) const {
            auto it = _counts.find(key);
            return it == _counts.end() ? 0 : it->second;
        }
    };

}

void runTemplates() {

    std::cout << "-- Function template --\n";
    std::cout << "largerOf(3, 7): " << largerOf(3, 7) << '\n';                  // T = int
    std::cout << "largerOf(apple, pear): "
              << largerOf(std::string{"apple"}, std::string{"pear"}) << '\n';  // T = std::string
    // largerOf(3, 7.5);  // Error: T deduced as int from 3 and as double from 7.5.
    std::cout << "largerOf<double>(3, 7.5): " << largerOf<double>(3, 7.5) << '\n';  // T given explicitly


    std::cout << "\n-- Class template --\n";
    Counter<std::string> messages;     // Key = std::string
    messages.add("Connection failed");
    messages.add("Connection failed");
    messages.add("Disk full");
    std::cout << "\"Connection failed\": " << messages.count("Connection failed") << '\n';

    Counter<Severity> severities;      // Key = Severity
    severities.add(Severity::Error);
    severities.add(Severity::Warning);
    severities.add(Severity::Error);
    std::cout << "ERROR: " << severities.count(Severity::Error) << '\n'
              << "INFO: " << severities.count(Severity::Info) << '\n';
}
