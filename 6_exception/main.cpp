#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <chrono>
#include <ctime>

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
    try {
        DynamicArray arr1(-5);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        DynamicArray arr2(5);
        arr2.setValue(-1, 10);
    } catch (const out_of_range& e) {
        cout << "Caught out_of_range: " << e.what() << endl;
    }

    try {
        DynamicArray arr3(3);
        arr3.setValue(5, 10);
    } catch (const out_of_range& e) {
        cout << "Caught out_of_range: " << e.what() << endl;
    }

    try {
        DynamicArray arr4(5);
        arr4.setValue(0, -150);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        DynamicArray arr5(5);
        arr5.setValue(2, 200);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        DynamicArray arr6(5);
        arr6.setValue(0, 10);
        int value = arr6.getValue(10);
    } catch (const out_of_range& e) {
        cout << "Caught out_of_range: " << e.what() << endl;
    }

    try {
        DynamicArray arr7(2);
        arr7.setValue(0, 50);
        arr7.setValue(1, 60);
        arr7.pushBack(150);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        DynamicArray arr8(3);
        
        arr8.setValue(0, 10);
        arr8.setValue(1, -50);
        arr8.setValue(2, 100);
        
        arr8.pushBack(42);

        arr8.print();
        
    } catch (const exception& e) {
        cout << "Unexpected exception: " << e.what() << endl;
    }

    try {
        DynamicArray arr9(5);
        DynamicArray arr10(3);
        
        for (int i = 0; i < 5; i++) {
            arr9.setValue(i, i * 10);
        }
    
        for (int i = 0; i < 3; i++) {
            arr10.setValue(i, i * 5);
        }
        
        arr9.add(arr10);
        
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }

    try {
        DynamicArray arr11(2);
        arr11.setValue(0, -100);
        arr11.setValue(1, 100);
        arr11.pushBack(0);
        arr11.pushBack(-100);
        arr11.pushBack(100);
        
    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
    
    return 0;
}