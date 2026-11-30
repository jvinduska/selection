#pragma once

#include "partition.hpp"
#include <vector>
#include <utility>

//If SAMPLE_RATIO = INT_MAX, we will always default to MIN_SAMPLE_SIZE
//Otherwise, use the first n/SAMPLE_RATIO elements (truncated to a safe power of 2)
int SAMPLE_RATIO = 1;

//Minimum sample size used, if at least this may elements are present
int MIN_SAMPLE_SIZE = 512;


//Take an integer and remove all bits except the most signficant
//Find the largest power of two that fits within the number given
int32_t truncate_bits(int32_t i){
    i = i | (i>>1);
    i = i | (i>>2);
    i = i | (i>>4);
    i = i | (i>>8);
    i = i | (i>>16);
    // i = i | (i>>32); //Only needed if up to 64-bit ints allowed
    return (i^(i>>1));

}



template <typename It>
void SLAP_select(It arr_start,It which, It arr_end){
    auto original_end = arr_end;

    arr_end = arr_start + truncate_bits(arr_end-arr_start); //largest power of 2 the array holds

    auto put = arr_start;
    auto first = arr_start;
    auto second = arr_start + 1;

    //While we have more than one element
    while(arr_start + 1 < arr_end){

        //First pass: eliminate larger
        while(second < arr_end){
            if(*first <= *second){
                std::swap(*first, *put);
            }else{
                std::swap(*second, *put);
            }
            put++;
            first += 2;
            second += 2;
        }
        //if odd number, keep last element
        if(first < arr_end){
            std::swap(*first, *put);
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
                std::swap(*first, *put);
            }else{
                std::swap(*second, *put);
            }
            put++;
            first += 2;
            second += 2;
        }
        //if odd number, keep last element
        if(first < arr_end){
            std::swap(*first, *put);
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
    auto new_pos = partition(arr_start,original_end, arr_start);
    // auto pivot_locs = fancy_partition(arr_start,original_end, arr_start);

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


// /**
//  * TODO: CLEANUP
//  * If we move a pointer from the head in, and a pointer from the tail in,
//  * we can probably avoid 1/2 of the swap operations.
//  */
// template <typename It>
// inline It eliminate_larger(It arr_start, It arr_end){
//     auto head = arr_start;
//     auto tail = arr_end - 1;

//     //eliminate larger
//     while(head < tail){
//         if(*head > *tail){ //Move the smaller element to the "surviving" half
//             std::swap(*head, *tail);
//         }
//         //Otherwise, larger element is already in the right place
//         head++;
//         tail--;
//     }
//     return head; //Return a pointer to just after the last surviving element
// }

// template <typename It>
// inline It eliminate_smaller(It arr_start, It arr_end){
//     auto put = arr_start; //Where to collect the surviving elements
//     auto head = arr_start;
//     auto tail = arr_end - 1;

//     //eliminate smaller; keep larger
//     while(head < tail){
//         if(*head > *tail){
//             std::swap(*head, *tail);
//         }
//         head++;
//         tail--;
//     }
//     return head; //Return a pointer to just after the last surviving element
// }
template <typename It>
inline It eliminate_larger(It arr_start, It arr_end){
    auto put = arr_start; //Where to collect the surviving elements
    auto first = arr_start;
    auto second = arr_start + 1;

    //eliminate larger
    while(second < arr_end){
        if(*first <= *second){
            std::swap(*first, *put);
        }else{
            std::swap(*second, *put);
        }
        put++;
        first += 2;
        second += 2;
    }
    //if odd number, keep last element
    if(first < arr_end){
        std::swap(*first, *put);
        put++;
    }
    return put; //Return a pointer to just after the last surviving element
}

template <typename It>
inline It eliminate_smaller(It arr_start, It arr_end){
    auto put = arr_start; //Where to collect the surviving elements
    auto first = arr_start;
    auto second = arr_start + 1;

    //eliminate smaller; keep larger
    while(second < arr_end){
        if(*first >= *second){
            std::swap(*first, *put);
        }else{
            std::swap(*second, *put);
        }
        put++;
        first += 2;
        second += 2;
    }
    //if odd number, keep last element
    if(first < arr_end){
        std::swap(*first, *put);
        put++;
    }
    return put; //Return a pointer to just after the last surviving element
}


template <typename It>
void smart_SLAP(It arr_start,It which, It arr_end){ //which is a pointer to the position of the value we want
    auto original_end = arr_end;


    // std::cout << "Called on " << arr_end - arr_start << "elements\n";

    //Starting with larger-elimination picks a pivot around 0.38
    //Starting with smaller-elimination picks a pivot around 0.62

    double target = double(which-arr_start)/ double(arr_end - arr_start);
    // std::cout << "Target is" << target << "\n";

    int tail_pos = truncate_bits(arr_end-arr_start);
    if(tail_pos <= MIN_SAMPLE_SIZE){
        //continue
    }else{
        tail_pos /= SAMPLE_RATIO;
        if(tail_pos < MIN_SAMPLE_SIZE){
            tail_pos = MIN_SAMPLE_SIZE;
        }
    }
    auto tail = arr_start + tail_pos;

    // auto tail = arr_start + truncate_bits(arr_end-arr_start);

    if(target < 0.38){
        while(tail > (arr_start+1)){
            tail = eliminate_larger(arr_start,tail);
            // if(tail <= (arr_start+1)){
            //     break;
            // }
            tail = eliminate_smaller(arr_start,tail);
        }

    }else{
        while(tail > (arr_start+1)){
            // std::cout << "Tail at " << tail - arr_start << " of " << arr_end - arr_start << "\n";
            tail = eliminate_smaller(arr_start,tail);
            // if(tail <= (arr_start+1)){
            //     break;
            // }
            tail = eliminate_larger(arr_start,tail);
        }

    }

    //pivot now at arr_start
    auto new_pos = partition(arr_start,original_end, arr_start);
    // auto pivot_locs = fancy_partition(arr_start,original_end, arr_start);

    if(which < new_pos){
        return smart_SLAP(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return smart_SLAP(new_pos+1, which, arr_end);
    }    

}



template <typename It>
void sandwich_SLAP(It arr_start,It which, It arr_end){ //which is a pointer to the position of the value we want
    auto original_end = arr_end;

    // if(arr_start==arr_end){
    //     std::cerr << "Empty array\n";
    //     exit(1);
    // }

    // std::cout << "Called on " << arr_end - arr_start << "elements\n";

    //Starting with larger-elimination picks a pivot around 0.38
    //Starting with smaller-elimination picks a pivot around 0.62

    double target = double(which-arr_start)/ double(arr_end - arr_start);
    // std::cout << "Target is" << target << "\n";
    auto tail = arr_start + truncate_bits(arr_end-arr_start);
    bool two_pivots = false;
    auto second_head = tail;
    
    if(target < 0.38){
        while(tail > (arr_start+1)){
            tail = eliminate_larger(arr_start,tail);
            // if(tail <= (arr_start+1)){
            //     break;
            // }
            tail = eliminate_smaller(arr_start,tail);
        }

    }else if(target > 0.62){
        while(tail > (arr_start+1)){
            // std::cout << "Tail at " << tail - arr_start << " of " << arr_end - arr_start << "\n";
            tail = eliminate_smaller(arr_start,tail);
            // if(tail <= (arr_start+1)){
            //     break;
            // }
            tail = eliminate_larger(arr_start,tail);
        }

    }else{
        two_pivots = true;
        //Start with high-elimination, then treat the second half as a pass starting with low-elimination
        tail = eliminate_larger(arr_start,tail);
        second_head = tail;

        //Continue from lower-elimination on the upper half
        while(tail > (arr_start+1)){
            tail = eliminate_smaller(arr_start,tail);
            tail = eliminate_larger(arr_start,tail);
        }
        //Pivot 1 (expected lower) is at arr_start

        auto tail2 = arr_end; //The larger elements; from this perspective, we eliminated the smaller
        while(tail2 > (second_head+1)){
            tail2 = eliminate_larger(second_head,tail2);
            tail2 = eliminate_smaller(second_head,tail2);
        }

    }

    if(!two_pivots){

        //pivot now at arr_start
        auto new_pos = partition(arr_start,original_end, arr_start);
        // auto pivot_locs = fancy_partition(arr_start,original_end, arr_start);

        if(which < new_pos){
            return sandwich_SLAP(arr_start, which, new_pos);
        }else if(which==new_pos){
            return;
        }else{
            return sandwich_SLAP(new_pos+1, which, arr_end);
        }    
    }else{
        if(*arr_start > *second_head){
            std::swap(*arr_start,*second_head);
        }

        //For a double call to standard partition
        //store second pivot at the end
        std::swap(*second_head,*(arr_end-1));
        auto first_pos = partition(arr_start, arr_end-1, arr_start);
        if(which < first_pos){
            return sandwich_SLAP(arr_start, which, first_pos);
        }else if(which==first_pos){
            return;
        }else{
            arr_start = first_pos+1;
            auto second_pos = partition(arr_start,arr_end,arr_end-1);

            if(which < second_pos){
                return sandwich_SLAP(arr_start,which,second_pos);
            }else if(which == second_pos){
                return;
            }else{
                return sandwich_SLAP(second_pos+1,which,arr_end);
            }
        }    

        //For my double-pivot implementation
        // // std::cout << "Calling double_partition\n";
        // auto both = double_partition(arr_start,arr_end,arr_start,second_head);
        // // std::cout << "Returned from double_partition";

        // if(which < both.first ){
        //     return sandwich_SLAP(arr_start, which, both.first);
        // }else if(which==both.first || which==both.second){
        //     return;
        // }else if (which > both.second ){
        //     return sandwich_SLAP(both.second+1, which, arr_end);
        // }else{
        //     return sandwich_SLAP(both.first+1, which, both.second);
        // }    

    }

}



#include <immintrin.h>
#include <algorithm>
#include <cstddef>

void vectorMin(int *a, int* arr_end) {
    int items = arr_end - a;
    int full_vecs = items/8;
    int pairs = full_vecs/2;
    int leftover = items - ((pairs*2)*8);
    auto new_end = a + ((items - leftover)/2); //The point a should not pass 


    int* b = arr_end - 8;

    // Process 8 ints at a time using AVX2
    for (; a < new_end;) {
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(a));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(b));
        __m256i v_min = _mm256_min_epi32 (va, vb);
        __m256i v_max = _mm256_max_epi32 (va, vb);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a), v_min);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(b), v_max);
        a += 8;
        b -= 8;
    }

    b += 8; //Last element placed in the larger ones
    b -= 1; //first unchecked element before larger ones

    while(a < b){
        // Handle remaining elements sequentially
        if(*a < *b){
            std::swap(*a,*b); //put smaller element on left
        }
        a++;
        b--;
    }

    //If there's an odd number of elements, the final one will lie in the boundary.
}


void vectorMax(int *a, int* arr_end) {
    int* initial = a;
    int items = arr_end - a;
    int full_vecs = items/8;
    int pairs = full_vecs/2;
    int leftover = items - ((pairs*2)*8);
    auto new_end = a + ((items - leftover)/2); //The point a should not pass 

    // std::cout << "new_end is " << new_end - initial << "\n";
    // std::cout << "a is " << a - initial << "\n";
    // std::cout << "items is " << items << "\n";
    // std::cout << "leftover is " << leftover << "\n";

    int* b = arr_end - 8;

    // Process 8 ints at a time using AVX2
    for (; a < new_end;) {
        // std::cout << "a is " << a-initial << "\n";
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(a));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(b));
        __m256i v_min = _mm256_min_epi32 (va, vb);
        __m256i v_max = _mm256_max_epi32 (va, vb);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(a), v_max);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(b), v_min);
        a += 8;
        b -= 8;
    }

    b += 8; //Last element placed in the larger ones
    b -= 1; //first unchecked element before larger ones

    while(a < b){
    // Handle remaining elements sequentially
        // std::cout << "a is " << a-initial << "\n";
        if(*a > *b){
            std::swap(*a,*b); //put smaller element on left
        }
        a++;
        b--;

    }

    //If there's an odd number of elements, the final one will lie in the boundary.
}



int32_t get_SLAP_pivot(int32_t* arr_start,int32_t* which, int32_t* arr_end){
    double target = double(which-arr_start)/ double(arr_end - arr_start);
    // std::cout << "Target is" << target << "\n";
    // auto tail = arr_end;
    // auto tail = arr_start + ((arr_end-arr_start)/16);
    int tail_pos = truncate_bits(arr_end-arr_start);
    if(tail_pos <= MIN_SAMPLE_SIZE){
        //continue
    }else{
        tail_pos /= SAMPLE_RATIO;
        if(tail_pos < MIN_SAMPLE_SIZE){
            tail_pos = MIN_SAMPLE_SIZE;
        }
    }
    auto tail = arr_start + tail_pos;

    // auto tail = arr_end;
    // if(arr_end-arr_start > 16384){
    //     tail = arr_start + 16384;
    // }

    if(target < 0.38){
        // std::cout << "Entering loop 1\n";
        while(tail > (arr_start+1)){
            int* a = &(*arr_start);
            int* b = &(*tail);
            vectorMin(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
            b = &(*tail);
            vectorMax(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
        }

    }else{
        // std::cout << "Entering loop 2\n";
        while(tail > (arr_start+1)){
            // std::cout << "Tail distance: " << tail - arr_start << "\n";
            int* a = &(*arr_start);
            int* b = &(*tail);
            vectorMax(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
            b = &(*tail);
            vectorMin(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;

        }

    }
    return *arr_start;   
}


template <typename It>
void vec_SLAP(It arr_start,It which, It arr_end){ //which is a pointer to the position of the value we want

    // std::cout << "Called\n";

    auto original_end = arr_end;


    // std::cout << "Called on " << arr_end - arr_start << "elements\n";

    //Starting with larger-elimination picks a pivot around 0.38
    //Starting with smaller-elimination picks a pivot around 0.62

    double target = double(which-arr_start)/ double(arr_end - arr_start);
    // std::cout << "Target is" << target << "\n";
    auto tail = arr_start + truncate_bits(arr_end-arr_start);
    if(target < 0.38){
        // std::cout << "Entering loop 1\n";
        while(tail > (arr_start+1)){
            int* a = &(*arr_start);
            int* b = &(*tail);
            vectorMin(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
            b = &(*tail);
            vectorMax(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
        }

    }else{
        // std::cout << "Entering loop 2\n";
        while(tail > (arr_start+1)){
            // std::cout << "Tail distance: " << tail - arr_start << "\n";
            int* a = &(*arr_start);
            int* b = &(*tail);
            vectorMax(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;
            b = &(*tail);
            vectorMin(a,b);
            tail = (1 + tail - arr_start)/2 + arr_start;

        }

    }

    //pivot now at arr_start
    auto new_pos = partition(arr_start,original_end, arr_start);
    // auto pivot_locs = fancy_partition(arr_start,original_end, arr_start);

    if(which < new_pos){
        return vec_SLAP(arr_start, which, new_pos);
    }else if(which==new_pos){
        return;
    }else{
        return vec_SLAP(new_pos+1, which, arr_end);
    }    

}
