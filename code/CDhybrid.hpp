#pragma once

#include "partition.hpp"
#include <vector>
#include <utility>



//The Chen-Dumitrescu Hybrid algorithm from "Selection Algorithms With Small Groups"
//Based on their code at https://drive.google.com/file/d/0B7USj6ZPkysnMjNwV014RDJGMWc/view?resourcekey=0-9Qnvy1cWBDVPO4vTGJsoJw
template <typename It>
inline void sort3orless(It arr_start, It arr_end){
        if(arr_end - arr_start == 1){
            return;
        }
        if(arr_end - arr_start == 2){
            if(*(arr_start) > *(arr_start + 1)){
                std::swap(*(arr_start), *(arr_start + 1));
            }
            return;
        }
        //Final case: 3 elements
            //Move largest element to final slot
            if(*(arr_start+1) > *(arr_start + 2)){
                std::swap(*(arr_start+1), *(arr_start + 2));
            }
            if(*(arr_start) > *(arr_start + 2)){
                std::swap(*(arr_start), *(arr_start + 2));
            }
            //Fix first two elements
            if(*(arr_start) > *(arr_start + 1)){
                std::swap(*(arr_start), *(arr_start + 1));
            }
            return;

}

template <typename It>
void CD_hybrid(It arr_start,It which, It arr_end){
    //Base case: sort and return the correct value if 3 or less elements
    if(arr_end - arr_start < 4){
        sort3orless(arr_start,arr_end);
        return;
    }

    //Group by 4, take upper median
    auto put = arr_start;
    auto take = arr_start;
    //Upper median: second-largest element
    for(; take+4 < arr_end; take += 4){
        //Swap largest element to first position
        if(*(take+1) > *(take)){
            std::swap( *(take+1), *(take));
        }
        if(*(take+3) > *(take+2)){
            std::swap( *(take+3), *(take+2));
        }
        //Larges element in take or take+2
        if(*(take+2) > *(take)){
            std::swap( *(take+2), *(take));
        }
        //Largest element in take

        //Move second-largest element to take+1
        if(*(take+2) > *(take+1)){
            std::swap( *(take+2), *(take+1));
        }
        if(*(take+3) > *(take+1)){
            std::swap( *(take+3), *(take+1));
        }

        //Second-largest element is now in take+1
        //Send it to collection
        std::swap(*(take+1),*(put));
        put++;
    }
    //Handle leftover elements
    if(take != arr_end){
        sort3orless(take,arr_end);
        //1 or 2 elements - keep larger
        if(arr_end - take < 3){
            std::swap(*(arr_end-1),*(put));
        }else{ //3 elements -- keep middle
            std::swap(*(take+1),*(put));
        }
        put++;
    }
    auto new_end = put; //first element after upper medians

    //Group by 4, take lower median
    put = arr_start;
    take = arr_start;
    //Upper median: second-largest element
    for(; take+4 < new_end; take += 4){
        //Swap smallest element to first position
        if(*(take+1) < *(take)){
            std::swap( *(take+1), *(take));
        }
        if(*(take+3) < *(take+2)){
            std::swap( *(take+3), *(take+2));
        }
        //Smallest element in take or take+2
        if(*(take+2) < *(take)){
            std::swap( *(take+2), *(take));
        }
        //Smallest element in take

        //Move second-smallest element to take+1
        if(*(take+2) < *(take+1)){
            std::swap( *(take+2), *(take+1));
        }
        if(*(take+3) < *(take+1)){
            std::swap( *(take+3), *(take+1));
        }

        //second-smallest element is now in take+1
        //Send it to collection
        std::swap(*(take+1),*(put));
        put++;
    }
    //Handle leftover elements
    if(take != arr_end){
        sort3orless(take,arr_end);
        //1 or 2 elements - keep smallest
        if(arr_end - take < 3){
            std::swap(*(take),*(put));
        }else{ //3 elements -- keep middle
            std::swap(*(take+1),*(put));
        }
        put++;
    }

    //Get (upper) median of median of medians
    int correction = (put - arr_start) & 1; // is it odd?
    auto displacement = ((put - arr_start)/2) + correction;
    auto medOfMedOfMed_position = arr_start + displacement; //where the center of our median-of-medians should go
    CD_hybrid(arr_start, medOfMedOfMed_position, put);

    //Using the standard partition to save on comparision counts
    auto new_pos = partition(arr_start,arr_end, medOfMedOfMed_position);

    if(which < new_pos){
        return CD_hybrid(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return CD_hybrid(new_pos+1, which, arr_end);
    }
}
