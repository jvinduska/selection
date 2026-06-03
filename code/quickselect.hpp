#pragma once
#include "partition.hpp"
#include <random>

std::mt19937 quickselect_gen(std::random_device{}()); // Standard mersenne_twister_engine seeded with rd()

// bool verbose = false;

template <typename It>
void quickselect(It arr_start,It which, It arr_end){
    // if(arr_start == arr_end)
    // std::cout << "called, gap is " << arr_end - arr_start << "\n";
    int size = arr_end - arr_start;
    std::uniform_int_distribution<> dist(0,size-1);

    //Uniformly choose a random value (by index) as the pivot
    auto piv = (arr_start + dist(quickselect_gen));


    auto new_pos = partition(arr_start,arr_end,piv);

    // if(verbose){
    //     std::cout << "pivot is " << new_pos - arr_start << "after start;\n";
    //     std::cout << "pivot is " << arr_end - new_pos << "before end;\n";
    // }
    if(which < new_pos){
        return quickselect(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return quickselect(new_pos+1, which, arr_end);
    }

    // auto pivot_locs = fancy_partition(arr_start,arr_end,piv);

    // if(which < pivot_locs.first){
    //     return quickselect(arr_start,which, pivot_locs.first);
    // }else if(which < pivot_locs.second){
    //     return;
    // }else{
    //     return quickselect(pivot_locs.second, which, arr_end);
    // }
}
