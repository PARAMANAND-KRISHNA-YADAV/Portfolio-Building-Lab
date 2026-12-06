# Activity 7: Simple Line Editor in C

## Team Members
- Member 1: [Enter name and roll number]
- Member 2: [Enter name and roll number, if applicable]
- Member 3: [Enter name and roll number, if applicable]

## Project Description
A command-line line editor written in C. It stores a text document in memory and allows the user to insert, append, delete, display, save, load, search, and replace lines using simple commands.

## Data Structure
The program uses a **dynamic array of strings**:

```c
typedef struct {
    char **lines;
    int count;
    int capacity;
} Document;
```

- `lines` stores pointers to the document's individual text lines.
- `count` stores the number of lines currently in the document.
- `capacity` stores the allocated number of pointer slots.

The array grows when it becomes full. This provides direct access by line number. Insertion and deletion shift pointers in the array rather than moving the actual text strings.

## Features Implemented

### Core features
- Insert a line at a specified line number
- Append a line at the end
- Delete a specified line
- Display the document with line numbers
- Save the document to a text file
- Load a text file into the document

### Additional features
- Search for a word or phrase and display matching line numbers
- Find and replace on one line or across the whole document
- Undo the most recent change (up to 20 saved states)
- Display line count and word count
- Built-in help command

## Commands
| Command | Description |
|---|---|
| `i <n> <text>` | Insert text at line number `n` |
| `a <text>` | Append text at the end |
| `d <n>` | Delete line number `n` |
| `p` | Display the document |
| `s <filename>` | Save to a file |
| `l <filename>` | Load from a file |
| `f <text>` | Search for text |
| `r <n\|all> <old>/<new>` | Replace on one line or throughout the document |
| `u` | Undo the last change |
| `c` | Show line and word count |
| `h` | Show help |
| `q` | Quit |

Line numbers start at 1. See [HELP.md](HELP.md) for detailed syntax and examples.

## Compilation and Execution

### Windows (GCC / MinGW)
```powershell
gcc -std=c11 -Wall -Wextra lineeditor.c -o lineeditor.exe
.\lineeditor.exe
```

To load an existing text file when starting:
```powershell
.\lineeditor.exe todo.txt
```

### Linux / macOS
```bash
gcc -std=c11 -Wall -Wextra lineeditor.c -o lineeditor
./lineeditor
```

To load a file at startup:
```bash
./lineeditor todo.txt
```

## Files
- `lineeditor.c` — C source code
- `lineeditor.exe` — compiled Windows executable (optional; can be regenerated using GCC)
- `HELP.md` — command reference and examples
- `README.md` — project overview and instructions

## Notes
- Add the actual team member names and roll numbers before submission.
- Include the handwritten paper design as a photo or scan, as required by the activity.
- Test the program and keep any sample text files you use, such as `todo.txt`, in the project folder.
