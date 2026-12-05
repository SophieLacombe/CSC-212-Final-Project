#include "L_search.h"
#include <iostream>
#include <chrono>
#include <fstream>

void run_test(std::string name,
              std::string* words,
              int size,
              L_search& search,
              std::ofstream& file)
{
    file << name << "\n";
    file << "------------------\n";

    for (int j = 0; j < size; j++)
    {
        const std::string& word = words[j];

        file << word << ": ";

        std::string row;

        for (int i = 0; i < 10; i++)
        {
            auto start = std::chrono::high_resolution_clock::now();

            std::vector<int> resultInd = search.find(word);
            std::vector<LinearEntry> entries = search.format_results(resultInd);

            auto end = std::chrono::high_resolution_clock::now();

            double time =
                std::chrono::duration<double, std::milli>(end - start).count();

            row += std::to_string(time) + ",";
            std::cout<<word<<std::endl;
            
        }

        if (!row.empty())
            row.pop_back();

        file << row << "\n";
    }

    file << "\n";
    
}

int main(){
    L_search timingSearch("clean_dictionary.csv");

    std::ofstream file("linear_search_timing.csv");

    std::string testWords[] =
    {
        "apple",
        "banana",
        "computer",
        "dictionary",
        "algorithm",
        "search",
        "suffix",
        "array",
        "performance",
        "structure"
    };
    std::string prefixes[] =
    {
        "a",
        "ap",
        "alg",
        "comp",
        "dict",
        "per",
        "str"
    };
    std::string suffixes[] =
    {
        "ing",
        "tion",
        "ary",
        "ure",
        "ism",
        "ity",
        "ness"
    };
    std::string fragments[] =
    {
        "put",
        "tion",
        "uct",
        "for",
        "arr",
        "ear",
        "uctu"
    };
    std::string shortQueries[] =
    {
        "a",
        "e",
        "i",
        "o",
        "u",
        "th",
        "er",
        "in",
        "an"
    };  
    std::string noMatches[] =
    {
        "xyzxyz",
        "qwertyuiop",
        "notaword",
        "abcdefghijk",
        "123456"
    };
    
    run_test("Test Words", testWords, 10, timingSearch, file);
    run_test("Prefixes", prefixes, 7, timingSearch, file);
    run_test("Suffixes", suffixes, 7, timingSearch, file);
    run_test("Fragments", fragments, 7, timingSearch, file);
    run_test("Short Queries", shortQueries, 9, timingSearch, file);
    run_test("No Matches", noMatches, 5, timingSearch, file);
    
    file.close();
}