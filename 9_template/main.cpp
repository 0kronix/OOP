#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <cmath>
#include <typeinfo>
#include <type_traits>

using namespace std;

template<typename T>
class DynamicArray {
private:
    T* data;
    int size;

public:
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw invalid_argument("Size must be greater than 0");
        }
        data = new T[size]();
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

    void setValue(int index, const T& value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        
        data[index] = value;
    }

    template<typename CheckFunc>
    void setValueWithCheck(int index, const T& value, CheckFunc checkFunction) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        
        if (!checkFunction(value)) {
            throw invalid_argument("Value check failed");
        }
        
        data[index] = value;
    }

    T getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        
        return data[index];
    }

    void pushBack(const T& value) {
        int newSize = size + 1;
        T* newData = new T[newSize];

        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData;
        size = newSize;
    }

    DynamicArray& add(const DynamicArray& other) {
        if (size != other.size) {
            throw invalid_argument("Arrays must have the same size for addition");
        }
        
        for (int i = 0; i < size; ++i) {
            data[i] = data[i] + other.data[i];
        }
        return *this;
    }

    double calculateDistance(const DynamicArray& other) const {
        throw bad_typeid();
    }

    int getSize() const {
        return size;
    }

    friend ostream& operator<<(ostream& os, const DynamicArray<T>& arr) {
        if (arr.size == 0) {
            os << "[]";
            return os;
        }
        
        os << "[";
        for (int i = 0; i < arr.size - 1; ++i) {
            os << arr.data[i] << ", ";
        }
        os << arr.data[arr.size - 1] << "]";
        
        return os;
    }
};

template<typename T>
class NumericArray : public DynamicArray<T> {
public:
    NumericArray(int arraySize) : DynamicArray<T>(arraySize) {}
    
    void setValue(int index, const T& value) {
        if (index < 0 || index >= this->getSize()) {
            throw out_of_range("Index out of bounds");
        }
        
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        DynamicArray<T>::setValue(index, value);
    }
    
    void pushBack(const T& value) {
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        DynamicArray<T>::pushBack(value);
    }
    
    double calculateDistance(const DynamicArray<T>& other) const {
        if (this->getSize() != other.getSize()) {
            throw invalid_argument("Arrays must have the same size for distance calculation");
        }
        
        double sum = 0.0;
        for (int i = 0; i < this->getSize(); ++i) {
            double diff = static_cast<double>(this->getValue(i)) - static_cast<double>(other.getValue(i));
            sum += diff * diff;
        }
        
        return sqrt(sum);
    }
};

typedef NumericArray<int> IntArray;
typedef NumericArray<double> DoubleArray;
typedef NumericArray<float> FloatArray;

template<typename T>
bool isNumericType() {
    return false;
}

template<>
bool isNumericType<int>() {
    return true;
}

template<>
bool isNumericType<double>() {
    return true;
}

template<>
bool isNumericType<float>() {
    return true;
}

void demonstrateTemplateArray() {
    IntArray intArr(3);
    try {
        intArr.setValue(0, 10);
        intArr.setValue(1, -50);
        intArr.setValue(2, 100);
        
        intArr.setValueWithCheck(0, 42, [](int val) { return val >= 0 && val <= 100; });
        cout << "After custom check setter: " << intArr << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    DoubleArray doubleArr(3);
    try {
        doubleArr.setValue(0, 3.14);
        doubleArr.setValue(1, -2.5);
        doubleArr.setValue(2, 99.9);

        try {
            doubleArr.pushBack(150.5);
        } catch (const invalid_argument& e) {
            cout << "Correctly caught from pushBack: " << e.what() << endl;
        }
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    DynamicArray<char> charArr(4);
    try {
        charArr.setValue(0, 'A');
        charArr.setValue(1, 'B');
        charArr.setValue(2, 'C');
        charArr.setValue(3, 'D');

        charArr.setValue(0, 'Z');
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    DynamicArray<string> strArr(2);
    try {
        strArr.setValue(0, "Hello");
        strArr.setValue(1, "World");
        cout << "Array: " << strArr << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void demonstrateDistanceCalculation() {
    IntArray arr1(3);
    IntArray arr2(3);
    
    try {
        arr1.setValue(0, 1);
        arr1.setValue(1, 2);
        arr1.setValue(2, 3);
        
        arr2.setValue(0, 4);
        arr2.setValue(1, 5);
        arr2.setValue(2, 6);
        
        double distance = arr1.calculateDistance(arr2);
        cout << "Euclidean distance: " << distance << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    IntArray arr3(3);
    IntArray arr4(5);
    
    try {
        double distance = arr3.calculateDistance(arr4);
        cout << "Distance: " << distance << endl;
    } catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    
    DynamicArray<string> arr5(2);
    DynamicArray<string> arr6(2);
    
    try {
        arr5.setValue(0, "Hello");
        arr5.setValue(1, "World");
        
        arr6.setValue(0, "Hi");
        arr6.setValue(1, "There");
        
        double distance = arr5.calculateDistance(arr6);
        cout << "Distance: " << distance << endl;
    } catch (const bad_typeid& e) {
        cout << "Caught bad_typeid: cannot calculate distance for non-numeric arrays" << endl;
    } catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    
    DoubleArray arr7(2);
    DoubleArray arr8(2);
    
    try {
        arr7.setValue(0, 1.5);
        arr7.setValue(1, 2.5);
        
        arr8.setValue(0, 4.5);
        arr8.setValue(1, 6.5);
        
        double distance = arr7.calculateDistance(arr8);
        cout << "Euclidean distance: " << distance << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

int main() {
    try {
        demonstrateTemplateArray();
        demonstrateDistanceCalculation();
        
        IntArray testArr(3);
        
        auto positiveCheck = [](int val) { return val > 0; };
        
        try {
            testArr.setValueWithCheck(0, 42, positiveCheck);
            testArr.setValueWithCheck(1, -10, positiveCheck);
        } catch (const exception& e) {
            cout << "Caught exception: " << e.what() << endl;
        }
        
        FloatArray floatArr(3);
        floatArr.setValue(0, 1.1f);
        floatArr.setValue(1, 2.2f);
        floatArr.setValue(2, 3.3f);

        struct Point {
            int x, y;
            Point(int x = 0, int y = 0) : x(x), y(y) {}
            
            friend ostream& operator<<(ostream& os, const Point& p) {
                os << "(" << p.x << "," << p.y << ")";
                return os;
            }
        };
        
        DynamicArray<Point> pointArr(2);
        pointArr.setValue(0, Point(1, 2));
        pointArr.setValue(1, Point(3, 4));
        
        try {
            DynamicArray<Point> pointArr2(2);
            double dist = pointArr.calculateDistance(pointArr2);
            cout << "Distance: " << dist << endl;
        } catch (const bad_typeid& e) {
            cout << "Correct: cannot calculate distance for Point arrays" << endl;
        }
        
    } catch (const exception& e) {
        cerr << "Unexpected error in main: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}