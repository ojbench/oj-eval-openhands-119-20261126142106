#include "src.hpp"
#include <vector>
#include <iostream>

void test1() {
    std::cout << "=== Test 1: Basic sample ===" << std::endl;
    LinearScanRegisterAllocator allocator(2);
    std::vector<LiveInterval> intervalList;
    LiveInterval interval;
    interval.startpoint = 1; interval.endpoint = 4; intervalList.push_back(interval);
    interval.startpoint = 2; interval.endpoint = 5; intervalList.push_back(interval);
    interval.startpoint = 3; interval.endpoint = 9; intervalList.push_back(interval);
    interval.startpoint = 5; interval.endpoint = 8; intervalList.push_back(interval);
    interval.startpoint = 6; interval.endpoint = 7; intervalList.push_back(interval);
    allocator.linearScanRegisterAllocate(intervalList);
    for (int i = 0; i < intervalList.size(); i++)
        std::cout << "interval " << i+1 << ": " << intervalList[i].location->show() << "\n";
}

void test2() {
    std::cout << "\n=== Test 2: Location classes ===" << std::endl;
    Location* p = new Register(42);
    std::cout << p->show() << "\n";
    std::cout << p->getId() << "\n";
    delete p;
    p = new StackSlot();
    std::cout << p->show() << "\n";
    std::cout << p->getId() << "\n";
    delete p;
}

void test3() {
    std::cout << "\n=== Test 3: Single register, no spill ===" << std::endl;
    LinearScanRegisterAllocator allocator(1);
    std::vector<LiveInterval> intervalList;
    LiveInterval interval;
    interval.startpoint = 1; interval.endpoint = 3; intervalList.push_back(interval);
    interval.startpoint = 4; interval.endpoint = 6; intervalList.push_back(interval);
    allocator.linearScanRegisterAllocate(intervalList);
    for (int i = 0; i < intervalList.size(); i++)
        std::cout << "interval " << i+1 << ": " << intervalList[i].location->show() << "\n";
}

void test4() {
    std::cout << "\n=== Test 4: Single register, with spill ===" << std::endl;
    LinearScanRegisterAllocator allocator(1);
    std::vector<LiveInterval> intervalList;
    LiveInterval interval;
    interval.startpoint = 1; interval.endpoint = 5; intervalList.push_back(interval);
    interval.startpoint = 2; interval.endpoint = 3; intervalList.push_back(interval);
    allocator.linearScanRegisterAllocate(intervalList);
    for (int i = 0; i < intervalList.size(); i++)
        std::cout << "interval " << i+1 << ": " << intervalList[i].location->show() << "\n";
}

void test5() {
    std::cout << "\n=== Test 5: Many registers, no spill ===" << std::endl;
    LinearScanRegisterAllocator allocator(3);
    std::vector<LiveInterval> intervalList;
    LiveInterval interval;
    interval.startpoint = 1; interval.endpoint = 2; intervalList.push_back(interval);
    interval.startpoint = 3; interval.endpoint = 4; intervalList.push_back(interval);
    interval.startpoint = 5; interval.endpoint = 6; intervalList.push_back(interval);
    allocator.linearScanRegisterAllocate(intervalList);
    for (int i = 0; i < intervalList.size(); i++)
        std::cout << "interval " << i+1 << ": " << intervalList[i].location->show() << "\n";
}

void test6() {
    std::cout << "\n=== Test 6: Spill and reuse ===" << std::endl;
    LinearScanRegisterAllocator allocator(2);
    std::vector<LiveInterval> intervalList;
    LiveInterval interval;
    // All overlap - need to spill one
    interval.startpoint = 1; interval.endpoint = 10; intervalList.push_back(interval);
    interval.startpoint = 2; interval.endpoint = 9; intervalList.push_back(interval);
    interval.startpoint = 3; interval.endpoint = 8; intervalList.push_back(interval);
    allocator.linearScanRegisterAllocate(intervalList);
    for (int i = 0; i < intervalList.size(); i++)
        std::cout << "interval " << i+1 << ": " << intervalList[i].location->show() << "\n";
}

int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    return 0;
}
