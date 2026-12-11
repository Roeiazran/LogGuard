#include "exercises.hpp"

#include <iostream>
#include <memory>
#include <string>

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

    // A parent owns its child (shared_ptr). The child only refers back to its parent (weak_ptr).
    //
    // If parent were also a shared_ptr, the two nodes would own each other. When the function ends, each
    // use_count would drop from 2 to 1 and never reach 0: no destructor would run, and both nodes would leak.
    // A weak_ptr doesn't raise use_count, so it breaks the cycle.
    struct Node {
        std::string name;
        std::shared_ptr<Node> child;
        std::weak_ptr<Node> parent;

        Node(const std::string& nodeName) : name{nodeName} {
            std::cout << "Construct: " << name << '\n';
        }

        ~Node() {
            std::cout << "Destroy: " << name << '\n';
        }
    };

    void showUseCount() {
        std::cout << "-- use_count\n";
        std::shared_ptr<Tracer> first = std::make_shared<Tracer>("S");
        std::cout << "before the copy: " << first.use_count() << '\n';
        {
            std::shared_ptr<Tracer> second = first;
            std::cout << "inside the block: " << first.use_count() << '\n';
        }
        std::cout << "after the block: " << first.use_count() << '\n';
    }

    void showCycleBroken() {
        std::cout << "-- parent and child\n";
        std::shared_ptr<Node> parent = std::make_shared<Node>("parent");
        std::shared_ptr<Node> child = std::make_shared<Node>("child");

        parent->child = child;
        child->parent = parent;

        std::cout << "parent use_count: " << parent.use_count() << '\n';
        std::cout << "child use_count: " << child.use_count() << '\n';

        // Use the link back to the parent through lock().
        if (std::shared_ptr<Node> p = child->parent.lock()) {
            std::cout << "child's parent is " << p->name << '\n';
        }
    }

    void showLock() {
        std::cout << "-- weak_ptr::lock\n";
        std::shared_ptr<Tracer> owner = std::make_shared<Tracer>("W");
        std::weak_ptr<Tracer> weak = owner;
        std::cout << "before lock: " << owner.use_count() << '\n';

        if (std::shared_ptr<Tracer> locked = weak.lock()) {
            // locked is a second owner, so the object can't be destroyed while we use it.
            std::cout << "during lock: " << owner.use_count() << '\n';
        }
        std::cout << "after lock: " << owner.use_count() << '\n';

        owner.reset();
        std::shared_ptr<Tracer> gone = weak.lock();
        std::cout << "lock after destruction is " << (gone == nullptr ? "empty" : "not empty") << '\n';
    }
}

void runSharedOwnership() {

    showUseCount();
    showCycleBroken();
    showLock();
}
