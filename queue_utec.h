//
// Created by rrivas on 11/06/2026.
//

#ifndef PROG3_LAB13_ADAPTADORES_2026_1_QUEUE_UTEC_H
#define PROG3_LAB13_ADAPTADORES_2026_1_QUEUE_UTEC_H

#include <deque>
#include <iterator>
#include <algorithm>
#include <chrono>
#include <mutex>
#include <condition_variable>

template<class ContainerType>
concept PopFrontContainerConcept =
    requires(ContainerType cnt) {
        {cnt.pop_front()} -> std::same_as<void>;
    };

namespace utec {
    template <class T, PopFrontContainerConcept ContainerType = std::deque<T>>
    class queue {
    public:
        queue() = default;
        explicit queue(ContainerType &container): cnt(container) {}
        template <class InputIterator>
        queue(InputIterator start, InputIterator stop):cnt() {
            std::copy(start, stop, std::back_inserter(cnt));
        }

        size_t size() const { return cnt.size(); }
        bool empty() const { return cnt.empty(); }
        T back() const { return cnt.back(); }
        T front() const { return cnt.front(); }
        void push(T x) { cnt.push_back(x); }
        void pop() { cnt.pop_front(); }
        template <class ... Args>
        void emplace(Args... args) {
            cnt.emplace_back(args...);
        }
    private:
        ContainerType cnt;
    };

    namespace concurrency {
        template <class T, PopFrontContainerConcept ContainerType = std::deque<T>>
        class queue {
        public:
            queue() = default;
            explicit queue(ContainerType &container): cnt(container) {}
            template <class InputIterator>
            queue(InputIterator start, InputIterator stop):cnt() {
                std::copy(start, stop, std::back_inserter(cnt));
            }

            size_t size() const {
                std::lock_guard<std::mutex> lock(mtx);
                return cnt.size();
            }
            bool empty() const {
                std::lock_guard<std::mutex> lock(mtx);
                return cnt.empty();
            }
            bool pop(T& value) {
                // Bloquea la cola
                std::unique_lock<std::mutex> lock(mtx);
                // Mantiene la cola bloqueada si Predicado es verdadero
                // Sino duerme el hilo y desbloquea la cola
                cv.wait(lock, [this] {
                    return finished || !cnt.empty();
                });

                // MALA alternativa
                // while (!finished && cnt.empty()) {}

                // Verifica que la cola no este vacio sino retorna falso
                if (cnt.empty()) {
                    return false;
                }
                // Obtiene el valor
                value = std::move(cnt.front());
                // Hace el Pop
                cnt.pop_front();
                return true;
            }

            T back() const {
                std::lock_guard<std::mutex> lock(mtx);
                return cnt.back();
            }
            T front() const {
                std::lock_guard<std::mutex> lock(mtx);
                return cnt.front();
            }

            void finish() {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    finished = true;
                }
                cv.notify_all();
            }

            void restart() {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    finished = false;
                }
                cv.notify_all();
            }

            void push(T x) {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    cnt.push_back(x);
                }
                cv.notify_one();
            }
            template <class ... Args>
            void emplace(Args... args) {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    cnt.emplace_back(args...);
                }
                cv.notify_one();
            }
        private:
            ContainerType cnt;
            mutable std::mutex mtx;
            std::condition_variable cv;
            bool finished = false;
        };
    }
}


#endif //PROG3_LAB13_ADAPTADORES_2026_1_QUEUE_UTEC_H
