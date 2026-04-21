// src.hpp - pylist implementing Python-like nested lists with reference semantics
#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <memory>
#include <variant>
#include <vector>

class pylist {
    using List = std::vector<pylist>;
    using ListPtr = std::shared_ptr<List>;

    // A pylist can be either an integer or a shared list
    std::variant<int, ListPtr> data;

    static void print_list(std::ostream &os, const List &lst) {
        os << '[';
        for (size_t i = 0; i < lst.size(); ++i) {
            if (i) os << ", ";
            os << lst[i];
        }
        os << ']';
    }

public:
    // Construct an empty list by default
    pylist() : data(std::make_shared<List>()) {}
    // Construct from int (scalar)
    pylist(int x) : data(x) {}

    // Copy/assign are default; for list type, ListPtr sharing gives reference semantics
    pylist(const pylist &) = default;
    pylist &operator=(const pylist &) = default;

    // Assign from int to turn this into a scalar
    pylist &operator=(int x) {
        data = x;
        return *this;
    }

    // Append int to this list
    void append(int x) {
        List &lst = *std::get<ListPtr>(data);
        lst.emplace_back(pylist(x));
    }

    // Append pylist (either scalar or list) sharing nested lists by reference
    void append(const pylist &x) {
        List &lst = *std::get<ListPtr>(data);
        lst.emplace_back(x);
    }

    // Pop last element and return it
    pylist pop() {
        List &lst = *std::get<ListPtr>(data);
        pylist res = lst.back();
        lst.pop_back();
        return res;
    }

    // Index access (non-const and const)
    pylist &operator[](size_t i) {
        List &lst = *std::get<ListPtr>(data);
        return lst[i];
    }
    const pylist &operator[](size_t i) const {
        const List &lst = *std::get<ListPtr>(data);
        return lst[i];
    }

    // Implicit convert to int when holding an integer (used in arithmetic contexts)
    operator int() const {
        return std::get<int>(data);
    }

    // Stream output: if scalar print number; if list print with brackets
    friend std::ostream &operator<<(std::ostream &os, const pylist &v) {
        if (std::holds_alternative<int>(v.data)) {
            os << std::get<int>(v.data);
        } else {
            const List &lst = *std::get<ListPtr>(v.data);
            print_list(os, lst);
        }
        return os;
    }
};

#endif // PYLIST_H
