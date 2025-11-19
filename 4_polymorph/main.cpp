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
        cout << "Array elements: ";
        for (int i = 0; i < size; ++i) {
            cout << data[i];
            if (i < size - 1) {
                cout << ", ";
            }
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

class NewArray1 : public DynamicArray {
public:
    NewArray1(int size) : DynamicArray(size) {}
    void print() const override {
        auto now = chrono::system_clock::now();
        time_t current_time = chrono::system_clock::to_time_t(now);
        tm* local_time = localtime(&current_time);

        char filename[100];
        strftime(filename, sizeof(filename), "%d.%m.%Y_%H.%M.%S.txt", local_time);

        ofstream file(filename);

        if (file.is_open()) {
            file << getSize() << endl;
            for (int i = 0; i < getSize(); ++i) {
                file << getValue(i) << " ";
            }
            file.close();
            cout << "Copied to TXT file" << endl;
        } else {
            cout << "File open error" << endl;
        }
        cout << endl;
    }
};

class NewArray2 : public DynamicArray {
public:
    NewArray2(int size) : DynamicArray(size) {}
    void print() const override {
        auto now = chrono::system_clock::now();
        time_t current_time = chrono::system_clock::to_time_t(now);
        tm* local_time = localtime(&current_time);

        char filename[100];
        strftime(filename, sizeof(filename), "%d.%m.%Y_%H.%M.%S.csv", local_time);

        ofstream file(filename);

        if (file.is_open()) {
            file << getSize() << endl;
            for (int i = 0; i < getSize(); ++i) {
                file << getValue(i) << ";";
            }
            file.close();
            cout << "Copied to CSV file" << endl;
        } else {
            cout << "File open error" << endl;
        }
        cout << endl;
    }
};

int main() {
    try {
        DynamicArray* arrays[3];
        
        arrays[0] = new DynamicArray(10);
        arrays[1] = new NewArray1(10);
        arrays[2] = new NewArray2(10);

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 10; ++j) {
                arrays[i]->setValue(j, j + 1);
            }
        }
        
        for (int i = 0; i < 3; ++i) {
            arrays[i]->print();
            delete arrays[i];
        }
        
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}