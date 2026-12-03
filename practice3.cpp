#include <climits>
#include <iostream>

int solution(int number){
    if(number<0){
        return 0;
    }
    int sum = 0;
    
    for(int i = 0; i < number; i++){
        if(i%3 == 0 || i%5 ==0){
            sum = i + sum;
        }
    }
    return sum;

}

int main(){
    int number = solution(10);
    std::cout<<number;
    return 0;
}