// #include "plagiarism_checker.hpp"
// // You should NOT add ANY other includes to this file.
// // Do NOT add "using namespace std;".

// // TODO: Implement the methods of the plagiarism_checker_t class

// plagiarism_checker_t::plagiarism_checker_t(void) {
//     thread_counter = 0;
// }

// plagiarism_checker_t::plagiarism_checker_t(std::vector<std::shared_ptr<submission_t>> __submission) {
//     for (auto &submission : __submission) {
//         reference_submissions.push_back(submission);
//         timestamps[submission->id] = std::chrono::system_clock::time_point{} ;// set the time of original submissions to a very old time
//         tokenizer_t submission_tokens(submission->codefile);
//         std::vector<int> token = submission_tokens.get_tokens();
//         tokens.insert(tokens.end(), std::make_move_iterator(token.begin()), std::make_move_iterator(token.end()));
//     }
// }

// plagiarism_checker_t::~plagiarism_checker_t(void) {
//     bool done = false;
//     while(!done) {
//         {
//             std::lock_guard<std::mutex> lock(mtx);
//             if (thread_counter == 0) done = true;
//         }
//     }
    
// }

// void plagiarism_checker_t::add_submission(std::shared_ptr<submission_t> __submission) {
//     {
//         std::lock_guard<std::mutex> lock(mtx);
//         timestamps[__submission->id] = std::chrono::system_clock::now();
//         submissions.push_back(__submission);
//         thread_counter++;
//     }
//     std::thread(&plagiarism_checker_t::check_plagiarism, this, __submission).detach();      
// }

// void plagiarism_checker_t::check_plagiarism(std::shared_ptr<submission_t> new_submission) {
//     bool flagged = false;

//     std::vector<std::shared_ptr<submission_t>> _submissions;
//     {
//         std::lock_guard<std::mutex> lock(mtx);
//         _submissions = submissions;
//     }

//     for (auto &old_submission : _submissions) {
//         if (old_submission->id == new_submission->id) continue;
//         if (std::chrono::duration_cast<std::chrono::seconds>(timestamps[new_submission->id] - timestamps[old_submission->id]) < std::chrono::seconds(0)) continue;
//         std::shared_ptr<submission_t> current = old_submission;
//         flagged = check_direct_plag(new_submission, old_submission);
//         if (flagged) {
//             if (std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id] - timestamps[old_submission->id]) < std::chrono::milliseconds(1050)) {
//                 std::cout<<"new : "<<new_submission->codefile<<std::endl;
//                 std::cout<<"old : "<<old_submission->codefile<<std::endl;
//                 new_submission->student->flag_student(new_submission);
//                 new_submission->professor->flag_professor(new_submission);
//                 old_submission->student->flag_student(old_submission);
//                 old_submission->professor->flag_professor(old_submission);
//             }
//             else {
//                 std::cout<<"else : "<<new_submission->codefile<<std::endl;
//                 new_submission->student->flag_student(new_submission);
//                 new_submission->professor->flag_professor(new_submission);
//             }
//             // new_submission->student->flag_student(new_submission);
//             // new_submission->professor->flag_professor(new_submission);
//             // if (std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id] - timestamps[old_submission->id]) < std::chrono::milliseconds(1050)) {
//             //     old_submission->student->flag_student(old_submission);
//             //     old_submission->professor->flag_professor(old_submission);
//             // }
//             {
//                 std::lock_guard<std::mutex> lock(mtx);
//                 thread_counter--;
//             }
//             return ;           
//         }
//     }

//     flagged = find_patchwork(new_submission);
//     if (flagged) {
//         std::cout<<"patchwork : "<<new_submission->codefile<<std::endl;
//         new_submission->student->flag_student(new_submission);
//         new_submission->professor->flag_professor(new_submission);
//         {
//             std::lock_guard<std::mutex> lock(mtx);
//             thread_counter--;
//         }
//         return ;
//     }



//     {
//         //update tokens vector if only the submission is not plagged
//         std::lock_guard<std::mutex> lock(mtx);
//         tokenizer_t new_tokens(new_submission->codefile);
//         std::vector<int> tok= new_tokens.get_tokens();
//         tokens.insert(tokens.end(), std::make_move_iterator(tok.begin()), std::make_move_iterator(tok.end()));
//     }

//     for (auto &original_submission : reference_submissions) {
//         flagged = check_direct_plag(original_submission, new_submission);
//         if (flagged) {
//             std::cout<<"reference : "<<new_submission->codefile<<std::endl;
//             new_submission->student->flag_student(new_submission);
//             new_submission->professor->flag_professor(new_submission);
//             {
//                 std::lock_guard<std::mutex> lock(mtx);
//                 thread_counter--;
//             } 
//             return ;
//         }
//     }



//     {
//         std::lock_guard<std::mutex> lock(mtx);
//         thread_counter--;
//     }

// }

// bool plagiarism_checker_t::check_direct_plag(std::shared_ptr<submission_t> submission1, std::shared_ptr<submission_t> submission2) {
//     tokenizer_t tokenize1(submission1->codefile);
//     tokenizer_t tokenize2(submission2->codefile);
//     std::vector<int> tokens1 = tokenize1.get_tokens();
//     std::vector<int> tokens2 = tokenize2.get_tokens();


//     //kmp table
//     auto build_kmp_table = [](const std::vector<int>& pattern) {
//         std::vector<int> lps(pattern.size(), 0);
//         int length = 0;
//         int i = 1;

//         while (i < pattern.size()) {
//             if (pattern[i] == pattern[length]) {
//                 ++length;
//                 lps[i] = length;
//                 ++i;
//             } else {
//                 if (length > 0) {
//                     length = lps[length - 1];
//                 } else {
//                     lps[i] = 0;
//                     ++i;
//                 }
//             }
//         }
//         return lps;
//     };

//     //pattern matching using KMP algorithm
//     auto kmp_search = [&](const std::vector<int>& text, const std::vector<int>& pattern) {
//         if (pattern.size() > text.size()) return false;

//         auto lps = build_kmp_table(pattern);
//         int i = 0, j = 0;

//         while (i < text.size()) {
//             if (text[i] == pattern[j]) {
//                 ++i;
//                 ++j;
//             }

//             if (j == pattern.size()) {
//                 return true; 
//             } else if (i < text.size() && text[i] != pattern[j]) {
//                 if (j > 0) {
//                     j = lps[j - 1];
//                 } else {
//                     ++i;
//                 }
//             }
//         }
//         return false;
//     };

//     //check for an exact match of length ≥ 75
//     if (tokens2.size() >= 75 && kmp_search(tokens1, tokens2)) {
//         return true;
//     }

//     //Check for ≥ 10 matches of length ≥ 15
//     int matches = 0;
//     const int match_length = 15;
//     for (size_t i = 0; i <= tokens1.size() - match_length; ++i) {
//         std::vector<int> pattern(tokens1.begin() + i, tokens1.begin() + i + match_length);
//         if (kmp_search(tokens2, pattern)) {
//             ++matches;
//             if (matches >= 10) return true;
//         }
//     }

//     return false;
// }



// bool plagiarism_checker_t::find_patchwork(std::shared_ptr<submission_t> submission) {
//     if (tokens.empty()) return false;
//     tokenizer_t tokenizer(submission->codefile);
//     auto new_tokens = tokenizer.get_tokens();

//     const int match_length = 15;
//     const int patchwork_threshold = 20;
//     int patchwork_matches = 0;

//     //kmp table
//     auto build_kmp_table = [](const std::vector<int>& pattern) {
//         std::vector<int> lps(pattern.size(), 0); 
//         int length = 0;
//         int i = 1;

//         while (i < pattern.size()) {
//             if (pattern[i] == pattern[length]) {
//                 ++length;
//                 lps[i] = length;
//                 ++i;
//             } else {
//                 if (length > 0) {
//                     length = lps[length - 1];
//                 } else {
//                     lps[i] = 0;
//                     ++i;
//                 }
//             }
//         }
//         return lps;
//     };

//     // pattern matching using KMP algorithm
//     auto kmp_search = [&](const std::vector<int>& text, const std::vector<int>& pattern) {
//         auto lps = build_kmp_table(pattern);
//         int i = 0, j = 0;

//         while (i < text.size()) {
//             if (text[i] == pattern[j]) {
//                 ++i;
//                 ++j;
//             }

//             if (j == pattern.size()) {
//                 return true; 
//             } else if (i < text.size() && text[i] != pattern[j]) {
//                 if (j > 0) {
//                     j = lps[j - 1];
//                 } else {
//                     ++i;
//                 }
//             }
//         }
//         return false; 
//     };

//     //sliding window over the new_tokens to find patchwork matches
//     for (int i = 0; i <= new_tokens.size() - match_length; ++i) {
//         std::vector<int> pattern(new_tokens.begin() + i, new_tokens.begin() + i + match_length);
//         if (kmp_search(tokens, pattern)) {
//             ++patchwork_matches;
//             if (patchwork_matches > patchwork_threshold) {
//                 return true; 
//             }
//         }
//     }

//     return false; 
// }

#include "plagiarism_checker.hpp"
// You should NOT add ANY other includes to this file.
// Do NOT add "using namespace std;".

// TODO: Implement the methods of the plagiarism_checker_t class

plagiarism_checker_t::plagiarism_checker_t(void) {
    thread_counter = 0;
}

plagiarism_checker_t::plagiarism_checker_t(std::vector<std::shared_ptr<submission_t>> __submission) {
    for (auto &submission : __submission) {
        reference_submissions.push_back(submission);
        timestamps[submission->id] = std::chrono::system_clock::time_point{} ;// set the time of original submissions to a very old time
        tokenizer_t submission_tokens(submission->codefile);
        std::vector<int> token = submission_tokens.get_tokens();
        tokens.insert(tokens.end(), std::make_move_iterator(token.begin()), std::make_move_iterator(token.end()));
    }
}

plagiarism_checker_t::~plagiarism_checker_t(void) {
    bool done = false;
    while(!done) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (thread_counter == 0) done = true;
        }
    }
    for (auto &flag : Flagged) {
        flag.second->student->flag_student(flag.second);
        flag.second->professor->flag_professor(flag.second);
    }
    
}

void plagiarism_checker_t::add_submission(std::shared_ptr<submission_t> __submission) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        timestamps[__submission->id] = std::chrono::system_clock::now();
        submissions.push_back(__submission);
        thread_counter++;
    }
    std::thread(&plagiarism_checker_t::check_plagiarism, this, __submission).detach();      
}

void plagiarism_checker_t::check_plagiarism(std::shared_ptr<submission_t> new_submission) {
    bool flagged = false;

    std::vector<std::shared_ptr<submission_t>> _submissions;
    std::vector<int> old_tokens;
    {
        std::lock_guard<std::mutex> lock(mtx);
        _submissions = submissions;
        old_tokens = tokens;
    }

    for (auto &old_submission : _submissions) {
        if (old_submission->id == new_submission->id) continue;
        if (std::chrono::duration_cast<std::chrono::seconds>(timestamps[new_submission->id] - timestamps[old_submission->id]) < std::chrono::seconds(0)) continue;
        std::shared_ptr<submission_t> current = old_submission;
        flagged = check_direct_plag(new_submission, old_submission);
        if (flagged) {
            if (std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id] - timestamps[old_submission->id]) < std::chrono::milliseconds(1050)) {
                {
                    std::lock_guard<std::mutex> lock(_mtx);
                    Flagged[(std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id].time_since_epoch())).count()] = new_submission;
                    Flagged[(std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id].time_since_epoch())).count() - 1] = old_submission;
                }
            }
            else {
                {
                    std::lock_guard<std::mutex> lock(_mtx);
                    Flagged[(std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id].time_since_epoch())).count()] = new_submission;
                }
            }
            {
                std::lock_guard<std::mutex> lock(mtx);
                thread_counter--;
            }
            return ;           
        }
    }

    flagged = find_patchwork(new_submission, old_tokens);
    if (flagged) {

        {
            std::lock_guard<std::mutex> lock(_mtx);
            Flagged[(std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id].time_since_epoch())).count()] = new_submission;
        }
        {
            std::lock_guard<std::mutex> lock(mtx);
            thread_counter--;
        }
        return ;
    }



    {
        //update tokens vector if only the submission is not plagged
        std::lock_guard<std::mutex> lock(mtx);
        tokenizer_t new_tokens(new_submission->codefile);
        std::vector<int> tok= new_tokens.get_tokens();
        tokens.insert(tokens.end(), std::make_move_iterator(tok.begin()), std::make_move_iterator(tok.end()));
    }

    for (auto &original_submission : reference_submissions) {
        flagged = check_direct_plag(original_submission, new_submission);
        if (flagged) {
            {
                std::lock_guard<std::mutex> lock(_mtx);
                Flagged[(std::chrono::duration_cast<std::chrono::milliseconds>(timestamps[new_submission->id].time_since_epoch())).count()] = new_submission;
            }
            {
                std::lock_guard<std::mutex> lock(mtx);
                thread_counter--;
            } 
            return ;
        }
    }



    {
        std::lock_guard<std::mutex> lock(mtx);
        thread_counter--;
    }

}

bool plagiarism_checker_t::check_direct_plag(std::shared_ptr<submission_t> submission1, std::shared_ptr<submission_t> submission2) {
    tokenizer_t tokenize1(submission1->codefile);
    tokenizer_t tokenize2(submission2->codefile);
    std::vector<int> tokens1 = tokenize1.get_tokens();
    std::vector<int> tokens2 = tokenize2.get_tokens();


    //kmp table
    auto build_kmp_table = [](const std::vector<int>& pattern) {
        std::vector<int> lps(pattern.size(), 0);
        int length = 0;
        int i = 1;

        while (i < pattern.size()) {
            if (pattern[i] == pattern[length]) {
                ++length;
                lps[i] = length;
                ++i;
            } else {
                if (length > 0) {
                    length = lps[length - 1];
                } else {
                    lps[i] = 0;
                    ++i;
                }
            }
        }
        return lps;
    };

    //pattern matching using KMP algorithm
    auto kmp_search = [&](const std::vector<int>& text, const std::vector<int>& pattern) {
        if (pattern.size() > text.size()) return false;

        auto lps = build_kmp_table(pattern);
        int i = 0, j = 0;

        while (i < text.size()) {
            if (text[i] == pattern[j]) {
                ++i;
                ++j;
            }

            if (j == pattern.size()) {
                return true; 
            } else if (i < text.size() && text[i] != pattern[j]) {
                if (j > 0) {
                    j = lps[j - 1];
                } else {
                    ++i;
                }
            }
        }
        return false;
    };

    //check for an exact match of length ≥ 75
    if (tokens2.size() >= 75 && kmp_search(tokens1, tokens2)) {
        return true;
    }

    //Check for ≥ 10 matches of length ≥ 15
    int matches = 0;
    const int match_length = 15;
    for (size_t i = 0; i <= tokens1.size() - match_length; ++i) {
        std::vector<int> pattern(tokens1.begin() + i, tokens1.begin() + i + match_length);
        if (kmp_search(tokens2, pattern)) {
            ++matches;
            if (matches >= 10) return true;
        }
    }

    return false;
}



bool plagiarism_checker_t::find_patchwork(std::shared_ptr<submission_t> submission, std::vector<int> old_tokens) {
    if (old_tokens.empty()) return false;
    tokenizer_t tokenizer(submission->codefile);
    auto new_tokens = tokenizer.get_tokens();

    const int match_length = 15;
    const int patchwork_threshold = 20;
    int patchwork_matches = 0;

    //kmp table
    auto build_kmp_table = [](const std::vector<int>& pattern) {
        std::vector<int> lps(pattern.size(), 0); 
        int length = 0;
        int i = 1;

        while (i < pattern.size()) {
            if (pattern[i] == pattern[length]) {
                ++length;
                lps[i] = length;
                ++i;
            } else {
                if (length > 0) {
                    length = lps[length - 1];
                } else {
                    lps[i] = 0;
                    ++i;
                }
            }
        }
        return lps;
    };

    // pattern matching using KMP algorithm
    auto kmp_search = [&](const std::vector<int>& text, const std::vector<int>& pattern) {
        auto lps = build_kmp_table(pattern);
        int i = 0, j = 0;

        while (i < text.size()) {
            if (text[i] == pattern[j]) {
                ++i;
                ++j;
            }

            if (j == pattern.size()) {
                return true; 
            } else if (i < text.size() && text[i] != pattern[j]) {
                if (j > 0) {
                    j = lps[j - 1];
                } else {
                    ++i;
                }
            }
        }
        return false; 
    };

    //sliding window over the new_tokens to find patchwork matches
    for (int i = 0; i <= new_tokens.size() - match_length; ++i) {
        std::vector<int> pattern(new_tokens.begin() + i, new_tokens.begin() + i + match_length);
        if (kmp_search(old_tokens, pattern)) {
            ++patchwork_matches;
            if (patchwork_matches > patchwork_threshold) {
                return true; 
            }
        }
    }

    return false; 
}  