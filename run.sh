#!/bin/bash
echo "Compiling main.cpp..."
g++ main.cpp -std=c++17 -o file_manager
if [ $? -eq 0 ]; then
    echo "Compilation successful. Running the program..."
    echo "You can now enter commands like 'CREATE file1', 'INSERT file1 hello', etc."
    ./file_manager
else
    echo "Compilation failed. Please check for errors in main.cpp."
fi