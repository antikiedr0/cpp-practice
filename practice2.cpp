#include<vector>

bool isValidWalk(std::vector<char> walk) {
    if(walk.size() != 10){return false;}
    short int x=0, y=0;
    for(char direction : walk){
        if(direction == 'w'){
            x--;
        }
        else if(direction == 'e'){
            x++;
        }
        else if(direction == 's'){
            y--;
        }
        else if(direction == 'n'){
            y++;
        }else{
            return false;
        }

    }
    if(x == 0 && y == 0){
        return true;
    }else{
        return false;
    }
}    
