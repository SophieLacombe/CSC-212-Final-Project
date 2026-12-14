# [Project Title]

## 1. Project Overview

### Team Members
- [Brendan Bates = brendan.bates@uri.edu]
- [Sophie Lacombe — sohpie.lacombe@uri.edu]
- [Name — URI email]

### TA or Instructor Consultation
Wilhelmina Aumann
Presented propsol at Tyler hall top floor
Presented finished product during lab in the libary 

### GitHub Repository
[GitHub repository URL]
https://github.com/SophieLacombe/CSC-212-Final-Project

## 2. Problem
[Describe the problem, intended users, and what the project does.]
The program was designed to create a simple search application that would allow a user to type in a word (or phrase or part of a word) and have every single word and definition that includes an instance of that word be returned. If the user remembered what word they were looking for in the dictionary, that's not too bad to run a search for as the words in a dictionary are alphabetically sorted. However what if the user didn’t remember the word exactly and instead only remembered part of the words definition, or maybe they just want to see what other words are related to theirs. Searching for instances of the word in the dictionary’s definitions is harder as they don’t have any organization to work off of. 

The simplest way would just be to scan through the entire dictionary character by character to find each instance of the user’s input to then go back and return the word + definition that instance of the word was found in. But such a method would scale with the size of the dictionary and could be implemented in a quicker and more efficient way. We did design a brute force method like the one just mentioned, so that we could compare it to our other implementation, that being a suffix array. A suffix array sorts the suffixes of a string in order allowing you to scan for substrings using binary search methods. While the initial construction of the suffix array to sort the dictionary may take awhile it only needs to be run once and should then be able to search up any input in the dictionary much faster than the brute force method. 

The code contains instructions for the console commands necessary to activate the front end of the application. It will open up a small window which will have a search bar and three tabs, one for the suffix search and one for the naive search and one for performance. The user can input whatever they want to search for and then click to run either of the two searches. It will return every word + definition pair that their input is a substring of along with the time (in milliseconds) that each search took allowing for compression between the two. The performance tab will provide visuals of data collected from the testing of both searches to help visualize the difference in efficiency. 



## 3. Design
[Describe the advanced data structure, how it works, and its key operations.]
The Dictionary Cleaner 
This program uses an English-Dictionary-Dataset-Database dataset provided by Ben Hillard. The Dictionary resources folder on the respiratory stores the original dictionary file and contains a file called dictionary_cleaner.cpp. The program opens and reads through the original dictionary to create a new clean dictionary. The header of the original dictionary is skipped and the clean dictionary is given its own header being "word,dictionary". The program reads through each line of the dictionary separating each line into 3 parts. The word, the part of speech and the definition. Then it prints only the word and the definition into the clean dictionary. This process repeats until the end of the dictionary is reached. 

The Suffix Array
The respiratory stores the suffix array and contains the program used to build the array. The main file first calls upon the constructor of the suffix array class using the clean dictionary file. The constructor goes through each line of the dictionary and uses a “|” to separate each word from its definition. These new lines are put in a class variable - text. Class variable Size is set equal to the size of variable text and class variable suffixes are set as an array with the size variable being its size. A for loop sets every value in suffixes to an integer matching its index. Then the main calls the build function. The build function takes no inputs and starts with creating two int vectors rank and temp rank. A string variable called lowertext stores the characters of text but all are made lowercase. Then each character in lowerText is stored into rank with static_cast to turn each character into an integer value.The build then uses a for loop which uses the variable k that starts at 1 and doubles after each iteration and repeats until k exceeds size. Each loop sorts through the suffixes while running checks on adjacent suffixes to see if one belongs after the other. After the sorting is done the temprank vector sets takes the first suffix and sets it to 0. Another for loop still inside the k loop then checks each of the adjacent suffixes. The loop compares if the suffixes have the same rank and if they do it checks if they differ or not. If they are the same over the current rank of k they are given the same rank. If they don't they are given different ranks. As the sections of K increase the measurements and sorting improves. Continues until all suffixes are unique and sorted. Finally the main function creates bin files. A text.bin file to store the value of text, a suffix.bin file to store the suffix array and an entry_starts.bin which stores the value of the entrystarts array. The whole process takes awhile to run but with the bin file storing the results it only needs to be run once.

The Suffix Search
The main function starts a timer using the <chrono> library.. It first calls the constructor for the search class with the bin files as inputs. It reads through the text file and then sets the class size variable equal to the number of characters. It does the same thing for the suffix array to make the classes suffix variable a list of all the suffixes and the entry_starts list of where every line in the dictionary starts. Stores the text in lower case in lowerText. Then for a test the main function calls the find() function using “zEbRa” as an input. The user's input is set to all lowercase. Then it makes a vector to store the results. The search runs a binary search using the suffix array. Left starts at 0 and right starts at the size of the suffix array. The middle suffix is found and then compared to the user's input using the compare() function. Based on the returned value left and right are shifted accordingly. After this binary search is done, the left and right contain the range of suffixes that match the input. Another loop is executed starting from left and moving character by character to the right to collect every matching suffix position to results. The function returns results. The main function puts the results into the formatResults function. The function stores the input in a vector called Matches and creates its own empty results vector and an unordered set called seenEntries. For each of the positions in Matches, using upperbound() and the entry_starts the program figures out which line in the dictionary the match occurs in. A variable entry index is created storing the index in the dictionary where the match is found. SeenEntries is used to store each of these entry indexes and to check if any matches occur on lines we already recorded.The entry index is used to calculate the indexes in the dictionary where the line starts and ends. Then using the “|” that was added into the text earlier the line is able to be split into its word and its definition. Each line with a match has its word and definition stored in a structure which is pushed to results. Then the results are sorted in alphabetical order while ignoring capitalization. The function returns its results and the main function takes it and prints out all the results and then stops the timer using when the timer started and when it ended to calculate the duration of the search. This folder also contains a search_timing.cpp file that is used to run and time multiple different inputs, each one part of a certain search group that fits what kind of input it is. These results are stored in an output file and are what we use for data to visualize the comparison between the suffix and linear search. 



The Linear Search
The main function for the linear search similarly starts a timer and calls the constructor of the search class. The Linear search constructor opens and reads the dictionary file and sets up the same word “|” definition new line set up as the suffix array. It then creates its version of the lowerText variable. The main function also then runs a test search into the find variable with the input being zebra. The linear search creates a results vector and sets the input to all lowercase and then runs its brute search. It scans through every character in the dictionary and checks if the character it's currently on matches the first character of the user's input. If a match is found it stores the index and then runs a check, looking at the following characters to see if they match the following characters of the input. If all of the following characters match the input’s following characters the index where this match starts is added to the results. Main prints out how many matches were found in the returned results and then plugs them into the formatResults function. The format results also works in a similar way, taking the input as matches, creating results and seenEntries, using the entry starts and the index where the matches occur in order to find what line the match occurs in and then assuring with seenEntries that no line of the dictionary is repeated twice an entry structure stores the word and definition where the matches occur and is pushed to the results to be then be printed by main where the timer then stops and the computation time is calculated. Similarly to the suffix array the Linear search also has a timing cpp file full of test cases that were run and timed and recorded in an output file to compare the data to the suffix array.



The Front End
All of the files from the IMGUI respiratory were taken and added into the project for the front end. The folder src contains the main file that is used to set up the front end of the application. The main function starts by calling and loading both the Linear and the suffix search along with each of the files they use. Then an application window is created with the IMGUI library. With built-in functions of IMGUI 3 tabs were created, two that let the user run one of the two searches and see the returned words and definitions along with the time and a 3rd tab showing data on the performance of both searches. 

In the repository's read me file you can see what downloads you need in order to run the application along with the commands you can put into the console to download them. Then when you want to open the application make a new directory, enter it and then run – cmake .. in the terminal. Once that is done simply run make in the terminal to run the application. 


## 4. Complexity Analysis
[Analyze the time and space complexity of the main operations.]

Building the suffix array 
Time Complexity - The main loop runs log n times as the value of k starting at one doubles until it exceeds the size of the size variable. Inside each run of the loop it sorts n suffixes and then makes constant time comparisons. Sort has a complexity of 		O(n log n) so in total the complexity is O(n log n) * O(log n)

Space complexity - O(n) as all of the arrays and indexes stored are all stored separately and all depend on the size of the dictionary. So it's O(n) + O(n) +O(n).


The Search with suffix array 
Time Complexity - The actual search would be O(log n) because of the binary search that the suffix array allows. However there is also a constant value because the search has to keep adding matches for as many times as it finds a match in the dictionary so in the worst case it would be more along the line of O(log n + c) for a large constant C. The upper bound in format results does also run another binary search through the matches but this being a separate function is only added to the time complexity and not multiplied so overall it is still O(log n). 

Space complexity - O(n) with n being equal to the amount of matches found during the search.

The Linear search 
Time complexity = O(n) because the code checks every single character in the dictionary to look for matches. A constant could also be added to the time complexity for every match that is found.

Space complexity - O(n) with n being equal to the amount of matches found during the search,







## 5. Evaluation
[Describe the experiments, baseline comparison, results, plots, and discussion.]
The data from the tests run on both searches was collected and compared.   
<p align="left">
  <img src="image_resources/LinearVsSuffix.png" alt="Suffix Search Example" width="500">
</p>

As the graph shows the Linear search was not taking longer than the suffix array across all inputs but had major variation in timing based on the input. Even when given inputs that did not appear anyway in the dictionary the linear search still took thousands of times longer. Some inputs were closer to performing at the suffix arrays level but still took hundreds of times longer. The smallest difference was \*575.602308 and the largest difference was \*218875.3028  The graph below shows just how much of an improvement the suffix array was for each of the given inputs.   
<p align="left">
  <img src="image_resources/PerformanceImprovement.png" alt="Suffix Search Example" width="500">
</p>


## 6. AI Usage
[Describe how AI tools were used, what they got wrong, and what you fixed or rejected.]
Microsoft Copilot the main AI tool used. It was most helpful for setting up the ImGui implementation. Copilot was able to provide detailed step by step instructions to import ImGui assets and set up a basic user interface window (search logic was then added in manually).  Additionally, Copilot was used to give feedback on general project structure. For example, before making a major structure change to the suffix array code  Copilot was asked about the pros and cons of making the change. This increased efficiency because if a change had major cons, time was not wasted on implementing and testing the change only to find out it was detrimental.

However, Copilot did at times provide unhelpful responses. It would occasionally try to change the focus of the project (ex: Copilot suggested using hashing to search which was not the idea of the project). It was important to keep Copilot on track/focused. Also, Copilot sometimes would write implementations that used libraries that were not included in the project (or otherwise wrote code that did not fit into the project). To mitigate this all code was reviewed and adapted to fit the project before it was added.

## 7. Team Contributions
[Describe each team member's contributions.]
Sophie \- Dictionary cleaner, suffix array, ImGui front end, and testing

Brendan – Linear search, initial timers, and report

