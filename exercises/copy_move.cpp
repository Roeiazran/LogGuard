#include "exercises.hpp"


#include <utility>
#include <cstddef>
#include <iostream>

namespace {

class Buffer {

    private:

    size_t _size;
    int *_data = nullptr;

    public:

    void set(size_t index, int value) {
        if (index < _size)
            _data[index] = value;
    }

    void print() {

        for (size_t i = 0; i < _size; i++) {
            std::cout << _data[i] << " ";
        }
        std::cout << "\n";
    }

    Buffer(size_t size) : _size{size}, _data{new int[size]{}} { }

    ~Buffer() {

        std::cout << "Destroy\n";
        delete[] _data;
    }

    Buffer(const Buffer& other){

        std::cout << "Copy Constructor\n";
        
        _size = other._size;
        _data = new int[_size];

        for (size_t i = 0; i < other._size; i++) {
            _data[i] = other._data[i];
        }
    }

    Buffer& operator=(const Buffer& other) {

        std::cout << "Copy Assignment Operator\n";

        if (this != &other) {
            int * newData = new int[other._size];

            for (size_t i = 0; i < other._size; i++) {
                newData[i] = other._data[i];
            }

            delete[] _data;
            _data = newData;
            _size = other._size;
        }

        return *this;
    }

    Buffer(Buffer&& other) noexcept {

        std::cout << "Move Constructor\n";

        _size = other._size;
        _data = other._data;
        other._size = 0;
        other._data = nullptr;
    }

    Buffer& operator=(Buffer&& other) noexcept {

        std::cout << "Move Assignment Operator\n";

        if (this != &other) {
            delete[] _data;

            _data = other._data;
            _size = other._size;

            other._data = nullptr;
            other._size = 0;
        }

        return *this;
    }
};

}

void runCopyMove() {

    Buffer a{3};
    a.set(0, 10);
    a.set(1, 20);
    a.set(2, 30);

    std::cout << "-- Buffer b = a;\n";
    Buffer b = a;

    // Deep copy: changing b must not change a.
    std::cout << "-- b.set(0, 99);\n";
    b.set(0, 99);
    std::cout << "a: ";
    a.print();
    std::cout << "b: ";
    b.print();

    Buffer c{5};
    std::cout << "-- c = b;\n";
    c = b;
    std::cout << "b: ";
    b.print();
    std::cout << "c: ";
    c.print();

    // Self-assignment through a reference: c must keep its values.
    std::cout << "-- c = sameAsC;\n";
    const Buffer& sameAsC = c;
    c = sameAsC;
    std::cout << "c: ";
    c.print();

    // std::move is only a cast: no constructor or assignment runs here, and b keeps its data.
    std::cout << "-- Buffer&& ref = std::move(b);\n";
    Buffer&& ref = std::move(b);
    std::cout << "b: ";
    b.print();

    // The move constructor is what takes the data. ref is a name for b, so b is now empty.
    std::cout << "-- Buffer d = std::move(ref);\n";
    Buffer d = std::move(ref);
    std::cout << "b: ";
    b.print();
    std::cout << "d: ";
    d.print();

    std::cout << "-- c = std::move(a);\n";
    c = std::move(a);
    std::cout << "a: ";
    a.print();
    std::cout << "c: ";
    c.print();

    std::cout << "-- end of scope\n";
}
