# HELP — Simple Line Editor in C

## 1. Compile the program

Open a terminal in the folder containing `lineeditor.c`.

**GCC (Windows / MinGW):**
```powershell
gcc -std=c11 -Wall -Wextra lineeditor.c -o lineeditor.exe
.\lineeditor.exe
```

**Linux / macOS:**
```bash
gcc -std=c11 -Wall -Wextra lineeditor.c -o lineeditor
./lineeditor
```

To open an existing text file when the editor starts, pass its filename as an argument:

```powershell
.\lineeditor.exe todo.txt
```

If no filename is supplied, the editor starts with an empty document.

## 2. Commands

Type a command at the `>` prompt. Commands are case-insensitive.

| Command | Syntax | Purpose |
|---|---|---|
| Insert | `i <line number> <text>` | Insert text at the given 1-based line number. Existing lines shift down. |
| Append | `a <text>` | Add text as a new final line. |
| Delete | `d <line number>` | Delete the specified 1-based line. |
| Print | `p` | Display all lines with their line numbers. |
| Save | `s <filename>` | Save the current document to a text file. |
| Load | `l <filename>` | Load a text file, replacing the current document. |
| Find | `f <word or phrase>` | Find and display every line containing the text. |
| Replace | `r <line number\|all> <old>/<new>` | Replace text on one line or throughout the document. |
| Undo | `u` | Undo the most recent change, if an undo snapshot is available. |
| Count | `c` | Display the number of lines and words. |
| Help | `h` | Display the built-in command list. |
| Quit | `q` | Exit the editor. |

Line numbers start at **1**. When inserting into an empty document, use line number `1`.

## 3. Usage examples

Assume the document is initially empty.

### Append two lines
```text
> a Buy groceries
Appended as line 1.
> a Complete C assignment
Appended as line 2.
```

### Display the document
```text
> p
  1 | Buy groceries
  2 | Complete C assignment
```

### Insert a line
```text
> i 2 Submit lab record
Inserted at line 2.
```
The old second line moves to line 3.

### Delete a line
```text
> d 1
Deleted line 1.
```

### Search
```text
> f assignment
```
The editor prints each matching line and its line number.

### Replace on one line
```text
> r 1 C/C programming
```
This replaces every occurrence of `C` with `C programming` on line 1.

### Replace throughout the document
```text
> r all Buy/Purchase
```
This replaces every occurrence of `Buy` with `Purchase` in all lines.

The replacement format uses `/` as a separator. Do not include `/` inside the old or new text.

### Undo
```text
> u
Undone.
```
Undo restores the previous document state for supported editing operations. The editor keeps up to 20 undo snapshots.

### Save and load
```text
> s todo.txt
> l todo.txt
```
Saving writes the current lines to the named file. Loading replaces the current document with the contents of the named file.

### Count lines and words
```text
> c
Lines: 2   Words: 5
```
The word count treats sequences of non-whitespace characters as words.

## 4. Notes

- The document is stored in memory as a dynamic array of strings.
- The array expands automatically when its capacity is reached.
- Insert and delete operations shift string pointers in the array.
- Search and replacement are case-sensitive.
- If a file is not found or cannot be opened, the editor displays an error message.
- Save your work before quitting if you want to keep the latest changes.
