# Paper Design Guide — Simple Line Editor

Use this as a guide to write your own paper design before coding, as required by the activity. The assignment asks the team to choose and justify a data structure, sketch commands, and outline functions.

## 1. Chosen data structure: Dynamic array of strings

Represent the document as:

```c
typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} Document;
```

- `lines`: array of pointers; each pointer refers to one line of text.
- `count`: number of lines currently stored.
- `capacity`: number of pointer slots allocated.

**Reason:** A dynamic array grows as needed and provides direct access by line number. Insertion and deletion require shifting pointers, which is straightforward for a small line editor.

## 2. Command set

1. Insert line — `insert(line_number, text)`
2. Delete line — `delete(line_number)`
3. Display — `display()`
4. Save — `save(filename)`
5. Load — `load(filename)`
6. Search — `search(query)`
7. Find and replace — `replace(old_text, new_text)`
8. Statistics — `count_lines_words()`
9. Exit — `exit`

Line numbers are 1-based. Insertion at `count + 1` appends a line.

## 3. Core logic to hand-write

### Insert
1. Check that line number is between 1 and `count + 1`.
2. Increase array capacity if needed.
3. Allocate memory and copy the new text.
4. Shift pointers one position to the right, starting at the end.
5. Place the new line at the requested index.
6. Increase `count`.

### Delete
1. Check that line number is between 1 and `count`.
2. Free the selected line.
3. Shift later pointers one position to the left.
4. Decrease `count`.

### Display
1. If `count` is zero, display an empty-document message.
2. Otherwise print each line with its 1-based line number.

## 4. Function outline

- `init_document()` — initialize an empty document.
- `reserve_lines()` — grow pointer-array capacity.
- `insert_line()` — insert a line.
- `delete_line()` — delete a line.
- `display_document()` — print all lines.
- `save_file()` / `load_file()` — file handling.
- `search_text()` — search for a phrase.
- `find_replace()` — replace occurrences.
- `show_statistics()` — count lines and words.
- `free_document()` — release allocated memory.

**Submission reminder:** The activity requires the paper design to be submitted as a photo or scan. Write the design in your own handwriting and attach the actual paper-design photo; this Markdown guide is not a substitute for that deliverable.
