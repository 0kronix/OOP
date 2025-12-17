#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <cmath>
#include <typeinfo>
#include <type_traits>

using namespace std;

template<typename T>
struct is_numeric {
    static const bool value = 
        std::is_integral<T>::value || 
        std::is_floating_point<T>::value;
};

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

    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new T[size];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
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

    virtual double calculateDistance(const DynamicArray& other) const {
        if (!is_numeric<T>::value) {
            throw bad_typeid();
        }
        
        if (size != other.size) {
            throw invalid_argument("Arrays must have the same size for distance calculation");
        }
        
        double sum = 0.0;
        for (int i = 0; i < size; ++i) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other.data[i]);
            sum += diff * diff;
        }
        
        return sqrt(sum);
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
    static_assert(is_numeric<T>::value, "NumericArray requires a numeric type");
    
public:
    NumericArray(int arraySize) : DynamicArray<T>(arraySize) {}
    
    void setValue(int index, const T& value) override {
        if (index < 0 || index >= this->getSize()) {
            throw out_of_range("Index out of bounds");
        }
        
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        DynamicArray<T>::setValue(index, value);
    }
    
    void pushBack(const T& value) override {
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100 inclusive");
        }
        
        DynamicArray<T>::pushBack(value);
    }
    
    double calculateDistance(const DynamicArray<T>& other) const override {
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

void demonstrateTemplateArray() {
    cout << "=== Demonstrating Template Array ===" << endl;
    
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
        cout << "Char array: " << charArr << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    DynamicArray<string> strArr(2);
    try {
        strArr.setValue(0, "Hello");
        strArr.setValue(1, "World");
        cout << "String array: " << strArr << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    cout << endl;
}

void demonstrateDistanceCalculation() {
    cout << "=== Demonstrating Distance Calculation ===" << endl;
    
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
        cout << "Euclidean distance between int arrays: " << distance << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    IntArray arr3(3);
    IntArray arr4(5);
    
    try {
        double distance = arr3.calculateDistance(arr4);
        cout << "Distance: " << distance << endl;
    } catch (const exception& e) {
        cout << "Correctly caught size mismatch: " << e.what() << endl;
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
        cout << "Correctly caught bad_typeid: cannot calculate distance for non-numeric arrays" << endl;
    } catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    
    DynamicArray<int> baseIntArr1(3);
    DynamicArray<int> baseIntArr2(3);
    
    try {
        baseIntArr1.setValue(0, 1);
        baseIntArr1.setValue(1, 2);
        baseIntArr1.setValue(2, 3);
        
        baseIntArr2.setValue(0, 4);
        baseIntArr2.setValue(1, 5);
        baseIntArr2.setValue(2, 6);
        
        double distance = baseIntArr1.calculateDistance(baseIntArr2);
        cout << "Distance from base DynamicArray<int>: " << distance << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    
    DynamicArray<string> baseStrArr1(2);
    DynamicArray<string> baseStrArr2(2);
    
    try {
        baseStrArr1.setValue(0, "Test");
        baseStrArr1.setValue(1, "Array");
        
        baseStrArr2.setValue(0, "Another");
        baseStrArr2.setValue(1, "Test");
        
        double distance = baseStrArr1.calculateDistance(baseStrArr2);
        cout << "Distance: " << distance << endl;
    } catch (const bad_typeid& e) {
        cout << "Correctly caught bad_typeid for non-numeric base array" << endl;
    } catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    
    cout << endl;
}

int main() {
    try {
        demonstrateTemplateArray();
        demonstrateDistanceCalculation();
        
        cout << "=== Additional Tests ===" << endl;
        
        IntArray testArr(3);
        
        auto positiveCheck = [](int val) { return val > 0; };
        
        try {
            testArr.setValueWithCheck(0, 42, positiveCheck);
            cout << "Successfully set positive value" << endl;
            
            testArr.setValueWithCheck(1, -10, positiveCheck);
        } catch (const exception& e) {
            cout << "Caught exception for negative value: " << e.what() << endl;
        }
        
        FloatArray floatArr(3);
        floatArr.setValue(0, 1.1f);
        floatArr.setValue(1, 2.2f);
        floatArr.setValue(2, 3.3f);
        cout << "Float array: " << floatArr << endl;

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
        cout << "Point array: " << pointArr << endl;
        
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