#pragma once

#include "partition.hpp"

template <typename It>
void med_of_med(It arr_start,It which, It arr_end){
    //base case: if 5 or less elements, sort and return; the element at which is correct
    if(arr_end - arr_start <= 5){
        // std::cout << "arr_start points to " << *(arr_start) << "\n";
        // std::cout << "arr_end points to " << *(arr_end) << "\n";
        
        for(auto put = arr_start; put < arr_end; put++){
            auto smallest = put;
            for(auto look = put+1; look < arr_end; look++){
                if(*look < *smallest){
                    smallest = look;
                }            
            }
            eswap(smallest, put);
            // std::cout << "Swapped " << *(smallest) << " and " << *(put) << "\n";
        }
        return; //which is now the correct value

    }

    //For each 5, find the median, and send it to the front of the array
    auto medians = arr_start;

    auto point = arr_start;
    //For each group of 5
    for(point = arr_start; point + 4 < arr_end; point += 5){

        //Sort with a selection sort
        for(auto put = point; put < point+5; put++){
            auto smallest = put;
            for(auto look = put+1; look < point+5; look++){
                if(*look < *smallest){
                    smallest = look;
                }            
            }
            eswap(smallest, put);
            // std::cout << "Swapped " << *(smallest) << " and " << *(put) << "\n";
        }

        //Send median to start of array
        eswap(medians,point+2);
        medians++;
    }

    //Handle leftover elements
    int remainder = arr_end - point;
 
    for(auto put = point; put < arr_end; put++){
        auto smallest = put;
        for(auto look = put+1; look < arr_end; look++){
            if(*look < *smallest){
                smallest = look;
            }            
        }
        eswap(smallest, put);
    }

    //Send median to start of array
    if(remainder > 0){
        eswap(medians,point+(remainder/2));
        medians++;
    }

    //Find the median of medians
    auto median_of_median_position = arr_start + ((medians - arr_start)/2);

    //median_of_median_position now points to median of medians element
    med_of_med(arr_start,median_of_median_position, medians);

    auto new_pos = partition(arr_start,arr_end,median_of_median_position);

    if(which < new_pos){
        return med_of_med(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return med_of_med(new_pos+1, which, arr_end);
    }


    // auto pivot_locs = fancy_partition(arr_start,arr_end,median_of_median_position);
    // if(which < pivot_locs.first){
    //     return med_of_med(arr_start,which, pivot_locs.first);
    // }else if(which < pivot_locs.second){
    //     return;
    // }else{
    //     return med_of_med(pivot_locs.second, which, arr_end);
    // }

}
