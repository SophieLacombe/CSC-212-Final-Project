# Suffix Array Dictionary Search

A C++ dictionary search application that compares traditional linear search against suffix array-based search. The project uses a large English dictionary dataset and benchmarks both approaches to evaluate search performance and scalability.

## Features

- Dictionary word lookup
- Prefix and substring searching using a suffix array
- Linear search implementation for comparison
- Performance benchmarking and analysis
- Graphical user interface built with GLFW/OpenGL

---

## Dataset

This project uses the **English-Dictionary-Database** dataset by Ben Hillard.

Repository:  
https://github.com/benjihillard/English-Dictionary-Database

The dataset contains English words, parts of speech, and definitions compiled from publicly available dictionary sources.

---

## Prerequisites

Install the required dependencies on Ubuntu/Debian:

```bash
sudo apt install libglfw3-dev
sudo apt install libgl1-mesa-dev libglu1-mesa-dev
sudo apt install cmake
```

---

## Building the Project

```bash
mkdir build
cd build
cmake ..
make
```

Run the executable:

```bash
./DictionaryAp
```

### Notes

On some Linux systems, the following OpenGL/EGL warnings may appear in the terminal when launching the application:

```text
libEGL warning: failed to get driver name for fd -1
libEGL warning: MESA-LOADER: failed to retrieve device information
libEGL warning: failed to get driver name for fd -1
MESA: error: ZINK: failed to choose pdev
libEGL warning: egl: failed to create dri2 screen
```

These messages are related to graphics driver detection and may occur depending on the system configuration. In testing, the application still launches and functions correctly despite these warnings.

---

## Search Methods

### Linear Search

Performs a sequential scan through the dictionary dataset until all matching words are found.

### Suffix Array Search

Builds a suffix array index to enable faster substring searches by reducing the amount of data that must be examined during a query.

---
## Example

### Suffix Search
<p align="left">
  <img src="image_resources/SuffixExample.png" alt="Suffix Search Example" width="500">
</p>

Searches dictionary entries using a suffix array for fast substring matching.

### Linear Search
<p align="left">
  <img src="image_resources/LinearExample.png" alt="Linear Search Example" width="500">
</p>

Performs a sequential scan of the dictionary and serves as a baseline for comparison.

### Performance Analysis
<p align="left">
  <img src="image_resources/PerformanceExample.png" alt="Linear Search Example" width="500">
</p>

Displays benchmark results comparing suffix array and linear search execution times.

---

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── src/
│   └── main.cpp
├── Linear_Search/
│   ├── L_search.cpp
│   ├── L_search.h
│   ├── L_search_main.cpp
│   ├── L_timing.cpp
│   ├── clean_dictionary.csv
│   └── linear_search_timing.csv
├── suffix_array/
│   ├── search.cpp
│   ├── search.h
│   ├── search_main.cpp
│   ├── search_timing.cpp
│   ├── suffix_array.cpp
│   ├── suffix_array.h
│   ├── suffix_main.cpp
│   ├── clean_dictionary.csv
│   ├── suffix_search_timing.csv
│   ├── text.bin
│   ├── suffixes.bin
│   └── entry_starts.bin
├── dictionary_resources/
│   ├── dictionary_cleaner.cpp
│   └── english_dictionary.csv
├── image_resources/
│   ├── SuffixExample.png
│   ├── LinearExample.png
│   ├── PerformanceExample.png
│   ├── LinearVsSuffix.png
│   └── PerformanceImprovement.png
└── external/
    └── imgui/ (third-party UI library)
```

### Directory Overview

- `src/` contains the main application and user interface.
- `Linear_Search/` contains the linear search implementation and benchmarking code.
- `dictionary_resources/` contains the original dictionary dataset and preprocessing utilities.
- `image_resources/` contains screenshots and visualizations used in the project and documentation.
- `external/imgui/` contains the third-party Dear ImGui library used to build the graphical interface.

#### `suffix_array/`

This directory contains the suffix array implementation, search functionality, index files, and benchmarking utilities.

**Suffix Array Construction**
- `suffix_array.cpp`
- `suffix_array.h`

These files build the suffix array index from the cleaned dictionary dataset. Because generating the suffix array is computationally expensive, it only needs to be performed once.

The generated index is stored in the following binary files:

- `text.bin` - serialized dictionary text
- `suffixes.bin` - sorted suffix array indices
- `entry_starts.bin` - locations of dictionary entries within the text

The application loads these files when performing searches, avoiding the need to rebuild the suffix array each time the program starts.

**Search Implementation**
- `search.cpp`
- `search.h`

These files load the precomputed suffix array and perform search queries against the dictionary. This is the code used by the application when users search for terms.

**Testing Programs**
- `suffix_main.cpp`
- `search_main.cpp`

These files were used during development to verify that suffix array construction and search functionality worked correctly before integrating them into the full application.

**Performance Benchmarking**
- `search_timing.cpp`
- `suffix_search_timing.csv`

These files perform large-scale benchmark testing and record execution times for later analysis and comparison against the linear search implementation.

**Data Files**
- `clean_dictionary.csv`

Cleaned dictionary dataset used to build the suffix array.

---

## Performance Analysis

### Raw Benchmark Data

- `linear_search_timing.csv`
- `suffix_search_timing.csv`

---

### Processed Data and Analysis

Google Sheets:  
https://docs.google.com/spreadsheets/d/1ZocqSoN50KpHKdSZiYi8S3_bC-4xVzuWfakFQg_hmFI/edit?usp=sharing

The benchmark data was cleaned and analyzed to compare the efficiency of linear search and suffix array search across multiple query terms.

---

## Results

Testing showed that suffix array search consistently outperformed linear search for substring queries, demonstrating the advantage of indexed search techniques when working with large datasets.

---

