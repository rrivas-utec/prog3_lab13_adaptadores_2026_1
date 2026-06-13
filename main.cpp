#include <iostream>

#include "queue_utec.h"
#include "stack_utec.h"
#include <vector>
#include <thread>
#include <deque>
#include <list>

void ejemplo_1() {
    utec::stack<int> s1;
    s1.push(1);
    s1.push(2);
    s1.push(3);
    while (!s1.empty()) {
        std::cout << s1.top() << std::endl;
        s1.pop();
    }
}

struct Point {
    explicit Point(int x=0, int y=0) : x(x), y(y) {}
    int x;
    int y;
};

void ejemplo_2() {
    utec::stack<Point, std::vector<Point>> s1;
    s1.emplace(10, 20);
    s1.emplace(2, 3);
    s1.push(Point(20, 10));
    while (!s1.empty()) {
        std::cout << s1.top().x  << "," << s1.top().y << std::endl;
        s1.pop();
    }
}

void ejemplo_3() {
    utec::stack<Point, std::list<Point>> s1;
    s1.emplace(10, 20);
    s1.emplace(2, 3);
    s1.push(Point(20, 10));
    while (!s1.empty()) {
        std::cout << s1.top().x  << "," << s1.top().y << std::endl;
        s1.pop();
    }
}

void ejemplo_4() {
    utec::queue<int> q1;
    q1.push(10);
    q1.push(20);
    q1.push(30);
    q1.push(40);
    while (!q1.empty()) {
        std::cout << q1.front() << "," << q1.back() << std::endl;
        q1.pop();
    }
}

void ejemplo_5() {
    utec::queue<int, std::list<int>> q1;
    q1.push(10);
    q1.push(20);
    q1.push(30);
    q1.push(40);
    while (!q1.empty()) {
        std::cout << q1.front() << "," << q1.back() << std::endl;
        q1.pop();
    }
}

void producer(utec::concurrency::queue<int>& q) {
    for (int i = 0; i < 10; i++) {
        q.push(i);
    }
    q.finish();
}

void consumer(utec::concurrency::queue<int>& q) {
    int value = 0;
    while (q.pop(value)) {
        std::cout << value << std::endl;
    }
}

void ejemplo_6() {
    utec::concurrency::queue<int> q1;
    std::thread t_producer(producer, std::ref(q1));
    std::thread t_consumer(consumer, std::ref(q1));
    t_producer.join();
    t_consumer.join();
    std::cout << "Fin del proceso";

}

int main() {
    // ejemplo_4();
    ejemplo_6()
    ;
}