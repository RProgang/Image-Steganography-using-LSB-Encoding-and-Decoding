# Image Steganography in C

A console-based **Image Steganography** application developed in **C** that hides and extracts secret text messages inside **BMP image files** 
using the Least Significant Bit (LSB) technique. This project demonstrates file handling, bit manipulation, modular programming, and data security concepts.

---

# Features

-  Hide secret text inside a BMP image
-  Extract hidden text from an encoded image
-  Supports 24-bit BMP image format
-  Reads secret data from a text file
-  Generates a new stego image without affecting image quality
-  Modular implementation using multiple source files

---

# Technologies Used

- C Programming
- File Handling
- Bit Manipulation
- Structures
- Modular Programming
- Standard C Library

# Project Structure

STEGANOGRAPHY/
│
├── main.c
├── encode.c
├── decode_1.c
├── display.c
├── check_oprtion.c
│
├── common.h
├── encode.h
├── decode_1.h
├── types.h
│
├── beautiful.bmp      # Sample input image
├── secret.txt         # Secret message
├── README.md

# How to Compile

1. Clone or download this repository.
2. Open the project folder in **Visual Studio Code**.
3. Open the integrated terminal (`Ctrl + ``).
4. Compile all the source files using GCC:

``bash

gcc *.c -o steganography

# How to Run

# Encode a Secret Message

``bash
./steganography -e beautiful.bmp secret.txt stego.bmp


# Decode a Secret Message

``bash

./steganography -d stego.bmp output.txt

``

> **Windows (MinGW):**
>
> ``bash

> steganography.exe -e beautiful.bmp secret.txt stego.bmp
> ```

> ``bash

> steganography.exe -d stego.bmp output.txt
> ```

---

# Input Files

- **beautiful.bmp** – Cover image used to hide the secret message
- **secret.txt** – Text file containing the message to be hidden

---

# Output Files

- **stego.bmp** – Image containing the hidden message
- **output.txt** – Extracted secret message after decoding

---

# Concepts Demonstrated

- Least Significant Bit (LSB) Steganography
- Bit Manipulation
- File Handling
- Image Processing Basics
- Modular Programming
- Structures and Functions

---

# Learning Outcomes

This project helped strengthen my understanding of:

- File I/O Operations
- Binary File Processing
- Bitwise Operations
- Data Hiding Techniques
- Software Design using Modular Programming
- Problem Solving in C

---

# Future Enhancements

- Support PNG image format
- Password-protected encoding and decoding
- Support hiding multiple file types
- GUI-based application
- Encryption before embedding the secret data

---

# Author

**Rahul Hanagandi**

- Electronics & Communication Engineering Graduate
- Embedded Systems & IoT Enthusiast
- Skilled in C, C++, Embedded C, and Data Structures

---

# If you like this project

If you found this project useful, consider giving it a ⭐ on GitHub!
