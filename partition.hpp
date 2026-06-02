#pragma once

#include <vector>
#include <utility>

template <typename It>
inline void eswap(It a, It b){
    auto tmp = *a;
    *a = *b;
    *b = tmp;
}


//All elements to the left are less than or equal to the pivot
template <typename It>
It partition(It arr_start, It arr_end, It pivot){
    //Swap the pivot to the start so we can correctly place it at the end
    auto pivot_value = *pivot;
    *pivot = *arr_start;
    *arr_start = pivot_value;

    auto take = arr_start+1;
    auto put = arr_end - 1;

    while(take <= put){
        if(*take <= pivot_value){
            take++;
        }else{
            eswap(take, put);
            put--;
        }
    }

    take--;
    eswap(arr_start,take);
    return take; //Return a pointer to the pivot
}

//All pivot elements are together
template <typename It>
std::pair<It,It> fancy_partition
    (It arr_start, It arr_end, It pivot){
    //Start collecting the pivot values at the start
    auto pivot_value = *pivot;
    *pivot = *arr_start;
    *arr_start = pivot_value;

    auto next_pivot_loc = arr_start + 1; 

    auto take = arr_start + 1;
    auto put = arr_end-1;

    while(take <= put){
        if(*take == pivot_value){
            eswap(take,next_pivot_loc);
            next_pivot_loc++;
            //Replaced the current value with one we already checked
            take++;
        }
        else if(*take < pivot_value){
            take++;
        }else{
            eswap(take,put);
            put--;
        }
    }

    //Points to the last element <= the pivot
    auto count = next_pivot_loc - arr_start;
    take--;
    while(arr_start < next_pivot_loc){
        eswap(arr_start,take);
        arr_start++;
        take--;
    }

    std::pair<It,It> pivots(take+1,take+count+1);
    return pivots; //Return a pointer to the first pivot and just after the last
}


