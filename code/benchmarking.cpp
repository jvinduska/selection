#include <algorithm>
#include <iostream>
#include <vector>
#include <utility>
#include <random>
#include <iostream>
#include <chrono>
#include <fstream>
#include <string>

#include "slapselect.hpp"
#include "skewslap.hpp"
#include "quickselect.hpp"
#include "med_of_med.hpp"
#include "CDhybrid.hpp"

std::vector<int> nums = {9, 1, 8, 2, 7, 3, 6, 4, 5};

//Used for array generation and for quickselect pivot
unsigned int start_seed = 123456;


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
std::vector<int64_t>* time_runs(int trials, Func func, int arr_size = 10'000'000) {
    auto times = new std::vector<int64_t> (trials);

    for(int i = 0; i < trials; i++){

        // std::cout << "Live!";

        if( (i+1) % 25 == 0){
            std::cout << "Starting run " << i+1 << std::endl;
        }

        auto v = get_rand_vector(arr_size, start_seed + i);


        // Record start time
        auto start = std::chrono::high_resolution_clock::now();

        func((*v).begin(), (*v).begin() + (arr_size/2), (*v).end());
        
        // Record end time
        auto end = std::chrono::high_resolution_clock::now();

        // Calculate duration in desired units (e.g., milliseconds)
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds> (end - start);

        (*times)[i] = duration.count();
        // std::cout << "Time taken: " << duration.count() << "ms" << std::endl;
        // std::cout << "Median is: " << *((*v).begin() + (arr_size/2)) << "\n";

        delete v;
    }

    return times;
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

    std::cout << "on quickselect... \n";
    auto q_times = time_runs(trials, quickselect<std::vector<int>::iterator>,arr_size);
    std::cout << "on median of medians... \n";
    auto mom_times = time_runs(trials, med_of_med<std::vector<int>::iterator>,arr_size);
    std::cout << "on SLAP... \n";
    auto SLAP_times = time_runs(trials, SLAP_select<std::vector<int>::iterator>,arr_size);
    std::cout << "on nth_element... \n";
    auto nth_times = time_runs(trials, std::nth_element<std::vector<int>::iterator>,arr_size);
    std::cout << "on CDhybrid... \n";
    auto hybrid_times = time_runs(trials, CD_hybrid<std::vector<int>::iterator>,arr_size);
    // std::cout << "on skew_SLAP... \n";
    // auto skew_times = time_runs(trials, skew_SLAP_select<std::vector<int>::iterator>,arr_size);

    std::ofstream file(outfile);
    file << "Trials:," << trials << ",Array Size:," << arr_size << "\n";
    file << "quickselect,std::nth,SLAP,med_of_med,CDhybrid\n";
    // file << "quickselect,SLAP,skew_SLAP\n";
    // file << "algorithm, time(ms),\n ";
    for (size_t i = 0; i < (*q_times).size(); ++i)
    {
        // file << "quickselect, " << (*q_times)[i] << ",\n ";
        // file << "MoM, " << (*mom_times)[i] << ",\n ";
        // file << "SLAP, " << (*PIE_times)[i] << ",\n ";
        // file << "nth, " << (*nth_times)[i] << ",\n ";
        file << (*q_times)[i] << ",";
        file << (*nth_times)[i] << ",";
        file << (*SLAP_times)[i] << ",";
        file << (*mom_times)[i] << ",";
        file << (*hybrid_times)[i] << "\n";
        // file << (*skew_times)[i] << "\n";
    }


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


