#pragma once

#include "cpusim/task.hpp"
#include <bits/stdc++.h>
using namespace std;

class PriorityQueue {
public:
    PriorityQueue() = default;

    // 入队：把 t 追加到堆尾，然后向上调整维持堆序。
    // 时间复杂度 O(log n)。
    void push(const task& t);

    // 出队：返回并移除堆顶（最高优先级）。
    // 实现思路：取 heap_[0]；用 heap_.back() 填补堆顶；弹出尾部；再向下调整。
    // 时间复杂度 O(log n)。
    task pop();

    // 查看堆顶但不移除。
    // 空队列时抛 std::out_of_range。
    // 时间复杂度 O(1)。
    const task& top() const;

    // 判空。
    bool empty() const noexcept { return heap_.empty(); }

    // 元素个数。
    std::size_t size() const noexcept { return heap_.size(); }

private:
    // 堆的存储：heap_[0] 为堆顶，heap_[i] 的孩子为 2i+1 / 2i+2，父为 (i-1)/2。
    std::vector<task> heap_;

    // 比较 a 是否"高于" b —— 统一复用 Task 的比较语义，
    // 避免 tie-break 规则在 Task 与 PriorityQueue 两处漂移。
    bool higher(const task& a, const task& b) const noexcept;

    // 向上调整：index 处的元素可能与父节点违反堆序，向上冒泡到合适位置。
    void siftUp(std::size_t index);

    // 向下调整：index 处的元素可能与孩子违反堆序，向下沉到合适位置。
    void siftDown(std::size_t index);
};