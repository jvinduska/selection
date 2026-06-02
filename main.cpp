#include <algorithm>
#include <iostream>
#include <vector>
#include <utility>
#include <random>
#include <iostream>
#include <chrono>
#include <fstream>

#include "pieselect.hpp"
#include "quickselect.hpp"
#include "med_of_med.hpp"

std::vector<int> nums = {9, 1, 8, 2, 7, 3, 6, 4, 5};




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
std::vector<int64_t>* time_runs(int trials, Func func) {
    unsigned int start_seed = 123456;
    auto times = new std::vector<int64_t> (trials);

    for(int i = 0; i < trials; i++){

        auto v = get_rand_vector(10000000, start_seed + i);


        // Record start time
        auto start = std::chrono::high_resolution_clock::now();

        // Code to measure
        func((*v).begin(), (*v).begin() + (5000000), (*v).end());

        // Record end time
        auto end = std::chrono::high_resolution_clock::now();

        // Calculate duration in desired units (e.g., milliseconds)
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds> (end - start);

        (*times)[i] = duration.count();
        // std::cout << "Time taken: " << duration.count() << "ms" << std::endl;

        delete v;
    }

    return times;
}

int main() {
    int trials = 100;
    std::cout << "quickselect: \n";
    auto q_times = time_runs(trials, quickselect<std::vector<int>::iterator>);
    std::cout << "median of medians: \n";
    auto mom_times = time_runs(trials, med_of_med<std::vector<int>::iterator>);
    std::cout << "PIE: \n";
    auto PIE_times = time_runs(trials, PIE_select<std::vector<int>::iterator>);
    std::cout << "nth_element: \n";
    auto nth_times = time_runs(trials, std::nth_element<std::vector<int>::iterator>);



     std::ofstream file("results2.csv");
    file << "quickselect, med_of_med, SLAP, std::nth,\n ";
    // file << "algorithm, time(ms),\n ";
    for (size_t i = 0; i < (*q_times).size(); ++i)
    {
        // file << "quickselect, " << (*q_times)[i] << ",\n ";
        // file << "MoM, " << (*mom_times)[i] << ",\n ";
        // file << "SLAP, " << (*PIE_times)[i] << ",\n ";
        // file << "nth, " << (*nth_times)[i] << ",\n ";
        file << (*q_times)[i] << ", ";
        file << (*mom_times)[i] << ", ";
        file << (*PIE_times)[i] << ", ";
        file << (*nth_times)[i] << ",\n ";

    }

    // int n = 23;
    // int nth = 4;
    // auto v = get_rand_vector(n,1);
    // med_of_med((*v).begin(), (*v).begin() + (nth-1), (*v).end());
    // PIE_select((*v).begin(), (*v).begin() + 3, (*v).end());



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


    // partition(v->begin(),v->end(),(v->begin())+10);
    
    // std::cout << "Array after partition:\n";
    // for (int n : (*v)) {
    //     std::cout << n << " ";
    // }
    // std::cout << "\n";

}


