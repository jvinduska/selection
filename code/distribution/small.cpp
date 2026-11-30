#include <iostream>
#include <vector>
#include <utility>
#include <random>
#include <iostream>
#include <chrono>
#include <fstream>
#include <string>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <chrono>

void save_dists(std::string outfile, std::vector<std::vector<double> *>* dists, int count);
double future_survival_odds(int k, int count, bool eliminate_larger, std::vector<double>* next_round_odds);
double p_survive(int rank, int n, bool eliminate_larger);

template <typename Iter>
typename std::iterator_traits<Iter>::value_type
log_sum_exp(Iter begin, Iter end);

int main(int argc, char** argv){
    std::cout << "Hello world!\n";
    // return 0;

    //distribution n has 2^n elements; we'll calculate up to 2^20 ~= 1M elements 
    std::vector<std::vector<double> *> dists = std::vector<std::vector<double>*>(20);
    // dists[0] = new std::vector<double> {1};
    //log-probs
    dists[0] = new std::vector<double> {0};

    //Assume the last two elements are decided with larger-elimination
    // dists[1] = new std::vector<double> {1,0};
    // 
    dists[1] = new std::vector<double> {0,-INFINITY};

    int i = 2;
    for(i = 2; i<=20; i++){
        auto start = std::chrono::high_resolution_clock::now();
        int count = std::pow(2,i);

        //Even numbered cycles use smaller-elimination, odd numbers use larger-elimination
        bool eliminate_larger = ((i%2)!=0);

        dists[i] = new std::vector<double>(count,0); //Initialize size and explicitly fill with zeros
        //Fill with survival-to-end probablity. 

        std::vector<double>* next_round_odds = dists[i-1];
        std::vector<double>* this_round_odds = dists[i];
        for(int k = 0; k < count; k++){
            //Probability of surviving this round (log-odds)
            double p_survive_this = std::log(p_survive(k,count,eliminate_larger));

            //Probability of surviving to the end, given it survives this round
            double p_survive_all_future = future_survival_odds(k,count,eliminate_larger, next_round_odds);

            //Update this rank's odds (still log-odds)
            (*this_round_odds)[k] = p_survive_this + p_survive_all_future;

            //transform back from log probability
            // std::cout << "survival odds after rank " << k+1 << ": " << std::exp(p_survive_all_future) << "\n";
            // std::cout << "odds of surviving this " << std::exp(p_survive_this) << "\n";
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        std::cout << "Calculated for n="<< count << " in " << elapsed.count() << " ms\n";
        //When rounds start taking more than 2 seconds, give the option to quit
        if(elapsed.count() > 2000){
            std::cout << "Enter 1 to continue, 0 to terminate\n";
            int response = 0;
            std::cin >> response;
            if(response != 1){
                i++; //set counter to one more than actual
                break;
            }
        }
    }
    save_dists("distribution.csv", &dists, i);
    return 0;
}

void save_dists(std::string outfile, std::vector<std::vector<double> *> * dists, int count){
    std::ofstream file(outfile);
    //Header of Rank n=1 n=2 n=4 ...
    file << "Rank,";
    int size = 1;
    for(int i = 0; i < count; i++){
        file << "n=" << size << ",";
        size *= 2;
    }
    file << "\n";

    //Up to the maximum number of entries
    for(int i = 0; i < size; i++){
        //Lead with the rank
        file << (i+1) << ",";
        //For each distribution
        for(int c = 0; c < count; c++){
            auto dist = (*dists)[c];
            //If it has values at this rank,
            if(i < dist->size()){
                //Write the value, converted back from log-odds
                file << std::exp((*dist)[i]) << ",";
            }else{
                //Otherwise write an empty cell
                file << ",";
            }
        }
        //And proceed to next rank
        file << "\n";
    }

}

double p_survive(int rank, int n, bool eliminate_larger){
    rank += 1;
    if(eliminate_larger){
        return (double(n-rank)/double(n-1)); //odds of pair with larger
    }else{
        return 1.0 - (double(n-rank)/double(n-1));
    }
}

// std::vector<double> * rank_probs(int from_rank, int from_count, bool eliminate_larger){
//     int L = from_count - from_rank;
//     int S = from_rank - 1;
//     int j = std::min(L, S);
//     int x = std::max((L-S)/2,0);
//     int start = from_count - j - x;

//     if 
// }

double future_survival_odds(int k, int count, bool eliminate_larger, std::vector<double>* next_round_odds){
    std::vector<double>* probs = new std::vector<double>(count/2,-INFINITY); 
    k += 1; //starting index is 1
    int L = count - k;
    int S = k - 1;
    int n = (count-2)/2; //number of pairs
    if(eliminate_larger){
        //K must be paired with element of L
        L--;
    }else{
        S--;
    }

    // bool forced_mismatch = false;
    // if(L%2==1){
    //     L--;
    //     S--;
    //     forced_mismatch = true;
    // }
    int min_twins = std::abs(L-S)/2;
    int max_twins = int(L/2) + int(S/2);
    // std::cout << "L: " << L << " and S: " << S << "\n";
    // std::cout << "min twins: " << min_twins << "\n";
    // std::cout << "max twins: " << max_twins << "\n";
    // std::cout << "rank " << k << " could go to...\n";

    auto p_base = std::lgamma(n+1) + std::lgamma(L+1) + std::lgamma(S+1) - std::lgamma((2*n)+1);
    // std::cout << std::lgamma(n+1) << ", " << std::lgamma(L+1) << ", " << std::lgamma(S+1) << ", " << std::lgamma((2*n)+1) << "\n";

    //need to account for each increment of i inteoducing TWO new twins
    for(int i = 0; (2*i) + min_twins <= max_twins; i++){
        auto p_var = std::log(2)*(n-(min_twins+i+i)) - (std::lgamma(min_twins+i+1) + std::lgamma(i+1) + std::lgamma(1+n-(min_twins+i+i)));
        // std::cout << std::log(2)*(n-(min_twins+i+i))  << ", " << std::lgamma(min_twins+i+i+1) << ", " << std::lgamma(i+i+1) << std::lgamma(1+n-(min_twins+i+i)) << "\n";

        auto p_this_path = p_base + p_var;
        int new_S;
        int new_L;

        if(eliminate_larger){
            if(L>=S){
                new_L = min_twins + i;
                new_S = ((count-2)/2) - new_L; //new rank - 1
            }else{
                new_L = i;
                new_S = ((count-2)/2) - new_L;
            }
        }else{
            if(L>=S){
                new_S = i;
            }else{
                new_S = min_twins + i;
            }
        }
        // std::cout << "\t" << new_S+1 << " with odds " << std::exp(p_this_path) << "\n\t";
        // std::cout << p_var << ", " << p_base << ", " << p_this_path << "\n"; 
        //survival odds continuing from this rank
        auto p_survival_continues = (*next_round_odds)[new_S];
        // std::cout << "Odds of making it after that: " << std::exp(p_survival_continues) << "\n"; 
        (*probs)[new_S] = (p_survival_continues + p_this_path); //sum sinc3 we're working with log probabilities
    }

    //do logsumexp on probs to get the cumulative possibility of survival
    double survival_odds = log_sum_exp(probs->begin(), probs->end());
    delete probs;
    // std::cout << "cumulative survival odds: " << std::exp(survival_odds) << "\n";
    return survival_odds;
}

//From https://stackoverflow.com/questions/45943750/calculating-log-sum-exp-function-in-c
template <typename Iter>
typename std::iterator_traits<Iter>::value_type
log_sum_exp(Iter begin, Iter end)
{
  using VT = typename std::iterator_traits<Iter>::value_type;
  if (begin==end) return VT{};
  using std::exp;
  using std::log;
  auto max_elem = *std::max_element(begin, end);
  auto sum = std::accumulate(begin, end, VT{}, 
     [max_elem](VT a, VT b) { return a + exp(b - max_elem); });

  if(max_elem == -INFINITY){
    return -INFINITY;
  }
  return max_elem + log(sum);
}