#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <vector>

class EnhancedArray : public DynamicArray {
public:
    EnhancedArray(int arraySize) : DynamicArray(arraySize) {}
    
    double getAverage() const {
        if (getSize() == 0) {
            throw std::runtime_error("Cannot calculate average of empty array");
        }
        
        double sum = 0;
        for (int i = 0; i < getSize(); ++i) {
            sum += getValue(i);
        }
        return sum / getSize();
    }
    
    double getMedian() const {
        int arraySize = getSize();
        if (arraySize == 0) {
            throw std::runtime_error("Cannot calculate median of empty array");
        }
        
        std::vector<int> sortedArray;
        for (int i = 0; i < arraySize; ++i) {
            sortedArray.push_back(getValue(i));
        }
        
        std::sort(sortedArray.begin(), sortedArray.end());
        
        if (arraySize % 2 == 1) {
            return sortedArray[arraySize / 2];
        } else {
            int mid = arraySize / 2;
            return (sortedArray[mid - 1] + sortedArray[mid]) / 2.0;
        }
    }
    
    int getMin() const {
        if (getSize() == 0) {
            throw std::runtime_error("Cannot find min of empty array");
        }
        
        int minVal = getValue(0);
        for (int i = 1; i < getSize(); ++i) {
            if (getValue(i) < minVal) {
                minVal = getValue(i);
            }
        }
        return minVal;
    }
    
    int getMax() const {
        if (getSize() == 0) {
            throw std::runtime_error("Cannot find max of empty array");
        }
        
        int maxVal = getValue(0);
        for (int i = 1; i < getSize(); ++i) {
            if (getValue(i) > maxVal) {
                maxVal = getValue(i);
            }
        }
        return maxVal;
    }
};

int main() {
    return 0;
}