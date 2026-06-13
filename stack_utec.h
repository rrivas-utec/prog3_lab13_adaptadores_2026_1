//
// Created by rrivas on 11/06/2026.
//

#ifndef PROG3_LAB13_ADAPTADORES_2026_1_STACK_UTEC_H
#define PROG3_LAB13_ADAPTADORES_2026_1_STACK_UTEC_H

#include <deque>
#include <iterator>
#include <algorithm>

namespace utec {
    template <class T, class ContainerType=std::deque<T>>
    class stack {
    public:
        // Constructores
        stack() = default;
        explicit stack(ContainerType container): cnt(std::move(container)) { }
        template <class InputIterator>
        stack(InputIterator start, InputIterator stop) {
            std::copy(start, stop, std::back_inserter(cnt));
        }
        // Metodos
        size_t size() { return cnt.size(); }
        T top() { return cnt.back(); }
        bool empty() { return cnt.empty(); }
        void push(T x) { cnt.push_back(x); }
        template <class ... Args>
        void emplace(Args...args) {
            cnt.emplace_back(args...);
        }
        void pop() { cnt.pop_back(); }
    private:
        ContainerType cnt;
    };

}

#endif //PROG3_LAB13_ADAPTADORES_2026_1_STACK_UTEC_H