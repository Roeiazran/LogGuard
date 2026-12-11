#include "exercises.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace {

    class Tracer {
        private:
        const std::string _name;

        public:
        Tracer(const std::string& name) : _name{name} {
            std::cout << "Construct: " << _name << '\n';
        }

        ~Tracer() {
            std::cout << "Destroy: " << _name << '\n';
        }

        const std::string& name() const {
            return _name;
        }
    };

    // Borrows the object: it can use it, but doesn't own it or destroy it.
    void inspect(const Tracer& t) {
        std::cout << "inspect: using " << t.name() << '\n';
    }

    // Takes ownership: the object is destroyed when the parameter t is destroyed.
    void consume(std::unique_ptr<Tracer> t) {
        std::cout << "consume: now owns " << t->name() << '\n';
    }
}

void runUniqueOwnership() {

    std::cout << "-- first = make_unique\n";
    std::unique_ptr<Tracer> first = std::make_unique<Tracer>("A");

    std::cout << "-- second = std::move(first)\n";
    std::unique_ptr<Tracer> second = std::move(first);
    std::cout << "first is " << (first == nullptr ? "empty" : "not empty") << '\n';
    std::cout << "second is " << (second == nullptr ? "empty" : "not empty") << '\n';

    // Copying a unique_ptr doesn't compile:
    //   error: call to implicitly-deleted copy constructor of 'std::unique_ptr<Tracer>'
    // If it did, both pointers would own the same Tracer, and both would delete it (a double delete).
    // Deleting the copy constructor turns that bug into a compile error. Ownership can only be moved.
    // std::unique_ptr<Tracer> copy = second;

    std::cout << "-- inspect(*second)\n";
    inspect(*second);
    std::cout << "-- after inspect\n";

    std::cout << "-- consume(std::move(second))\n";
    consume(std::move(second));
    std::cout << "-- after consume\n";
    std::cout << "second is " << (second == nullptr ? "empty" : "not empty") << '\n';
}
