#include "search.h"
#include <iostream>
#include <chrono>
#include <fstream>

void run_test(std::string name,
              std::string* words,
              int size,
              Search& search,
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
            std::vector<Entry> entries = search.formatResults(resultInd);

            auto end = std::chrono::high_resolution_clock::now();

            double time =
                std::chrono::duration<double, std::milli>(end - start).count();

            row += std::to_string(time) + ", ";
        }

        if (!row.empty())
            row.pop_back();

        file << row << "\n";
    }

    file << "\n";
}

int main(){
    Search timingSearch("text.bin", "suffixes.bin", "entry_starts.bin");

    std::ofstream file("suffix_search_timing.csv");

    std::string common[5] = {
        "time",
        "people",
        "water",
        "house",
        "work"
    };

    std::string medium[5] = {
        "computer",
        "science",
        "dictionary",
        "algorithm",
        "network"
    };

    std::string rare[5] = {
        "xylophone",
        "quartz",
        "mnemonic",
        "quagmire",
        "serendipity"
    };

    std::string prefixes[5] = {
        "comp",
        "algo",
        "dict",
        "micro",
        "trans"
    };

    std::string longWords[5] = {
        "internationalization",
        "electromagnetism",
        "characterization",
        "institutionalized",
        "photosynthesis"
    };

    std::string notFound[5] = {
        "asdfghjkl",
        "qwertyuiop",
        "zzzzzzzz",
        "notarealword",
        "xyzabc123"
    };

    
    run_test("Common", common, 5, timingSearch, file);
    run_test("Medium", medium, 5, timingSearch, file);
    run_test("Rare", rare, 5, timingSearch, file);
    run_test("Prefixes", prefixes, 5, timingSearch, file);
    run_test("Long Words", longWords, 5, timingSearch, file);
    run_test("Not Found", notFound, 5, timingSearch, file);

    file.close();
}