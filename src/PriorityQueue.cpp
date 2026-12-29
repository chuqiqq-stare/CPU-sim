#include "cpusim/PriorityQueue.hpp"
using namespace std;

const task& PriorityQueue::top()const{
    if(!empty()) return heap_[0];
    throw std::out_of_range("queue is empty");
}

void PriorityQueue::push(const task& t){
    heap_.push_back(t);
    siftUp(heap_.size() - 1);
}

task PriorityQueue::pop(){
    if (empty()) {
        throw std::out_of_range("priority queue is empty");
    }

    task result = heap_.front();
    if (heap_.size() == 1) {
        heap_.pop_back();
        return result;
    }

    heap_.front() = heap_.back();
    heap_.pop_back();
    siftDown(0);
    return result;
}

bool PriorityQueue::higher(const task& a, const task& b) const noexcept{
    return a < b;
}

void PriorityQueue::siftUp(std::size_t index){
    while (index > 0) {
        const std::size_t parent = (index - 1) / 2;
        if (!higher(heap_[index], heap_[parent])) break;

        swap(heap_[index], heap_[parent]);
        index = parent;
    }
}

void PriorityQueue::siftDown(std::size_t index){
    const size_t count = heap_.size();

    while (true) {
        const size_t left = index * 2 + 1;
        if (left >= count) {
            break; 
        }

        const size_t right = left + 1;
        size_t bestChild = left;

        if (right < count && higher(heap_[right], heap_[left])) {
            bestChild = right; // 右孩子优先级更高
        }

        if (!higher(heap_[bestChild], heap_[index])) {
            break;
        }

        swap(heap_[index], heap_[bestChild]);
        index = bestChild;
    }
}