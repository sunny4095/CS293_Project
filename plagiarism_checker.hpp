// #include "structures.hpp"
// // -----------------------------------------------------------------------------
// #include <vector>
// #include <thread>
// #include <mutex>
// #include <condition_variable>
// #include <chrono>
// #include <map>
// #include <iostream>
// #include <algorithm> 
// // You are free to add any STL includes above this comment, below the --line--.
// // DO NOT add "using namespace std;" or include any other files/libraries.
// // Also DO NOT add the include "bits/stdc++.h"

// // OPTIONAL: Add your helper functions and classes here

// class plagiarism_checker_t {
//     // You should NOT modify the public interface of this class.
// public:
//     plagiarism_checker_t(void);
//     plagiarism_checker_t(std::vector<std::shared_ptr<submission_t>> 
//                             __submissions);
//     ~plagiarism_checker_t(void);
//     void add_submission(std::shared_ptr<submission_t> __submission);

// protected:
//     // TODO: Add members and function signatures here
//     std::vector<std::shared_ptr<submission_t>> reference_submissions;
//     std::vector<std::shared_ptr<submission_t>> submissions;
//     std::map<int, std::chrono::system_clock::time_point> timestamps;
//     std::vector<int> tokens;
//     std::mutex mtx;
//     int thread_counter=0;

//     void check_plagiarism(std::shared_ptr<submission_t> new_submission);
//     bool check_direct_plag(std::shared_ptr<submission_t> submission1, std::shared_ptr<submission_t> submission2);
//     bool find_patchwork(std::shared_ptr<submission_t> submission);

//     // End TODO
// };

#include "structures.hpp"
// -----------------------------------------------------------------------------
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <map>
#include <iostream>
#include <algorithm> 
// You are free to add any STL includes above this comment, below the --line--.
// DO NOT add "using namespace std;" or include any other files/libraries.
// Also DO NOT add the include "bits/stdc++.h"

// OPTIONAL: Add your helper functions and classes here

class plagiarism_checker_t {
    // You should NOT modify the public interface of this class.
public:
    plagiarism_checker_t(void);
    plagiarism_checker_t(std::vector<std::shared_ptr<submission_t>> 
                            __submissions);
    ~plagiarism_checker_t(void);
    void add_submission(std::shared_ptr<submission_t> __submission);

protected:
    // TODO: Add members and function signatures here
    std::vector<std::shared_ptr<submission_t>> reference_submissions;
    std::vector<std::shared_ptr<submission_t>> submissions;
    std::map<int, std::chrono::system_clock::time_point> timestamps;
    std::vector<int> tokens;
    std::mutex mtx;
    std::mutex _mtx;
    std::map<int,std::shared_ptr<submission_t>> Flagged;
    int thread_counter=0;

    void check_plagiarism(std::shared_ptr<submission_t> new_submission);
    bool check_direct_plag(std::shared_ptr<submission_t> submission1, std::shared_ptr<submission_t> submission2);
    bool find_patchwork(std::shared_ptr<submission_t> submission, std::vector<int> old_tokens);

    // End TODO
};




              
