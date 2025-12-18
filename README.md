Time-Travelling File System
This project is a simplified, in-memory version control system implemented in C++. It manages versioned files with support for branching and historical inspection, using custom-built Tree, HashMaps, and Heap data structures.

How to Compile and Run:
A bash script run.sh is provided to simplify the compilation and execution process.

Prerequisites:
A C++ compiler that supports C++17 (like g++).

A Unix-like environment (Linux, macOS, or WSL on Windows) with bash.

Steps:
Make the script executable:
Open your terminal in the project directory and run the following command to give the script permission to execute:

chmod +x run.sh

Run the script:
Execute the script from your terminal:

./run.sh

The script will first compile main.cpp into an executable file named file_manager. If compilation is successful, it will automatically run the program. You can then start typing commands directly into the terminal.

Command Reference
The program accepts the following commands from standard input:

CREATE <filename>: Creates a new file with an initial empty version.

READ <filename>: Displays the content of the file's currently active version.

INSERT <filename> <content>: Appends content to the current version of the file.

UPDATE <filename> <content>: Replaces the entire content of the current version of the file.

SNAPSHOT <filename> <message>: Marks the active version as a snapshot, making its content immutable and attaching a descriptive message.

HISTORY <filename>: Lists all snapshotted versions on the path from the current version back to the root.

ROLLBACK <filename> [versionID]: Sets the active version. If versionID is provided, it checks out that specific version. If not, it reverts to the parent of the current version.

RECENT_FILES <num>: Lists the <num> most recently modified files.

BIGGEST_TREES <num>: Lists the <num> files with the highest number of total versions.
