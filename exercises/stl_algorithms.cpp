#include "exercises.hpp"
#include "parser.hpp"


#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <cstddef>
#include <iostream>


namespace {
    void printRecords(const std::vector<LogRecord>& records) {

        for (const LogRecord& record : records) {

            std::cout << "Timestamp: " << record.timestamp << ", "
            << "Severity: " << valueBySeverity(record.severity) << ", "
            << "Message: " << record.message << '\n';
        }
    }

    void testVector(std::vector<int>& vec) {

        for (int i = 0; i < 20; i++) {
            auto oldAddress = vec.data();

            vec.push_back(i);
            std::cout << "At iteration: " << i << 
            " Size: " << vec.size() << 
            " Capacity: " << vec.capacity() << '\n';

            if (oldAddress != vec.data()) {
                std::cout << " The array has moved to: " << static_cast<const void*>(vec.data()) << '\n';
            }
        }
    }
}

void runStlAlgorithms() {
    std::vector<LogRecord> records = {
        { "2026-11-29T10:30:01", Severity::Error, "Connection failed" },
        { "2026-11-29T10:20:01", Severity::Warning, "Connection failed" },
        { "2026-11-29T10:25:01", Severity::Warning, "High CPU usage" },
        { "2026-11-29T10:29:01", Severity::Info, "Connection failed" },
        { "2026-11-29T10:29:01", Severity::Info, "Severity is high" },
        { "2026-11-29T10:29:01", Severity::Error, "Connection lost" },
    };

    auto errorCount = std::count_if(
        records.begin(), 
        records.end(),
        [] (const LogRecord& r) -> bool {
            return r.severity == Severity::Error;
        }
    );

    std::cout << "The records have: " << errorCount << " ERROR records" << '\n';


    std::string word = "lost";

    auto it = std::find_if(
        records.begin(),
        records.end(),
        [word] (const LogRecord& record) -> bool {
            return record.message.find(word) != std::string::npos;
        }
    );

    if (it != records.end()) {
        std::cout << "Record found with a message: " << it->message << '\n';
    } else {
        std::cout << "No matching record was found" << '\n';
    }


    std::sort(
        records.begin(),
        records.end(),
        [] (const LogRecord& a, const LogRecord& b) -> bool {
            return a.timestamp < b.timestamp;
        }
    );

    std::cout << "Sorted by timestamp" << '\n';
    printRecords(records);

    std::sort(
        records.begin(),
        records.end(),
        [] (const LogRecord& a, const LogRecord& b) -> bool {
            
            // Enum class values can be compared with <
            if (a.severity != b.severity) {
                return a.severity < b.severity;
            }
            return a.timestamp < b.timestamp;
        }
    );

    std::cout << "Sorted by severity, using timestamp as a tie breaker" << '\n';
    printRecords(records);


    std::map<std::string, std::size_t> messageCounts;

    for (const LogRecord& record : records) {
        messageCounts[record.message]++;
    }

    std::cout << "Map values:" << '\n';
    // Messages print alphabetically
    for (const auto& [message, count] : messageCounts) {
        std::cout << "Message: " << message << " Count: " << count << '\n';
    }

    std::vector<int> vec;
    testVector(vec);

    vec.clear(); // Clear doesn't shrink the capacity back to 0.
    vec.reserve(20); // Same: capacity is 32 and reserve doesn't shrinks it.
    testVector(vec);


    std::vector<int> vec2;
    vec2.reserve(20);
    testVector(vec2);


    // Invalidation:
    // vec.insert(vec.begin() + 2, 40);   // Invalidates all iterators and references to vec.
    // vec.resize(3);       // Invalidates the removed elements.     

    std::vector<int> vec3;
    vec3.push_back(10);
    int& first = vec3[0];
    vec3.push_back(20);
    // First refers to freed memory.

}