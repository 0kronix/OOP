#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>

using namespace std;

class DynamicArray {
private:
    int* data;
    int size;

public:
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw invalid_argument("Size must be greater than 0");
        }
        data = new int[size]();
    }

    ~DynamicArray() {
        delete[] data;
    }

    virtual void print() const {
        cout << "Array elements: " << data[0];
        for (int i = 1; i < size; ++i) {
            cout << " " << data[i];
        }
        cout << endl;
    }

    void setValue(int index, int value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        data[index] = value;
    }

    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        
        return data[index];
    }

    void pushBack(int value) {
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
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
        return *this;
    }

    int getSize() const {
        return size;
    }
};

int main() {
    
    
    return 0;
}