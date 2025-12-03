#include <iostream>
#include <stdexcept>

class DynamicArray {
private:
    int* data;
    int size;

public:
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw std::invalid_argument("Size must be greater than 0");
        }
        data = new int[size]();
    }

    ~DynamicArray() {
        delete[] data;
    }

    void print() const {
        std::cout << "Array elements: ";
        for (int i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }

    void setValue(int index, int value) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        data[index] = value;
    }

    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        
        return data[index];
    }

    void pushBack(int value) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Value must be between -100 and 100 inclusive");
        }

        int newSize = size + 1;
        int* newData = new int[newSize];

        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData;
        size = newSize;
    }

    DynamicArray& add(const DynamicArray& other) {
        int minSize = (size < other.size) ? size : other.size;
        
        for (int i = 0; i < minSize; ++i) {
            data[i] = data[i] + other.data[i];
        }
    }

    int getSize() const {
        return size;
    }
};

int main() {
    
}