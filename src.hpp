#ifndef LINEARSCAN_HPP
#define LINEARSCAN_HPP

// don't include other headfiles
#include <string>
#include <vector>
#include <set>

class Location {
public:
    // return a string that represents the location
    virtual std::string show() const = 0;
    virtual int getId() const = 0;
};

class Register : public Location {
private:
    int regId;
public:
    Register(int rId) : regId(rId) {}
    virtual std::string show() const {
        return "reg" + std::to_string(regId);
    }
    virtual int getId() const {
        return regId;
    }
};

class StackSlot : public Location {
public:
    StackSlot() {}
    virtual std::string show() const {
        return "stack";
    }
    virtual int getId() const {
        return -1;
    }
};

struct LiveInterval {
    int startpoint;
    int endpoint;
    Location* location = nullptr;
};

class LinearScanRegisterAllocator {
private:
    int regNum;
    std::vector<LiveInterval*> active; // sorted by endpoint ascending
    std::vector<int> freeStack; // stack of free register IDs (FILO)
    int nextInitialReg; // next initial register ID to assign when stack is empty

    void expireOldIntervals(LiveInterval& i) {
        // Remove intervals from active whose endpoint < i.startpoint
        auto it = active.begin();
        while (it != active.end()) {
            if ((*it)->endpoint < i.startpoint) {
                // This interval has expired, free its register
                int regId = static_cast<Register*>((*it)->location)->getId();
                freeStack.push_back(regId);
                it = active.erase(it);
            } else {
                ++it;
            }
        }
    }

    // Returns true if current interval i was spilled (assigned to stack)
    bool spillAtInterval(LiveInterval& i) {
        // Find the interval with max endpoint in active ∪ {i}
        // Since active is sorted by endpoint ascending, the last element has max endpoint
        // If i's endpoint >= active.back()->endpoint, then i spills
        // Otherwise, active.back() spills and gets replaced by i
        
        if (active.empty() || i.endpoint >= active.back()->endpoint) {
            // Spill current interval
            i.location = new StackSlot();
            return true;
        } else {
            // Spill the one with max endpoint (last in active)
            LiveInterval* spilled = active.back();
            active.pop_back();
            
            // Give spilled interval's register to current interval
            int regId = static_cast<Register*>(spilled->location)->getId();
            spilled->location = new StackSlot();
            i.location = new Register(regId);
            return false;
        }
    }

    int allocateFreeRegister() {
        // FILO: prefer most recently freed register
        // But if freeStack is empty, use smallest initial ID
        if (!freeStack.empty()) {
            int regId = freeStack.back();
            freeStack.pop_back();
            return regId;
        }
        return nextInitialReg++;
    }

public:
    LinearScanRegisterAllocator(int regNum) : regNum(regNum), nextInitialReg(0) {
        // Initialize all registers as free (in order 0..regNum-1)
        for (int j = regNum - 1; j >= 0; --j) {
            freeStack.push_back(j);
        }
    }
    
    ~LinearScanRegisterAllocator() {
        // Clean up any allocated locations
        for (auto* interval : active) {
            delete interval->location;
        }
        active.clear();
    }

    void linearScanRegisterAllocate(std::vector<LiveInterval>& intervalList) {
        for (auto& interval : intervalList) {
            // Step 1: Expire old intervals
            expireOldIntervals(interval);
            
            // Step 2: Check if there are free registers
            if ((int)freeStack.size() > 0) {
                // Allocate a free register
                int regId = allocateFreeRegister();
                interval.location = new Register(regId);
                
                // Insert into active list maintaining sorted order by endpoint
                auto it = active.begin();
                while (it != active.end() && (*it)->endpoint < interval.endpoint) {
                    ++it;
                }
                active.insert(it, &interval);
            } else {
                // No free registers, need to spill
                bool selfSpilled = spillAtInterval(interval);
                
                // If not spilled, insert into active
                if (!selfSpilled) {
                    auto it = active.begin();
                    while (it != active.end() && (*it)->endpoint < interval.endpoint) {
                        ++it;
                    }
                    active.insert(it, &interval);
                }
            }
        }
    }
};

#endif
