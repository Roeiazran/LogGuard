#include "exercises.hpp"

#include <string>
#include <iostream>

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
    };


    class Owner {
    private:
        Tracer *t;

    public:

        Owner(const std::string& name): t{new Tracer{name}} {
            std::cout << "Owner construct: " << name << '\n';
        }

        ~Owner() {

            std::cout << "Owner Destroy" << '\n';
            delete this->t;
        }
    };

    void func(bool error) {

        Owner o = Owner{"O"};

        if (error) {
            return;
        }
    }
}

void runLifetime() {

    Tracer a = Tracer{"A"};
    Tracer b = Tracer{"B"};
    Tracer * e = nullptr;

    {
        std::cout << "enter inner scope" << '\n';
        Tracer c = Tracer{"C"};
        e = new Tracer{"E"};

        std::cout << "leave inner scope" << '\n';
    }

    Tracer d = Tracer{"D"};
    delete e;
    e = nullptr;

    std::cout << "func(true): early return;" << '\n';
    func(true);
    std::cout << "func(false);" << '\n';
    func(false);
}
