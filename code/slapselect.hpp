#pragma once

#include "partition.hpp"
#include <vector>
#include <utility>



template <typename It>
void SLAP_select(It arr_start,It which, It arr_end){
    auto original_end = arr_end;

    auto put = arr_start;
    auto first = arr_start;
    auto second = arr_start + 1;

    //While we have more than one element
    while(arr_start + 1 < arr_end){

        //First pass: eliminate larger
        while(second < arr_end){
            if(*first <= *second){
                eswap(first, put);
            }else{
                eswap(second, put);
            }
            put++;
            first += 2;
            second += 2;
        }
        //if odd number, keep last element
        if(first < arr_end){
            eswap(first, put);
            put++;
        }

        //We've collected the items of interest in the first half of the array
        first = arr_start;
        second = arr_start + 1;
        arr_end = put; //put pointed just past the last element of interest
        put = arr_start;

        //Second pass: eliminate smaller
        while(second < arr_end){
            if(*first >= *second){
                eswap(first, put);
            }else{
                eswap(second, put);
            }
            put++;
            first += 2;
            second += 2;
        }
        //if odd number, keep last element
        if(first < arr_end){
            eswap(first, put);
            put++;
        }

        first = arr_start;
        second = arr_start + 1;
        arr_end = put;
        put = arr_start;

    }


    //Now, our pivot is the first element of the array

    // std::cout << "Pivot is " << *arr_start << "\n";
    // std::cout << "Array before partition:\n";
    // for (auto p = arr_start; p<original_end;p++) {
    //     std::cout << *p << " ";
    // }
    // std::cout << "\n";

    //Using the standard partition to save on comparision counts
    // auto pivot_locs = fancy_partition(arr_start,original_end, arr_start);
    auto new_pos = partition(arr_start,original_end, arr_start);

    // std::cout << "first points to " << *(pivot_locs.first) << "\n";
    // std::cout << "second points to " << *(pivot_locs.second) << "\n";

    // std::cout << "Array after partition on " << *(pivot_locs.first) << "\n";
    // for (auto p = arr_start; p<original_end;p++) {
    //     std::cout << *p << " ";
    // }
    // std::cout << "\n";


    if(which < new_pos){
        return SLAP_select(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return SLAP_select(new_pos+1, which, original_end);
    }

    //From the fancy select
    // if(which < pivot_locs.first){
    //     return SLAP_select(arr_start,which, pivot_locs.first);
    // }else if(which < pivot_locs.second){
    //     return;
    // }else{
    //     return SLAP_select(pivot_locs.second, which, original_end);
    // }

}
