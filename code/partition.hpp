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




template <typename It>
std::pair<It,It> double_partition(It arr_start, It arr_end, It low_pivot, It high_pivot){
    // std::cout << "Received array: \n";
    // for(auto i = arr_start; i<arr_end; i++){
    //     std::cout << *i << ", ";
    // }
    // std::cout << "\n";
    // std::cout << "Low pivot: " << *low_pivot << " high pivot: " << *high_pivot << "\n";


    if(arr_end - arr_start <= 2){
        if(*arr_start > *(arr_end-1)){
            std::swap(*arr_start,*(arr_end-1));
        }
    }

    if(low_pivot==high_pivot){
        auto w = partition(arr_start,arr_end,low_pivot);
        std::pair<It,It> pivots(w,w);
        return pivots;
   
    }

    std::swap(*low_pivot,*arr_start);
    std::swap(*high_pivot,*(arr_end-1));
    
    // std::cout << "Swapped pivots: \n";
    // for(auto i = arr_start; i<arr_end; i++){
    //     std::cout << *i << ", ";
    // }
    // std::cout << "\n";



    //If less than low, send to front
    //If greater than high, send to back
    //If between, send to middle




    auto low_take = arr_start+1;
    auto low_put = arr_start+1;
    auto high_take = arr_end-2;
    auto high_put = arr_end-2;

    while(true){
        while(*low_take < *(arr_end-1)){ //Across low and medium elements
            if(*low_take < *arr_start){ //Less than small pivot
                std::swap(*low_take, *low_put); //Move to the end of low_put (collect lowest-partition to start of array)
                low_put++;
                low_take++;
            }else{
                low_take++;
            }
        } //low_take now points to something greater than high_pivot

        // std::cout << "low take points to " << *low_take << "\n";
        // std::cout << "First loop ended: \n";
        // for(auto i = arr_start; i<arr_end; i++){
        //     std::cout << *i << ", ";
        // }
        // std::cout << "\n";



        while(*high_take > *(arr_start)){
            if(*high_take > *(arr_end-1)){ //Greater than large limit
                // std::swap(*low_take, *low_put); //Move to the end of low_put
                std::swap(*high_take, *high_put); //Move to the end of low_put
                high_put--;
                high_take--;
            }else{
                high_take--;
            }
        } //high_take now points to something smaller than low_pivot

        // std::cout << "Low take is " << low_take-arr_start << " high take is " << high_take-arr_start << "\n";

        //If the sides are distinct (haven't wandered into completed stuff)
        if(low_take < high_take){
            // std::cout << "low take: " << low_take-arr_start << " high put: " << high_put-arr_start << " high_take: " << high_take-arr_start << " low put: " << low_put-arr_start << "\n";

            // std::cout << "sent value " << *low_take << " to index " << high_put-arr_start << "\n";
            if(high_take == high_put){ //need to move out of high_take before moving in to low put
                if(low_take == low_put){ // need to move out of low_take before moving in to low_put; only one swap needed
                    std::swap(*low_take, *high_take);
                    // high_take--;
                    // low_take++;
                }else{ //Need to do high-swap first
                    std::swap(*high_take, *low_put);
                    std::swap(*low_take, *high_put);
                    // high_take--;
                }
            }else{//Can (and possibly need to) start with swapping out from low_take first
                if(low_take==low_put){
                    // low_take++;
                }
                std::swap(*low_take, *high_put);
                std::swap(*high_take,*low_put);
            }
            high_take--;
            low_take++;
            high_put--;
            low_put++;

        }else{
            break;
        }
    }


    // std::cout << "Before returning: \n";
    // for(auto i = arr_start; i<arr_end; i++){
    //     std::cout << *i << ", ";
    // }
    // std::cout << "\n";

    //Put back the high and low pivots
    high_put++; //Last high element
    std::swap(*high_put, *(arr_end-1));

    low_put--; //Last low element
    std::swap(*low_put, *(arr_start));


    // std::cout << "After returning: \n";
    // for(auto i = arr_start; i<arr_end; i++){
    //     std::cout << *i << ", ";
    // }
    // std::cout << "\n";


    // std::cout << "Low put is index " << low_put-arr_start << ", high put is " << high_put-arr_start << "\n";
    std::pair<It,It> pivots(low_put,high_put);
    return pivots;

}
