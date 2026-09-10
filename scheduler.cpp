// =====================================================================
//  ADS103  --  Priority-queue event scheduler.
//
//  A small practical system showing a data structure solving a real game
//  problem: "whose turn is next, and what event fires when?" Events are
//  ordered by their scheduled time in a binary min-heap, so the next
//  event to process is always O(log n) to retrieve.
//
//  Models a classic roguelike "energy" turn system: faster actors act
//  more often because their actions cost less time.
//
//  Build:  g++ -std=c++17 -O2 scheduler.cpp -o scheduler
//  Run:    ./scheduler
// =====================================================================
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>

// ---------------------------------------------------------------------
//  A generic min-heap priority queue keyed by an integer "time".
// ---------------------------------------------------------------------
template <typename T>
class PriorityQueue {
    struct Item { long long key; T value; };
    std::vector<Item> heap_;

    void sift_up(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (heap_[i].key < heap_[parent].key) { std::swap(heap_[i], heap_[parent]); i = parent; }
            else break;
        }
    }
    void sift_down(size_t i) {
        size_t n = heap_.size();
        while (true) {
            size_t l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            if (l < n && heap_[l].key < heap_[smallest].key) smallest = l;
            if (r < n && heap_[r].key < heap_[smallest].key) smallest = r;
            if (smallest == i) break;
            std::swap(heap_[i], heap_[smallest]); i = smallest;
        }
    }
public:
    bool empty() const { return heap_.empty(); }
    size_t size() const { return heap_.size(); }

    void push(long long key, const T& value) {
        heap_.push_back({key, value});
        sift_up(heap_.size() - 1);
    }
    long long peek_key() const {
        if (heap_.empty()) throw std::underflow_error("peek empty queue");
        return heap_[0].key;
    }
    T pop() {
        if (heap_.empty()) throw std::underflow_error("pop empty queue");
        T top = heap_[0].value;
        heap_[0] = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) sift_down(0);
        return top;
    }
};

// ---------------------------------------------------------------------
//  Domain: actors that take turns in a shared timeline.
// ---------------------------------------------------------------------
struct Actor {
    std::string name;
    int action_cost;   // lower cost = acts more often (faster)
};

int main() {
    // Faster actors have a lower action cost, so they resurface sooner.
    std::vector<Actor> actors = {
        {"Player",  10},
        {"Goblin",  12},
        {"Rat",      6},
        {"Golem",   20},
    };

    // Schedule each actor's first turn at its own cost.
    PriorityQueue<Actor> timeline;
    for (const Actor& a : actors) timeline.push(a.action_cost, a);

    std::cout << "Turn order over a shared timeline (lower cost = acts more often):\n\n";
    std::cout << "  time | actor\n";
    std::cout << "  -----+---------\n";

    const long long END_TIME = 60;
    int turns = 0;
    while (!timeline.empty() && timeline.peek_key() <= END_TIME) {
        long long now = timeline.peek_key();
        Actor actor = timeline.pop();
        std::cout << "  " << (now < 10 ? " " : "") << now << "  | " << actor.name << "\n";
        // Reschedule this actor's next turn.
        timeline.push(now + actor.action_cost, actor);
        if (++turns > 40) break;   // safety cap
    }

    std::cout << "\nOver " << END_TIME << " time units the Rat (cost 6) acts most often,\n"
              << "the Golem (cost 20) least -- all driven by one min-heap.\n";
    return 0;
}
