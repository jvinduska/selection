#pragma once

#include <vector>
#include <utility>

template <typename It>
inline void eswap(It a, It b){
    auto tmp = *a;
    *a = *b;
    *b = tmp;
}


// //All elements to the left are less than or equal to the pivot
// template <typename It>
// It partition(It arr_start, It arr_end, It pivot){
//     //Swap the pivot to the start so we can correctly place it at the end
//     auto pivot_value = *pivot;
//     *pivot = *arr_start;
//     *arr_start = pivot_value;

//     auto take = arr_start+1;
//     auto put = arr_end - 1;

//     while(take <= put){
//         if(*take <= pivot_value){
//             take++;
//         }else{
//             eswap(take, put);
//             put--;
//         }
//     }

//     take--;
//     eswap(arr_start,take);
//     return take; //Return a pointer to the pivot
// }

//Hoare partitioning for better efficiency
//Modified slightly to accumulate the pivot values to the left of the final pivot
//As otherwise we must count the number of pivot values on each side to correctly do selection
template <typename It>
It partition(It arr_start, It arr_end, It pivot){
    //Swap the pivot to the start so we can correctly place it at the end
    auto pivot_value = *pivot;
    *pivot = *arr_start;
    *arr_start = pivot_value;

    auto left = arr_start - 1; //just before the first element. We know that's the pivot, but needed to handle length-1 arrays correctly.
    auto right = arr_end; //Just after the last element

    while(true){
        //move the right pointer inwards first, since it's guranteed to stop at the pivot at least 
        do{
            right--;
        }
        while(*right > pivot_value);

        //The move the left, which passes over pivots
        do{
           left++; 
        }while(*left <= pivot_value && left < right);

        
        if(left < right){
            std::swap(*left, *right);
        }else{
            //Left could stop on a pivot value
            if(*left <= pivot_value){
                //If it's valid to exchange with pivot, do so
                std::swap(*left, *arr_start);
            }else{
                //Otherwise, exchange previous element with pivot
                //If we're not on a pivot value, a previous element always exists, since we store a pivot at position 0
                left--;
                std::swap(*left, *arr_start);
            }
            return left; //Return a pointer to the pivot
        }
    }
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


