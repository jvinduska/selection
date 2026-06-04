#pragma once

#include "partition.hpp"
#include "slapselect.hpp"
#include <vector>
#include <utility>


/**
 * An experiment with SLAP select in which two pivots, a high and low, are selected on each pass
 * Ideally, this gives a 5/12 - 2/12 - 5/12 split, eliminating 10/12 when looking for the median, 
 * with only 1.5x the work of finding a pivot
 * However, in the quick tests I did, it was about the same (slightly worse) relative to standard SLAP
 * presumably since the variance in the pivot makes the splits less efficient and the extra work is not worth it
 */


template <typename It>
void skew_SLAP_select(It arr_start,It which, It arr_end){
    //When it's small enough, avoid the extra overhead
    if(arr_end - arr_start < 64){
        SLAP_select(arr_start,which,arr_end);
        return;
    }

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

    //Now, our lower pivot is the first element of the array

    //The larger elements went in to the second half (rounded down)
    auto new_start = arr_start + ((original_end - arr_start)/2);


    //Repeat the pivot selection process in the other direction on this subarray
    put = new_start;
    first = new_start;
    second = new_start + 1;
    arr_end = original_end;

    //While we have more than one element
    while(new_start + 1 < arr_end){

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

        //We've collected the items of interest in the first half of the array
        first = new_start;
        second = new_start + 1;
        arr_end = put; //put pointed just past the last element of interest
        put = new_start;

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


        first = new_start;
        second = new_start + 1;
        arr_end = put;
        put = new_start;
    }

    //High pivot is at new_start

    //If the high pivot is larger than the low pivot, it's valid to snd it to the end of the array 
    //And exclude it from the partition call so we don't lose track of it

    //Pivot choice is bad: just partition once, then recurse
    if(*(arr_start) >= *(new_start)){
//        std::cout << "Failure\n";
        auto new_pos = partition(arr_start,original_end, arr_start);
        if(which < new_pos){
            return skew_SLAP_select(arr_start, which, new_pos);
        }else if(which==new_pos){
            return;
        }else{
            return skew_SLAP_select(new_pos+1, which, original_end);
        }
    }

    //Otherwise, pivot choice is "good"

    //Send high pivot to the end of the array
    std::swap(*(new_start),*(original_end-1));

    //Partition everything but the high pivot with the low pivot
    auto new_pos = partition(arr_start,original_end-1, arr_start);
//    std::cout << "First split: " << new_pos - arr_start << " of " << original_end - arr_start << "elements\n";

    //If things went poorly, the target is on the "low" side
    if(which < new_pos){
//        std::cout << "Poor\n";
        return skew_SLAP_select(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{     //If all goes well, the target is on the "high" side and the high pivot is a effective choice
        //We can use our second pivot:
        auto newer_pos = partition(new_pos+1 ,original_end, original_end - 1);
//        std::cout << "Second split: " << newer_pos - (new_pos+1) << " of " << original_end - (new_pos+1) << "elements\n";

        //Hopefully, we fall into this very small bucket
        if(which < newer_pos){
//            std::cout << "Ideal\n";
            return skew_SLAP_select(new_pos+1, which, newer_pos);
        }else if(which==newer_pos){
            return;
        }else{
            return skew_SLAP_select(newer_pos+1, which, original_end);
        }
    }

}
