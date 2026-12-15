# Dictionary Search with Suffix Array

## 1. Project Overview

### Team Members
- [Brendan Bates - brendan.bates@uri.edu]
- [Sophie Lacombe — sophie.lacombe@uri.edu]

### TA or Instructor Consultation
Wilhelmina Aumann
Presented proposal at Tyler hall top floor
Presented finished product during lab in the libary 

### GitHub Repository
https://github.com/SophieLacombe/CSC-212-Final-Project

## 2. Problem
The goal of this project was to create a dictionary search application that allows users to search for words and definitions using a substring rather than requiring an exact word match. This functionality enables users to find relevant entries even when they only remember part of a definition or wish to explore related terms.

To support efficient substring searching, the project implements a suffix array. A suffix array stores all suffixes of a string in sorted order, allowing binary search techniques to be used when locating substrings. For comparison, a linear search implementation was also developed. The linear search scans every character of the dictionary text to find matches.

The primary objective of the project was to compare the efficiency of these two search methods. While constructing a suffix array requires additional preprocessing time, the resulting data structure can be reused for future searches, greatly reducing search time.

The application includes a graphical interface built with ImGui. Users can execute either search method, view matching dictionary entries, compare execution times, and explore visualizations of performance data collected during testing.




## 3. Design
**The Dictionary Cleaner**

The project uses the English-Dictionary-Database dataset provided by Ben Hillard. A preprocessing program, dictionary_cleaner.cpp, reads the original dataset and generates a cleaned dictionary file containing only the information necessary for searching.

Each entry in the original dataset contains a word, part of speech, and definition. The cleaner removes the part-of-speech field and stores only the word-definition pairs. The resulting file is then used by both search implementations.
 

**The Suffix Array**

The suffix-array implementation reads the cleaned dictionary and combines all entries into a single text string. A "|" character is inserted between each word and its definition, making it possible to later reconstruct dictionary entries from search results.

During construction, every suffix position in the text is stored in an array. The suffixes are then sorted using a prefix-doubling approach. Initially, suffixes are ranked using individual characters. During each iteration, increasingly larger portions of the text are compared until all suffixes are uniquely ranked and fully sorted.

Once construction is complete, the generated data structures are stored in binary files:

text.bin stores the dictionary text
suffixes.bin stores the suffix array
entry_starts.bin stores the starting position of each dictionary entry

Although constructing the suffix array is computationally expensive, it only needs to be performed once because the generated files can be reused for future searches.


**The Suffix Search**

The suffix search implementation loads the binary files generated during suffix array construction. User input is converted to lowercase to ensure case-insensitive matching.

A binary search is performed on the suffix array to locate the range of suffixes that begin with the user's query. The positions of all matching suffixes are collected and passed to a formatting function.

The formatting function determines which dictionary entries contain the matches and removes duplicate results using an unordered set. Each matching entry is separated into its word and definition components, sorted alphabetically, and returned to the user.

Search execution time is measured using the C++ <chrono> library. Additional testing programs were created to run predefined searches and record timing data for later analysis.


**The Linear Search**

The linear-search implementation performs a brute-force substring search across the entire dictionary text. The user's input is converted to lowercase and compared against every possible position in the dictionary.

Whenever a complete substring match is identified, the position is recorded. The resulting matches are passed to a formatting function, where duplicate entries are removed and matching word-definition pairs are returned to the user.

Like the suffix search, execution times are recorded using the <chrono> library. Automated test cases were used to gather performance data for comparison.


**The Front End**

The graphical user interface was developed using ImGui. During startup, the application loads both search implementations and any files required by each algorithm.

The interface contains three tabs. Two tabs allow users to execute either the suffix array search or the linear search and display the resulting dictionary entries and execution times. The third tab displays performance graphs generated from collected timing data, allowing users to visually compare the efficiency of both search methods.

Instructions for installing dependencies, building the project, and running the application are provided in the project's README file.



## 4. Complexity Analysis

### Building the Suffix Array

**Time Complexity**

The suffix array construction algorithm repeatedly sorts suffixes while doubling the comparison length during each iteration. Since the comparison length doubles each pass, the number of iterations is logarithmic with respect to the text size.

Total Time Complexity: O(n log n)


**Space Complexity**

The suffix array, ranking arrays, and supporting structures all require storage proportional to the size of the dictionary text.

Total Space Complexity: O(n)

### Suffix Search

**Time Complexity**

The suffix array allows binary search to be used when locating matching substrings.

Search Complexity: O(log n)

Additional work is required to collect and format matching entries, but the binary search remains the dominant operation.


**Space Complexity** 

The search stores matching results before formatting them for output.

Total Space Complexity: O(m)

where m represents the number of matches found.


### Linear Search

**Time Complexity**

The linear search examines every character in the dictionary and therefore scales directly with the size of the text.

Total Time Complexity: O(n)

**Space Complexity**

The algorithm stores the set of matching positions found during the search.


## 5. Evaluation

To evaluate the effectiveness of the suffix array implementation, search times were measured for a variety of test queries and compared against a naive linear search of the dictionary database. Figure 1 shows the average search time for each query using both approaches.

<p align="left">
  <img src="image_resources/LinearVsSuffix.png" alt="Suffix Search Example" width="500">
</p>

*Figure 1: Average Linear and Suffix Array Search Times*

The results demonstrate a substantial performance advantage for the suffix array search method. Across all test words, suffix array searches consistently completed in only a few milliseconds, while the linear search often required several seconds and exhibited significant variation between queries. Some searches, such as "time" and "comp," took considerably longer than others, with the longest search reaching approximately 17,000 ms.

This difference can be explained by the underlying algorithms used by each approach. The linear search must scan dictionary entries sequentially to locate matches, causing execution time to increase with the size of the dataset. Additionally, because the linear search implementation does not use the precomputed entry_starts.bin file, it must perform extra work to identify and format matching entries before displaying the results. In contrast, the suffix array implementation uses a binary search over a precomputed array of sorted suffixes and leverages entry_starts.bin to reconstruct entries efficiently. As a result, suffix array searches remain both faster and more consistent across all tested queries.

Figure 1 also shows that the performance of the linear search depends heavily on the query being executed, whereas the suffix array search maintains relatively stable execution times regardless of the search term. This consistency demonstrates the scalability and efficiency benefits of the suffix array approach when searching large dictionary datasets.

Figure 2 illustrates the performance improvement achieved by the suffix array search relative to the linear search for each test query. The performance gain was calculated as the ratio of the linear search time to the suffix array search time, indicating how many times faster the suffix array implementation was for a given search term.
  
<p align="left">
  <img src="image_resources/PerformanceImprovement.png" alt="Suffix Search Example" width="500">
</p>

*Figure 2: Performance Improvement of Suffix Array Search*

The results show that the suffix array implementation consistently outperformed the linear search, often by several orders of magnitude. For many queries, the suffix array search was over 150,000 times faster than the linear search. The greatest improvement was observed for the term "institutionalized," while even the lowest improvements still favored the suffix array approach. These results reinforce the findings from Figure 2 and demonstrate that the preprocessing required to construct the suffix array provides substantial benefits during search operations. As the size of the dictionary  and number of queries grows, this performance advantage becomes increasingly significant, making the suffix array a more scalable solution for large text datasets.

## 6. AI Usage

Microsoft Copilot was the primary AI tool used during development. It was particularly helpful for setting up the ImGui implementation, providing step-by-step guidance for importing assets and creating a basic graphical interface. The search functionality itself was implemented manually.

Copilot was also used to evaluate design decisions before implementation. For example, it was consulted when considering structural changes to the suffix array implementation. This allowed potential advantages and disadvantages to be evaluated before time was invested.

However, Copilot occasionally suggested approaches that did not align with the goals of the project. For example, it recommended hashing-based search methods, which would have shifted the focus away from suffix arrays. In some cases, generated code that did not fit cleanly into the project (e.g. relied on libraries that were not part of the project or had incorrect variable names). As a result, all AI-generated suggestions were reviewed, modified when necessary, and tested before being incorporated into the final implementation.

## 7. Team Contributions
Brendan Bates
- Linear-search implementation
- Initial timing framework
- Report writing

<br>
Sophie Lacombe

- Dictionary cleaner implementation
- Suffix-array construction
- Suffix-search implementation
- ImGui front-end development
- Testing and performance evaluation
- Report Editing




