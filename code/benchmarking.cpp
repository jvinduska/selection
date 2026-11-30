#include <algorithm>
#include <iostream>
#include <vector>
#include <utility>
#include <random>
#include <iostream>
#include <chrono>
#include <fstream>
#include <string>
#include <functional>

#include "slapselect.hpp"
#include "skewslap.hpp"
#include "quickselect.hpp"
#include "med_of_med.hpp"
#include "CDhybrid.hpp"

#include "x86-simd-sort/src/x86simdsort-static-incl.h"

bool use_slap = true;


std::vector<int> nums = {9, 1, 8, 2, 7, 3, 6, 4, 5};

//Used for array generation and for quickselect pivot
unsigned int start_seed = 123456;


std::vector<int>* get_shuffled_vector(int size, unsigned int seed){
    auto v = new std::vector<int> (size);

    // random engine
    // std::random_device rd;
    // std::mt19937 gen(rd());

    std::mt19937 gen(seed);

    for(int i = 0; i < size; i++){
        (*v)[i] = i;
    }

    std::shuffle(v->begin(),v->end(),gen);

    return v;
}


std::vector<int>* get_rand_vector(int size, unsigned int seed){
    auto v = new std::vector<int> (size);

    // random engine
    // std::random_device rd;
    // std::mt19937 gen(rd());

    std::mt19937 gen(seed);

    // distribution (e.g., numbers from 1 to 100)
    // std::uniform_int_distribution<int> dist(1, 100);
    std::uniform_int_distribution<int> dist(1, 100000000);

    // fill vector
    for (int i = 0; i < size; i++) {
        (*v)[i] = dist(gen);
    }

    return v;
}


//Authors used 10,000,000 randomly permuted distinct integers; 1000 trials
template <typename Func>
std::vector<std::vector<int64_t>*>* time_runs(int trials, std::vector<Func> funcs, int arr_size = 10'000'000, bool high_percentile = false) {

    std::vector<std::vector<int64_t>*>* table = new std::vector<std::vector<int64_t>*>;
    for(int x = 0; x < funcs.size(); x++){
        auto times = new std::vector<int64_t> (trials);
        table->push_back(times);
    }

    // //For intel one
    // auto times = new std::vector<int64_t> (trials);
    // table->push_back(times);
    // //For intel my hybrid
    // auto times2 = new std::vector<int64_t> (trials);
    // table->push_back(times2);

    for(int i = 0; i < trials; i++){

        // std::cout << "Live!";

        if( (i+1) % 10 == 0){
            std::cout << "Starting run " << i+1 << std::endl;
        }

        for(int x = 0; x < funcs.size(); x++){
            // auto v = get_rand_vector(arr_size, start_seed + i);
            auto v = get_shuffled_vector(arr_size, start_seed + i);

            Func func = (funcs)[x];


            // Record start time
            auto start = std::chrono::high_resolution_clock::now();

            int target = (arr_size/2);
            if(high_percentile){
                func((*v).begin(), (*v).begin() + (arr_size*95/100), (*v).end());
                target = (arr_size*95/100);
            }else{
                func((*v).begin(), (*v).begin() + (arr_size/2), (*v).end());
            }
            
            if((*v)[target] != target){
                std::cerr << "Expected " << target << ", got " <<  (*v)[target] << "on function" << x << "\n";
                exit(1);
            }

            // Record end time
            auto end = std::chrono::high_resolution_clock::now();

            // Calculate duration in desired units (e.g., milliseconds)
            auto duration = std::chrono::duration_cast<std::chrono::nanoseconds> (end - start);


            (*((*table)[x]))[i] = duration.count(); 
            delete v;
        }


        // auto v = get_shuffled_vector(arr_size, start_seed + i);
        // auto start = std::chrono::high_resolution_clock::now();

        // int target = (arr_size/2);
        // use_slap = false;
        // if(high_percentile){
        //     x86simdsortStatic::qselect(&(*(*v).begin()), (arr_size*95/100), arr_size);
        //     target = (arr_size*95/100);
        // }else{
        //     x86simdsortStatic::qselect(&(*(*v).begin()), (arr_size/2), arr_size);
        // }
            
        // if((*v)[target] != target){
        //     std::cerr << "Expected " << target << ", got " <<  (*v)[target] << "on intel\n";
        //     exit(1);
        // }

        // // Record end time
        // auto end = std::chrono::high_resolution_clock::now();

        // // Calculate duration in desired units (e.g., milliseconds)
        // auto duration = std::chrono::duration_cast<std::chrono::nanoseconds> (end - start);



        // (*((*table)[funcs.size()]))[i] = duration.count(); 

        // delete v;

        // //My hybrid:
        // v = get_shuffled_vector(arr_size, start_seed + i);
        // start = std::chrono::high_resolution_clock::now();

        // target = (arr_size/2);
        // use_slap = true;
        // if(high_percentile){
        //     x86simdsortStatic::qselect(&(*(*v).begin()), (arr_size*95/100), arr_size);
        //     target = (arr_size*95/100);
        // }else{
        //     x86simdsortStatic::qselect(&(*(*v).begin()), (arr_size/2), arr_size);
        // }
            
        // if((*v)[target] != target){
        //     std::cerr << "Expected " << target << ", got " <<  (*v)[target] << "on intel-SLAP\n";
        //     exit(1);
        // }

        // // Record end time
        // end = std::chrono::high_resolution_clock::now();

        // // Calculate duration in desired units (e.g., milliseconds)
        // duration = std::chrono::duration_cast<std::chrono::nanoseconds> (end - start);



        // (*((*table)[funcs.size()+1]))[i] = duration.count(); 

        // delete v;




    }

    return table;
}

template <typename It>
void x86_wrapper_default(It arr_start,It which, It arr_end){
    use_slap = false;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

template <typename It>
void x86_wrapper_slap_full(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 1;
    MIN_SAMPLE_SIZE = 1;
    use_slap = true;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

template <typename It>
void x86_wrapper_slap_8(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 8;
    MIN_SAMPLE_SIZE = 1;
    use_slap = true;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

template <typename It>
void x86_wrapper_slap_16(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 16;
    MIN_SAMPLE_SIZE = 1;
    use_slap = true;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

template <typename It>
void x86_wrapper_slap_4k(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = INT32_MAX;
    MIN_SAMPLE_SIZE = 4096;
    use_slap = true;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

template <typename It>
void x86_wrapper_slap_1k(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = INT32_MAX;
    MIN_SAMPLE_SIZE = 1024;
    use_slap = true;
    x86simdsortStatic::qselect(&(*arr_start), (which-arr_start), arr_end-arr_start);
}

//TODO: smart_slap use the same SAMPLE_RATIO and MIN_SAMPLE_SIZE and set wrappers for those too
template <typename It>
void wrapper_smart_slap_full(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 1;
    MIN_SAMPLE_SIZE = 1;
    smart_SLAP(arr_start,which,arr_end);
}

template <typename It>
void wrapper_smart_slap_8(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 8;
    MIN_SAMPLE_SIZE = 1;
    smart_SLAP(arr_start,which,arr_end);
}

template <typename It>
void wrapper_smart_slap_16(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = 16;
    MIN_SAMPLE_SIZE = 1;
    smart_SLAP(arr_start,which,arr_end);
}

template <typename It>
void wrapper_smart_slap_4k(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = INT32_MAX;
    MIN_SAMPLE_SIZE = 4096;
    smart_SLAP(arr_start,which,arr_end);
}

template <typename It>
void wrapper_smart_slap_1k(It arr_start,It which, It arr_end){
    SAMPLE_RATIO = INT32_MAX;
    MIN_SAMPLE_SIZE = 1024;
    smart_SLAP(arr_start,which,arr_end);
}



int main(int argc, char** argv) {
    if( argc > 4 ){
        std::cerr << "usage: ./main output.csv num_trials array_size\n";
        return 1;
    }
    std::string outfile = "output.csv";

    if(argc >= 2){
        outfile = argv[1];
    }

    int trials = 100;
    if(argc >= 3){
        trials = std::stoi(argv[2]);
    }

    int arr_size = 10'000'000;
    if(argc >= 4){
        arr_size = std::stoi(argv[3]);
    }
    std::cout << "Running " << trials << " trials on array size " << arr_size << "\n";


    //Seed the random value for quickselect pivot
    quickselect_gen = std::mt19937(start_seed);

    //This snipped was clarified/generated by AI
    using It = std::vector<int>::iterator;   // or int*, whatever your benchmark actually iterates over
    using Func = std::function<void(It, It, It)>;

    std::vector<Func> fns = {
        quickselect<It>,
        med_of_med<It>,
        SLAP_select<It>,
        [](It a, It w, It e) { std::nth_element(a, w, e); },
        // sandwich_SLAP<It>,
        // vec_SLAP<It>
        wrapper_smart_slap_full<It>,
        wrapper_smart_slap_8<It>,
        wrapper_smart_slap_16<It>,
        wrapper_smart_slap_4k<It>,
        wrapper_smart_slap_1k<It>,

        x86_wrapper_default<It>,
        x86_wrapper_slap_full<It>,
        x86_wrapper_slap_8<It>,
        x86_wrapper_slap_16<It>,
        x86_wrapper_slap_4k<It>,
        x86_wrapper_slap_1k<It>,
    };
    //End disclaimer

    // std::vector<std::string> names = {"quickselect","med_of_med","SLAP","nth_element","sandwich_SLAP","vec_SLAP","x86q","x86q_SLAP"};
    std::vector<std::string> names = {
        "quickselect",
        "med_of_med",
        "SLAP",
        "nth_element",
        "smart_SLAP",
        "smart_SLAP_8th",
        "smart_SLAP_16th",
        "smart_SLAP_4k",
        "smart_SLAP_1k",
        "x86q",
        "x86q_SLAP",
        "x86q_SLAP_8th",
        "x86q_SLAP_16th",
        "x86q_SLAP_4k",
        "x86q_SLAP_1k",
    };

    auto res = time_runs(trials, fns, arr_size);

    // auto fns = new std::vector<Func> {quickselect, med_of_med, SLAP_select, std::nth_element, vec_SLAP}
    // std::cout << "on quickselect... \n";
    // auto q_times = time_runs(trials, quickselect<std::vector<int>::iterator>,arr_size);
    // std::cout << "on median of medians... \n";
    // auto mom_times = time_runs(trials, med_of_med<std::vector<int>::iterator>,arr_size);
    // std::cout << "on SLAP... \n";
    // auto SLAP_times = time_runs(trials, SLAP_select<std::vector<int>::iterator>,arr_size);
    // std::cout << "on nth_element... \n";
    // auto nth_times = time_runs(trials, std::nth_element<std::vector<int>::iterator>,arr_size);
    // std::cout << "on CDhybrid... \n";
    // auto hybrid_times = time_runs(trials, CD_hybrid<std::vector<int>::iterator>,arr_size);
    // // std::cout << "on skew_SLAP... \n";
    // // auto skew_times = time_runs(trials, skew_SLAP_select<std::vector<int>::iterator>,arr_size);
    // std::cout << "on smart_SLAP... \n";
    // auto smart_times = time_runs(trials, smart_SLAP<std::vector<int>::iterator>,arr_size);

    // // std::cout << "on sandwich_SLAP... \n";
    // // auto sandwich_times = time_runs(trials, sandwich_SLAP<std::vector<int>::iterator>,arr_size);
    // std::cout << "on vec_SLAP... \n";
    // auto vec_times = time_runs(trials, vec_SLAP<std::vector<int>::iterator>,arr_size);


            // qselect(arr, k, size, hasnan, descending, nans_last);


        std::ofstream file(outfile);
        file << "Trials:," << trials << ",Array Size:," << arr_size << "\n";
        // file << "quickselect,std::nth,SLAP,med_of_med,CDhybrid,smart_SLAP,vec_SLAP\n";
        for(auto x : names){
            file << x << ",";
        }
        file << "\n";

        // auto z = (*((*res)[0]))[0];
        for(int i = 0; i < trials; i++){
            for(int j = 0; j < res->size(); j++){
                file << (*((*res)[j]))[i] << ",";
            }
            file << "\n";
        }

        // // file << "quickselect,SLAP,skew_SLAP\n";
        // // file << "algorithm, time(ms),\n ";
        // for (size_t i = 0; i < (*q_times).size(); ++i)
        // {
        //     // file << "quickselect, " << (*q_times)[i] << ",\n ";
        //     // file << "MoM, " << (*mom_times)[i] << ",\n ";
        //     // file << "SLAP, " << (*PIE_times)[i] << ",\n ";
        //     // file << "nth, " << (*nth_times)[i] << ",\n ";
        //     file << (*q_times)[i] << ",";
        //     file << (*nth_times)[i] << ",";
        //     file << (*SLAP_times)[i] << ",";
        //     file << (*mom_times)[i] << ",";
        //     file << (*hybrid_times)[i] << ",";
        //     // file << (*skew_times)[i] << "\n";
        //     file << (*smart_times)[i] << ",";
        //     // file << (*sandwich_times)[i] << ",";
        //     file << (*vec_times)[i] << "\n";
        // }

        // std::cout << "Size: " << sizeof(int) << "\n";
        // auto v = new std::vector<int> (100);

        // for(int i = 0; i < 100; i++){
        //     (*v)[i] = i;
        // }

        // vectorMax( &(*(v->begin())) , &(*(v->end())));

        // for(int i = 0; i < 100; i++){
        //     std::cout<< (*v)[i] << ", ";
        // }
        // std::cout << "\n";



    // std::vector<int> nums = {9, 1, 8, 2, 7, 3, 6, 4, 5};

    // Find the element that would be at index 4 in sorted order
    // (the 5th smallest element)
    // std::nth_element(nums.begin(), nums.begin() + 4, nums.end());
    // PIE_select(nums.begin(), nums.begin() + 4, nums.end());

    // std::cout << "5th smallest element: " << nums[4] << "\n";

    // std::cout << nth << "th smallest element: " << (*v)[nth-1] << "\n";

    // std::cout << "Array after nth_element:\n";
    // std::cout << "Pivot: " << *(nums.begin() + 8) << "\n";
    // partition(nums.begin(), nums.end(), nums.begin() + 8);

    // std::cout << "Array after selection:\n";
    // for (int n : (*v)) {
    //     std::cout << n << " ";
    // }
    // std::cout << "\n";



}


