#include <iostream>
#include <random>

class IntArray{
    int* arr;
    int size;
    public:
    // konstruktor wypelniajacy tablice zerami
    IntArray(size_t s) : size(s){
        arr = new int[s];
        for(size_t i = 0; i< s; i++){
            arr[i] = 0;
        };
    };

    // konstruktor kopiujacy
    IntArray(const IntArray& other): size(other.size){
        arr = new int[size];
        std::copy(other.arr, other.arr + size, arr);
        std::cout<<"Array been copied"<<std::endl;
    }

    //konstruktor przenoszący
    IntArray(IntArray&& other): size(other.size){
        other.arr = nullptr;
        other.size = 0;
        std::cout<<"Konstruktor przenoszący"<<std::endl;

    }
    ~IntArray(){
        delete[] arr;
        std::cout<<"Dekonstruktor"<<std::endl;
    }
};
int main() {
    IntArray a(5);              // wywołuje konstruktor (1) - tworzy tablicę 5 zer
    
    std::cout << "--- kopiowanie ---" << std::endl;
    IntArray b = a;              // wywołuje konstruktor kopiujący (a jest lvalue)
    
    std::cout << "--- przenoszenie ---" << std::endl;
    IntArray c = std::move(a);   // wywołuje konstruktor przenoszący (std::move(a) to rvalue)
    
    std::cout << "--- koniec main, wywoluja sie destruktory ---" << std::endl;
    return 0;
}