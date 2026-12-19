#include "exercises.hpp"
#include "analyzer.hpp"

#include <memory>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace {

    class AlertRule {
        public:
        virtual bool shouldAlert(const Analyzer& analyzer) const = 0;
        // Virtual: deleting a derived rule through an AlertRule pointer runs the
        // derived destructor first. Without virtual, the derived destructor is
        // skipped, causing undefined behavior.
        virtual ~AlertRule() {
            std::cout << "~AlertRule\n";
        };
    };

    class ErrorRatioRule : public AlertRule {

        public:
        bool shouldAlert(const Analyzer& analyzer) const override {
            
            std::size_t total = analyzer.getTotal();

            if (total == 0) return false;
            std::size_t errors = analyzer.getCount(Severity::Error);

            return errors >= total * 0.5; 
        }
    };


    class MalformedCountRule : public AlertRule {

        private:
        std::size_t _threshold = 0;
        
        public:
        explicit MalformedCountRule(std::size_t threshold) : _threshold{threshold} {} 

        ~MalformedCountRule() {
            std::cout << "MalformedCountRule\n";
        }

        bool shouldAlert(const Analyzer& analyzer) const override {
            
            std::size_t malformed = analyzer.getMalformed();
            return malformed >= _threshold;
        }
    };


    void report(const AlertRule& rule, const Analyzer& analyzer) {
        std::cout << "Alert: " << (rule.shouldAlert(analyzer) ? "yes" : "no") << '\n';
    }

    class SimpleRule {

        public:
        virtual std::string describe() const {
            return "simple rule: never alerts";
        }
        
        virtual ~SimpleRule() = default;
    };

    class ErrorLimitRule : public SimpleRule {

        private:
        std::size_t _limit = 0;

        public:
        explicit ErrorLimitRule(std::size_t limit) : _limit{limit} {}

        std::string describe() const override {
            return "error limit rule: alerts at " + std::to_string(_limit) + " ERROR";
        }
    };

    // Object slicing: passing an ErrorLimitRule by value copies only its
    // SimpleRule part into `obj`. The derived part (_limit and the override of
    // describe) is "sliced off". `obj` is a real SimpleRule object, so its
    // dynamic type is SimpleRule and the virtual call runs SimpleRule::describe.
    // Virtual dispatch only reaches the derived override through a reference or
    // a pointer, as in printByReference. To avoid slicing, pass polymorphic
    // objects by reference or pointer, or make the base abstract so a by-value
    // parameter does not compile (as with AlertRule).
    void printByValue(const SimpleRule obj) {

        std::cout << "By value: " << obj.describe() << '\n';
    }

    void printByReference(const SimpleRule& obj) {

        std::cout << "By reference: " << obj.describe() << '\n';
    }


    class ErrorRatioCheck {

        public:
        bool shouldAlert(const Analyzer& analyzer) const {

            std::size_t total = analyzer.getTotal();

            if (total == 0) return false;
            std::size_t errors = analyzer.getCount(Severity::Error);

            return errors >= total * 0.5;
        }
    };


    class MalformedCountCheck {

        private:
        std::size_t _threshold = 0;

        public:
        explicit MalformedCountCheck(std::size_t threshold) : _threshold{threshold} {}

        bool shouldAlert(const Analyzer& analyzer) const {
            return analyzer.getMalformed() >= _threshold;
        }
    };

  
    // Compile-time polymorphism: one reportT is generated per type T at compile
    // time; T needs no base class, only a shouldAlert(const Analyzer&) const member.
    // Named reportT, not report: an overload report(const T&) would be an exact
    // match for every rule and hide the virtual report(const AlertRule&) above.
    template <typename T>
    void reportT(const T& rule, const Analyzer& analyzer) {
        std::cout << "Alert: " << (rule.shouldAlert(analyzer) ? "yes" : "no") << '\n';
    }

}


void runPolymorphism() {

    
    Analyzer analyzer;
    analyzer.add(LogRecord{"ts", Severity::Error, "msg"});
    for (int i = 0; i < 3; ++i) {
        analyzer.add(LogRecord{"ts", Severity::Warning, "msg"});
    }
    for (int i = 0; i < 5; ++i) {
        analyzer.add(std::nullopt);
    }

    ErrorRatioRule errorRatio;
    MalformedCountRule malformedCount{2};

    std::cout << "Data: 1 ERROR, 3 WARN, 5 malformed\n"
              << "  1. ERROR ratio rule (ERROR >= half of all lines)\n"
              << "  2. Malformed count rule (malformed >= 2)\n"
              << "Choose a rule: ";

    int choice = 0;
    std::cin >> choice;

    // The rule is chosen at runtime; report() receives it as const AlertRule&.
    if (choice == 1) {
        report(errorRatio, analyzer);
    } else if (choice == 2) {
        report(malformedCount, analyzer);
    } else {
        std::cerr << "Unknown rule: " << choice << '\n';
    }

    {
        std::unique_ptr<AlertRule> a = std::make_unique<MalformedCountRule>(5);
        report(*a, analyzer);
        std::cout << "leaving scope\n";
    }

    std::cout << "-- Object slicing --" << '\n';

    ErrorLimitRule errorLimit{3};
    printByValue(errorLimit);
    printByReference(errorLimit);

    SimpleRule a = errorLimit;        // copy constructor: SimpleRule(const SimpleRule&)
    SimpleRule b;  b = errorLimit;    // copy assignment: SimpleRule::operator=(const SimpleRule&)
    std::vector<SimpleRule> v;
    v.push_back(errorLimit);          // stored as SimpleRule

    std::cout << "Copy constructed: " << a.describe() << '\n'
              << "Copy assigned: " << b.describe() << '\n'
              << "Stored in vector: " << v[0].describe() << '\n';


    std::cout << "-- Compile-time polymorphism --" << '\n';

    ErrorRatioCheck errorRatioCheck;
    MalformedCountCheck malformedCountCheck{2};

    // T is deduced from the argument: two calls, two instantiations,
    // reportT<ErrorRatioCheck> and reportT<MalformedCountCheck>.
    std::cout << "ERROR ratio check:     ";
    reportT(errorRatioCheck, analyzer);
    std::cout << "Malformed count check: ";
    reportT(malformedCountCheck, analyzer);

}
