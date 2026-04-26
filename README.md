# image-steganography-project

# Image Steganography in C

## 📌 Project Overview
This project implements **Image Steganography** using the C programming language. It allows users to securely hide secret text messages inside BMP image files and retrieve them later without visibly changing the image. This project demonstrates concepts of file handling, bit manipulation, and secure data hiding.

---

## 🚀 Features
- Encode secret text into BMP image files
- Decode hidden text from stego image
- Command-line based execution
- Uses Least Significant Bit (LSB) technique
- Supports secure message hiding
- Modular code structure using multiple source files

---

## 🛠️ Technologies Used
- C Programming
- File Handling
- Bit Manipulation
- GCC Compiler
- Makefile
- Command Line Arguments

---

## 📂 Project Files
main.c  
encode.c  
decode.c  
encode.h  
decode.h  
common.h  
types.h  
test_encode.c
beautiful.bmp (Sample input image)
secret.txt (Contains hidden message)
Makefile  

⚙️ Build Instructions
Ensure make is installed, then run:

make

This will compile the project and generate the executable file.

To clean build files:

make clean

▶️ Usage
Run the executable:

./Stegano.exe

(Replace Stegano.exe with your executable name if different.)

## ⚙️ Algorithm Used

### 🔐 Encoding Process
1. Read source BMP image file.
2. Read secret text file.
3. Copy BMP header directly to output image.
4. Hide magic string for verification.
5. Hide secret file extension.
6. Hide secret message size.
7. Hide secret message data bit by bit using LSB.
8. Save final stego image.

### 🔓 Decoding Process
1. Read stego BMP image.
2. Skip BMP header.
3. Extract magic string.
4. Verify encoded data exists.
5. Extract secret file extension.
6. Extract message size.
7. Decode hidden message from image pixels.
8. Save extracted secret data.

👨‍💻 Author
Swapnil Jagdale
