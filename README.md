# ⚡ HyperLogLog Implementation in C++

![C++](https://img.shields.io/badge/C++-11%2B-blue.svg)
![Data Structures](https://img.shields.io/badge/Topic-Probabilistic%20Data%20Structures-success.svg)
![Algorithms](https://img.shields.io/badge/Topic-Big%20Data-orange.svg)

## Introduction

This repository holds a custom implementation of the **HyperLogLog (HLL)** algorithm written entirely in C++. 

HyperLogLog is an advanced, probabilistic data structure used to estimate the **cardinality** (the number of distinct elements) of massive datasets. While exact counting methods (like a `std::set` or a Hash Table) require $O(N)$ memory, HLL relies on hashing and statistical math to approximate the distinct count with excellent precision using only a minuscule, fixed amount of memory.

I developed this project to demonstrate a strong foundational understanding of **algorithmic theory, bitwise manipulation, and performance-oriented programming in C++**.

## 🛠️ Technical Architecture & Implementation

My implementation builds upon the fundamental concepts of the HyperLogLog paper with a slightly customized approach to bucket memory management. Here is a breakdown of how the data stream is processed in my code:

### 1. Robust Hashing (`FNV-1a`)
Every string read from the dataset is pushed through a custom 64-bit **FNV-1a** hash function. A high-quality hash function is critical for this algorithm because HLL relies strictly on the pseudo-random uniform distribution of bits to make accurate statistical estimations.

### 2. Hash Slicing (Bucketing & Observation)
The 64-bit hash result is converted into a binary sequence and divided into two distinct parts:
* **The Bucket Routing (Prefix):** The highest bits of the hash are extracted to form a binary `Bucket ID`. The system is built around a 14-bit architecture (targeting $m = 16,384$ maximum buckets).
* **The Pattern Observation (Suffix):** The remaining trailing bits form the sequence where structural patterns are analyzed.

### 3. Calculating $\rho$ (Rho)
For the remaining observation suffix, the algorithm counts the number of leading `0`s before encountering the first `1`. This integer result is known as $\rho$. The probability of a stream of $k$ zeros is $1 / 2^k$, allowing the algorithm to infer the volume of processed data based on the highest $\rho$ observed.

### 4. Sparse Memory Management (`std::map`)
Instead of eagerly allocating an array for all $16,384$ buckets upfront, this code utilizes a `std::map<std::string, int>` to safely allocate buckets **on the fly**. This creates a sparse representation which is highly memory-efficient for smaller cardinalities, dynamically retaining only the maximum $\rho$ value observed for any given initialized bucket ID. 

### 5. Harmonic Mean Estimation
Once the entire data stream is consumed, the algorithm applies the standard HyperLogLog logic by combining the independent bucket maximums. It calculates the normalized harmonic mean, corrected by the bias constant $\alpha$, to negate the impact of probabilistic outliers and finalize the cardinality estimation.

## Getting Started

### Compilation

You will need a standard C++ compiler. No external libraries are required.

```bash
# Compile with optimization flags for best performance
g++ -O3 hyperloglog.cpp -o hyperloglog
```

### Execution

1. Place your dataset in a file named `data.txt` in the same directory as the executable. Each element should be on a separate line.
2. Run the compiled binary:
   ```bash
   ./hyperloglog
   ```
3. The program generates a `result.txt` file containing the estimated cardinality of your dataset and the exact number of active buckets utilized out of the possible $16,384$.

## Project Structure

* `hyperloglog.cpp` - The central C++ source code containing the hashing logic, the sparse bucketing structures, and the HLL mathematical estimation.
* `data.txt` - Required input dataset (words/items separated by newlines).
* `result.txt` - The output artifact generated after execution.

## About The Author

This repository serves as a portfolio piece showcasing my ability to translate complex theoretical data structures into working code. It highlights my proficiency in:
* Manual bit manipulation and the standard `<bitset>` library.
* Low-level procedural algorithmic design.
* Understanding Big Data engineering concepts like distinct-value sketches.

Feel free to explore the code!
