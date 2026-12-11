
# Huffman File Compression and Decompression Tool

A C++ Console Application developed using **Code::Blocks IDE** that implements the **Huffman Coding Algorithm** for lossless file compression and decompression.

The application analyzes character frequencies, constructs a Huffman Binary Tree, generates variable-length binary codes, and stores compressed data in a binary file. It also supports decompression to reconstruct the original file.

---

## Project Overview

Huffman Coding is a popular lossless data compression algorithm that assigns shorter binary codes to frequently occurring characters and longer binary codes to less frequent characters.

This project demonstrates the practical implementation of the Huffman Coding algorithm using C++ and file handling.

The project was developed in **Code::Blocks IDE as a C++ Console Application**, providing a menu-driven interface for file compression, decompression, and compression statistics.

The application provides three main operations:

- **File Compression:** Compresses a user-selected file and generates a binary compressed file (`compressed.bin`).
- **Compression Statistics:** Displays the original file size, compressed file size, compression ratio, and percentage of space saved.
- **File Decompression:** Reconstructs the original content from the compressed binary file and saves it as `output.txt`.

The primary objective of this project is to understand data structures, binary trees, greedy algorithms, binary file handling, and lossless compression techniques.

---

## Features

- **Lossless Compression:** Preserves the original file content during compression and decompression.
- **Huffman Coding Algorithm:** Implements frequency-based variable-length binary encoding.
- **Huffman Tree Construction:** Builds a binary tree based on character frequencies.
- **Frequency Mapping:** Calculates the occurrence frequency of each character in the input file.
- **Priority Queue:** Uses a priority queue to efficiently select the two nodes with the lowest frequencies.
- **Binary File Handling:** Reads and writes files in binary mode.
- **Bit Packing:** Packs encoded binary bits into bytes to reduce storage requirements.
- **File Decompression:** Reconstructs the original content using the stored frequency information.
- **Compression Statistics:** Calculates compression ratio and percentage of space saved.
- **Memory Management:** Includes recursive tree cleanup functionality to release dynamically allocated memory.
- **Console-Based Interface:** Provides a menu-driven interface through Code::Blocks.

---

## Understanding Huffman Coding

Huffman Coding is a greedy algorithm used for lossless data compression.

It works by assigning binary codes according to the frequency of characters in the input data.

### How It Works

**1. Frequency Calculation**

The program reads the input file and calculates how many times each character appears.

Example:

| Character | Frequency |
|---|---:|
| A | 5 |
| B | 2 |
| C | 1 |
| D | 1 |

**2. Huffman Tree Construction**

- Create a leaf node for every unique character.
- Insert all leaf nodes into a priority queue.
- Select the two nodes with the lowest frequencies.
- Combine them into a new parent node.
- Repeat until only one node remains.

The final node becomes the root of the Huffman Tree.

**3. Binary Code Generation**

Traverse the Huffman Tree:

- Moving left represents `0`.
- Moving right represents `1`.

Each character receives a unique binary code.

If the input contains only one unique character, the implementation assigns it the code `0`.

**4. Encoding and Bit Packing**

Replace every character in the original file with its corresponding Huffman code.

The resulting binary string is packed into bytes and stored in `compressed.bin`.

If the final group contains fewer than eight bits, the remaining positions are padded with zeros.

**5. Decompression**

The application reads the frequency information and encoded bit length, rebuilds the Huffman Tree, and traverses the tree bit by bit to recover the original characters.

This makes Huffman Coding a lossless compression technique.

### Huffman Coding Workflow

```text
              INPUT FILE
                   |
                   v
          Calculate Frequencies
                   |
                   v
          Build Huffman Tree
                   |
                   v
           Generate Huffman Codes
                   |
                   v
           Encode Original Data
                   |
                   v
              Pack Bits
                   |
                   v
           compressed.bin
                   |
                   |
              DECOMPRESSION
                   |
                   v
           Read Frequency Table
                   |
                   v
          Rebuild Huffman Tree
                   |
                   v
           Decode Binary Data
                   |
                   v
              output.txt
```

---

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| Code::Blocks IDE | Development environment |
| Console Application | User interface |
| C++ STL | Data structures and utilities |
| `unordered_map` | Character frequency mapping and Huffman codes |
| `vector` | Storage of compressed bytes |
| `priority_queue` | Selecting minimum-frequency nodes |
| Binary Trees | Huffman Tree construction |
| File Handling | Reading and writing files |
| `fstream` | Binary input/output operations |
| `filesystem` | Retrieving compressed file size |
| C++17 | Language standard and filesystem support |

---

## Project Structure

```text
Huffman-File-Compression/
│
├── main.cpp
│
├── Node.h
│
├── huffman.h
│
├── huffman.cpp
│
├── input.txt
│
├── compressed.bin
│
├── output.txt
│
├── screenshots/
│   ├── compression.png
│   ├── statistics.png
│   ├── decompression.png
│   └── file-comparison.png
│
└── README.md
```

### File Descriptions

| File | Description |
|---|---|
| `main.cpp` | Contains the main menu, compression, decompression, and compression statistics functions. |
| `Node.h` | Defines the Huffman Tree node structure and comparison structure. |
| `huffman.h` | Contains function declarations for Huffman Tree construction, code generation, bit packing, decoding, and memory cleanup. |
| `huffman.cpp` | Implements the Huffman Coding algorithm, priority queue operations, binary encoding, bit packing, decoding, and memory management. |
| `input.txt` | Sample input file used for compression. |
| `compressed.bin` | Generated binary compressed file containing frequency information and encoded data. |
| `output.txt` | Reconstructed file after decompression. |
| `screenshots/` | Contains screenshots demonstrating the application's functionality. |

---

## Application Workflow

The application provides a menu-driven console interface through which users can perform compression, view statistics, and decompress files.

### Main Menu

```text
========== HUFFMAN FILE COMPRESSION AND DECOMPRESSION TOOL ==========

1. SELECT FILE FOR COMPRESSION
2. COMPRESSION STATISTICS
3. DECOMPRESS THE FILE

Enter Your Choice:
```

### 1. File Compression

- Select option `1`.
- Enter the name of the file you want to compress.
- The application reads the file in binary mode.
- Character frequencies are calculated using `unordered_map`.
- The Huffman Tree is constructed using a priority queue.
- Binary codes are generated by traversing the tree.
- The encoded data is packed into bytes.
- The compressed data and frequency information are stored in `compressed.bin`.

**Screenshot:**

<!-- Add compression screenshot here -->

![File Compression](screenshots/compression.png)

*Figure 1: Code::Blocks console showing file selection and successful compression.*

### 2. Compression Statistics

Select option `2` to view the compression statistics.

The application displays:

- Original file size in bytes and bits.
- Compressed file size in bytes and bits.
- Compression ratio.
- Percentage of storage space saved.

**Screenshot:**

<!-- Add compression statistics screenshot here -->

![Compression Statistics](screenshots/statistics.png)

*Figure 2: Console displaying original size, compressed size, compression ratio, and space saved.*

### 3. File Decompression

- Select option `3`.
- The application reads the generated `compressed.bin` file.
- The frequency table is extracted.
- The Huffman Tree is reconstructed.
- Encoded bits are decoded by traversing the Huffman Tree.
- The original content is written into `output.txt`.

**Screenshot:**

<!-- Add decompression screenshot here -->

![File Decompression](screenshots/decompression.png)

*Figure 3: Code::Blocks console displaying successful decompression.*

### 4. Verification of Decompressed File

After decompression, the application generates an `output.txt` file containing the reconstructed content.

The decompressed file can be compared with the original input file to verify that the compression and decompression process preserves the original data.

Since Huffman Coding is a lossless compression technique, both files should contain identical content.
---

## Compression Statistics

The application calculates the compression ratio and percentage of space saved using the following formulas.

### Compression Ratio

\[
\text{Compression Ratio} =
\frac{\text{Original File Size}}
{\text{Compressed File Size}}
\]

A higher compression ratio indicates better compression.

### Space Saved

\[
\text{Space Saved (\%)} =
\frac{\text{Original Size}-\text{Compressed Size}}
{\text{Original Size}}\times100
\]

For example:

Suppose:

- Original file size = 1000 bytes
- Compressed file size = 600 bytes

Then:

- Compression Ratio = 1.67
- Space Saved = 40%

**Note:** Actual compression results depend on the frequency distribution and size of the input file. The compressed file also contains metadata, so very small files may become larger after compression.

---

## Compressed File Format

The application stores compressed information in a binary file named `compressed.bin`.

The file contains the following information:

| Component | Description |
|---|---|
| Frequency Map Size | Number of unique characters in the input file. |
| Character | Character whose frequency is stored. |
| Frequency | Number of occurrences of that character. |
| Bit Length | Total number of valid encoded bits. |
| Compressed Data | Encoded data packed into bytes. |

This information allows the application to reconstruct the Huffman Tree during decompression without needing a separate code table.

---

## Setup and Execution (Code::Blocks)

### Prerequisites

Before running the project, ensure you have:

- Code::Blocks IDE installed.
- A compatible C++ compiler such as GCC.
- C++17 support enabled.
- Basic understanding of C++ and file handling.

### Steps to Run the Project

**Step 1: Download or Clone the Repository**

```bash
git clone https://github.com/YOUR-USERNAME/Huffman-File-Compression.git
```

**Step 2: Open Code::Blocks**

- Launch Code::Blocks IDE.
- Select `File → Open`.
- Open your project or create a new C++ Console Application.

**Step 3: Add Source Files**

Add the following files to your Code::Blocks project:

- `main.cpp`
- `huffman.cpp`
- `Node.h`
- `huffman.h`

Ensure all files are included in the same project directory.

**Step 4: Configure Compiler Settings**

- Open `Settings → Compiler`.
- Select the compiler settings.
- Enable the C++17 standard by adding `-std=c++17` to the compiler flags if required.

**Step 5: Build and Run**

- Click `Build and Run` or press `F9`.
- The console window will display the application menu.
- Select the desired operation.

---

### Alternative: Compile Using Terminal

If you want to compile the project outside Code::Blocks, use:

```bash
g++ -std=c++17 main.cpp huffman.cpp -o huffman
```

Run the application:

**Windows:**

```bash
huffman.exe
```

**Linux/macOS:**

```bash
./huffman
```

---

## Concepts Implemented

This project demonstrates practical applications of the following computer science concepts:

- **Greedy Algorithm:** Selecting the two lowest-frequency nodes repeatedly during Huffman Tree construction.
- **Binary Trees:** Representing the hierarchical structure of Huffman codes.
- **Priority Queue:** Efficiently selecting nodes with minimum frequencies.
- **Hash Maps:** Storing character frequencies and their corresponding Huffman codes.
- **Bit Manipulation:** Converting encoded bits into bytes using bitwise operators.
- **File Handling:** Reading and writing files using binary streams.
- **Dynamic Memory Allocation:** Creating Huffman Tree nodes dynamically.
- **Tree Traversal:** Generating Huffman codes and decoding compressed data.
- **STL Containers:** Using `unordered_map`, `vector`, and `priority_queue`.

---

## Future Enhancements

The project can be extended with the following features:

- Support for multiple file formats.
- Allow users to specify the compressed output filename.
- Develop a graphical user interface (GUI).
- Add an exit option to the console menu.
- Improve error handling for corrupted or missing compressed files.
- Support larger files using fixed-width integer types and appropriate file-size representations.
- Add compression progress indicators.
- Implement file integrity verification.
- Support compression and decompression of multiple files.
- Improve memory management and edge-case handling.

---

## Learning Outcomes

Through this project, I explored:

- How lossless data compression works internally.
- How Huffman Coding reduces storage requirements.
- How to construct and traverse binary trees.
- How greedy algorithms solve optimization problems.
- How priority queues can be used in tree construction.
- How to perform binary file input/output operations in C++.
- How to use STL containers in practical applications.
- How to perform bitwise operations for binary data encoding.
- How to manage dynamically allocated memory.
- How to develop a menu-driven C++ Console Application using Code::Blocks IDE.

---

## Author

**Vikas Yadav**
- Project: Huffman File Compression and Decompression Tool

---

## Support

If you find this project useful for learning data structures, algorithms, and file compression, consider giving this repository a star.

---

**Developed using C++ and Code::Blocks IDE | Implementing Huffman Coding for Lossless File Compression**
