#include <iostream>
#include <string>
#include <stdexcept>

#ifdef _WIN32
#include <crtdbg.h>
#endif

class ProgramError {
protected:
    std::string message;
public:
    explicit ProgramError(const std::string& msg) : message(msg) {}
    virtual ~ProgramError() {}

    virtual std::string what() const { return "ProgramError: " + message; }
    virtual void print() const { std::cout << what() << std::endl; }
};

class OutOfMemory : public ProgramError {
public:
    explicit OutOfMemory(const std::string& msg = "out of memory")
        : ProgramError(msg) {
    }
    std::string what() const override { return "OutOfMemory: " + message; }
};

class IOError : public ProgramError {
public:
    explicit IOError(const std::string& msg = "input/output error")
        : ProgramError(msg) {
    }
    std::string what() const override { return "IOError: " + message; }
};

class FileReadError : public IOError {
public:
    explicit FileReadError(const std::string& msg = "file read error")
        : IOError(msg) {
    }
    std::string what() const override { return "FileReadError: " + message; }
};

class FileWriteError : public IOError {
public:
    explicit FileWriteError(const std::string& msg = "file write error")
        : IOError(msg) {
    }
    std::string what() const override { return "FileWriteError: " + message; }
};

template <typename T>
class PointerArray {
private:
    T** data;
    int size;
    int capacity;

    void reserve(int newCap) {
        if (newCap <= capacity) return;
        T** newData = new T * [newCap];
        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCap;
    }

public:
    PointerArray() : data(nullptr), size(0), capacity(0) {
        reserve(4);
    }

    explicit PointerArray(int initCapacity) : data(nullptr), size(0), capacity(0) {
        if (initCapacity <= 0)
            throw std::invalid_argument("Capacity must be positive");
        reserve(initCapacity);
    }

    ~PointerArray() {
        for (int i = 0; i < size; ++i) {
            delete data[i];
        }
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    PointerArray(const PointerArray&) = delete;
    PointerArray& operator=(const PointerArray&) = delete;

    void add(T* ptr) {
        if (ptr == nullptr)
            throw std::invalid_argument("Cannot add nullptr");
        if (size == capacity)
            reserve(capacity * 2);
        data[size++] = ptr;
    }

    int getSize() const { return size; }

    T*& operator[](int index) {
        if (index < 0 || index >= size) {
            throw std::range_error("Index " + std::to_string(index) +
                " out of range [0.." +
                std::to_string(size - 1) + "]");
        }
        return data[index];
    }

    const T*& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw std::range_error("Index " + std::to_string(index) +
                " out of range [0.." +
                std::to_string(size - 1) + "]");
        }
        return data[index];
    }

    void printAll() const {
        for (int i = 0; i < size; ++i) {
            std::cout << "[" << i << "] ";
            data[i]->print();
        }
    }

    void replace(int index, T* newPtr) {
        if (index < 0 || index >= size) {
            throw std::range_error("Index " + std::to_string(index) + " out of range");
        }
        delete data[index];
        data[index] = newPtr;
    }
};
int main() {
#ifdef _WIN32
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    try {
        std::cout << "=== 1. Array of ProgramError pointers ===\n";
        PointerArray<ProgramError> errors;

        errors.add(new OutOfMemory("malloc returned nullptr"));
        errors.add(new IOError("device failure"));
        errors.add(new FileReadError("file data.txt not found"));
        errors.add(new FileWriteError("no write permission for out.txt"));

        errors.printAll();

        std::cout << "\nReplacing element [1]...\n";
        errors.replace(1, new OutOfMemory("second allocation attempt"));
        errors.printAll();

        std::cout << "\nTrying to access [10]...\n";
        try {
            errors[10]->print();
        }
        catch (const std::range_error& e) {
            std::cout << "Caught range_error: " << e.what() << std::endl;
        }

        std::cout << "\n=== 2. Array of int pointers ===\n";
        PointerArray<int> ints;
        ints.add(new int(10));
        ints.add(new int(20));
        ints.add(new int(30));

        for (int i = 0; i < ints.getSize(); ++i) {
            std::cout << "ints[" << i << "] = " << *ints[i] << std::endl;
        }

        std::cout << "Replacing ints[2] = 99\n";
        ints.replace(2, new int(99));
        std::cout << "ints[2] = " << *ints[2] << std::endl;

        std::cout << "\n=== 3. Array of std::string pointers ===\n";
        PointerArray<std::string> strs;
        strs.add(new std::string("hello"));
        strs.add(new std::string("world"));
        for (int i = 0; i < strs.getSize(); ++i)
            std::cout << "strs[" << i << "] = " << *strs[i] << std::endl;

        std::cout << "\n=== 4. Additional task: range_error ===\n";
        PointerArray<int> small;
        small.add(new int(1));
        try {
            std::cout << *small[5] << std::endl;
        }
        catch (const std::range_error& e) {
            std::cout << "range_error: " << e.what() << std::endl;
        }

    }
    catch (const std::exception& e) {
        std::cout << "Unhandled exception: " << e.what() << std::endl;
    }

#ifdef _WIN32
    std::cout << "\n--- Memory leak check (result below) ---\n";
    _CrtDumpMemoryLeaks();
#endif
    return 0;
}
