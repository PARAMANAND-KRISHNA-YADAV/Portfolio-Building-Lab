/*
 * Simple Line Editor in C
 * Data structure: dynamic array of heap-allocated strings (char **).
 *   - O(1) access by line number, which is how every command addresses text
 *   - insert/delete shift pointers only (memmove), never the text itself
 *   - grows automatically (doubling), so no fixed document size
 * Features: insert, append, delete, display, save, load,
 *           search, find & replace, undo, line/word count.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT        1024
#define MAX_UNDO         20
#define INITIAL_CAPACITY 8

typedef struct {
    char **lines;
    int    count;
    int    capacity;
} Document;

static Document doc;
static Document undo_stack[MAX_UNDO];
static int      undo_top = 0;

/* ---------- memory helpers ---------- */

static char *copy_string(const char *s)
{
    char *p = malloc(strlen(s) + 1);
    if (!p) {
        fprintf(stderr, "Fatal: out of memory\n");
        exit(1);
    }
    strcpy(p, s);
    return p;
}

static void doc_init(Document *d)
{
    d->count = 0;
    d->capacity = INITIAL_CAPACITY;
    d->lines = malloc(d->capacity * sizeof(char *));
    if (!d->lines) {
        fprintf(stderr, "Fatal: out of memory\n");
        exit(1);
    }
}

static void doc_free(Document *d)
{
    for (int i = 0; i < d->count; i++)
        free(d->lines[i]);
    free(d->lines);
    d->lines = NULL;
    d->count = d->capacity = 0;
}

static void doc_clear(Document *d)
{
    doc_free(d);
    doc_init(d);
}

static Document doc_clone(const Document *src)
{
    Document c;
    doc_init(&c);
    for (int i = 0; i < src->count; i++) {
        if (c.count == c.capacity) {
            c.capacity *= 2;
            c.lines = realloc(c.lines, c.capacity * sizeof(char *));
            if (!c.lines) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }
        }
        c.lines[c.count++] = copy_string(src->lines[i]);
    }
    return c;
}

/* ---------- core document operations (index is 0-based here) ---------- */

static void doc_insert(Document *d, int index, const char *text)
{
    if (d->count == d->capacity) {
        d->capacity *= 2;
        d->lines = realloc(d->lines, d->capacity * sizeof(char *));
        if (!d->lines) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }
    }
    memmove(&d->lines[index + 1], &d->lines[index],
            (d->count - index) * sizeof(char *));
    d->lines[index] = copy_string(text);
    d->count++;
}

static void doc_delete(Document *d, int index)
{
    free(d->lines[index]);
    memmove(&d->lines[index], &d->lines[index + 1],
            (d->count - index - 1) * sizeof(char *));
    d->count--;
}

/* ---------- undo ---------- */

static void save_undo_state(void)
{
    if (undo_top == MAX_UNDO) {            /* drop the oldest snapshot */
        doc_free(&undo_stack[0]);
        memmove(&undo_stack[0], &undo_stack[1],
                (MAX_UNDO - 1) * sizeof(Document));
        undo_top--;
    }
    undo_stack[undo_top++] = doc_clone(&doc);
}

static void cmd_undo(void)
{
    if (undo_top == 0) {
        printf("Nothing to undo.\n");
        return;
    }
    doc_free(&doc);
    doc = undo_stack[--undo_top];
    printf("Undone.\n");
}

/* ---------- parsing helpers ---------- */

static const char *skip_spaces(const char *s)
{
    while (*s && isspace((unsigned char)*s)) s++;
    return s;
}

/* Reads an integer at *s; advances *s. Returns 1 on success. */
static int parse_int(const char **s, int *out)
{
    char *end;
    long v;
    *s = skip_spaces(*s);
    if (!**s) return 0;
    v = strtol(*s, &end, 10);
    if (end == *s) return 0;
    *out = (int)v;
    *s = end;
    return 1;
}

static void trim_newline(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}

/* ---------- commands ---------- */

static void cmd_display(void)
{
    if (doc.count == 0) {
        printf("(document is empty)\n");
        return;
    }
    for (int i = 0; i < doc.count; i++)
        printf("%3d | %s\n", i + 1, doc.lines[i]);
}

static void cmd_insert(const char *args)
{
    int n;
    if (!parse_int(&args, &n)) {
        printf("Usage: i <line number> <text>\n");
        return;
    }
    if (n < 1 || n > doc.count + 1) {
        printf("Error: line number must be between 1 and %d.\n", doc.count + 1);
        return;
    }
    args = skip_spaces(args);
    save_undo_state();
    doc_insert(&doc, n - 1, args);
    printf("Inserted at line %d.\n", n);
}

static void cmd_append(const char *args)
{
    args = skip_spaces(args);
    save_undo_state();
    doc_insert(&doc, doc.count, args);
    printf("Appended as line %d.\n", doc.count);
}

static void cmd_delete(const char *args)
{
    int n;
    if (!parse_int(&args, &n)) {
        printf("Usage: d <line number>\n");
        return;
    }
    if (doc.count == 0) {
        printf("Error: document is empty.\n");
        return;
    }
    if (n < 1 || n > doc.count) {
        printf("Error: line number must be between 1 and %d.\n", doc.count);
        return;
    }
    save_undo_state();
    doc_delete(&doc, n - 1);
    printf("Deleted line %d.\n", n);
}

static void cmd_save(const char *args)
{
    FILE *f;
    args = skip_spaces(args);
    if (!*args) {
        printf("Usage: s <filename>\n");
        return;
    }
    f = fopen(args, "w");
    if (!f) {
        printf("Error: cannot open '%s' for writing.\n", args);
        return;
    }
    for (int i = 0; i < doc.count; i++)
        fprintf(f, "%s\n", doc.lines[i]);
    fclose(f);
    printf("Saved %d line(s) to '%s'.\n", doc.count, args);
}

/* Loads a file into the document. Returns 1 on success. */
static int load_file(const char *filename)
{
    char buf[MAX_INPUT];
    FILE *f = fopen(filename, "r");
    if (!f) return 0;
    doc_clear(&doc);
    while (fgets(buf, sizeof buf, f)) {
        trim_newline(buf);
        doc_insert(&doc, doc.count, buf);
    }
    fclose(f);
    return 1;
}

static void cmd_load(const char *args)
{
    args = skip_spaces(args);
    if (!*args) {
        printf("Usage: l <filename>\n");
        return;
    }
    save_undo_state();
    if (!load_file(args)) {
        printf("Error: cannot open '%s'.\n", args);
        doc_free(&undo_stack[--undo_top]);  /* nothing changed: discard snapshot */
        return;
    }
    printf("Loaded %d line(s) from '%s'.\n", doc.count, args);
}

static void cmd_search(const char *args)
{
    int found = 0;
    args = skip_spaces(args);
    if (!*args) {
        printf("Usage: f <word or phrase>\n");
        return;
    }
    for (int i = 0; i < doc.count; i++) {
        if (strstr(doc.lines[i], args)) {
            printf("%3d | %s\n", i + 1, doc.lines[i]);
            found++;
        }
    }
    if (!found) printf("'%s' not found.\n", args);
    else        printf("%d matching line(s).\n", found);
}

/* Replaces every occurrence of old_s with new_s in *line. Returns count. */
static int replace_in_line(char **line, const char *old_s, const char *new_s)
{
    size_t old_len = strlen(old_s), new_len = strlen(new_s);
    int occurrences = 0;
    const char *p;
    char *result, *out;

    for (p = *line; (p = strstr(p, old_s)) != NULL; p += old_len)
        occurrences++;
    if (occurrences == 0) return 0;

    result = malloc(strlen(*line) + occurrences * (new_len > old_len ? new_len - old_len : 0) + 1);
    if (!result) { fprintf(stderr, "Fatal: out of memory\n"); exit(1); }

    out = result;
    p = *line;
    for (;;) {
        const char *hit = strstr(p, old_s);
        if (!hit) break;
        memcpy(out, p, hit - p);
        out += hit - p;
        memcpy(out, new_s, new_len);
        out += new_len;
        p = hit + old_len;
    }
    strcpy(out, p);

    free(*line);
    *line = result;
    return occurrences;
}

static void cmd_replace(const char *args)
{
    int n = 0, all = 0, total = 0;
    char old_s[MAX_INPUT], new_s[MAX_INPUT];
    const char *slash;

    args = skip_spaces(args);
    if (strncmp(args, "all", 3) == 0 && (isspace((unsigned char)args[3]) || args[3] == '\0')) {
        all = 1;
        args += 3;
    } else if (!parse_int(&args, &n)) {
        printf("Usage: r <line number|all> <old>/<new>\n");
        return;
    }
    args = skip_spaces(args);
    slash = strchr(args, '/');
    if (!slash || slash == args) {
        printf("Usage: r <line number|all> <old>/<new>\n");
        return;
    }
    snprintf(old_s, sizeof old_s, "%.*s", (int)(slash - args), args);
    snprintf(new_s, sizeof new_s, "%s", slash + 1);

    if (!all && (n < 1 || n > doc.count)) {
        printf("Error: line number must be between 1 and %d.\n", doc.count);
        return;
    }
    if (doc.count == 0) {
        printf("Error: document is empty.\n");
        return;
    }

    save_undo_state();
    if (all) {
        for (int i = 0; i < doc.count; i++)
            total += replace_in_line(&doc.lines[i], old_s, new_s);
    } else {
        total = replace_in_line(&doc.lines[n - 1], old_s, new_s);
    }
    if (total == 0) {
        printf("'%s' not found.\n", old_s);
        doc_free(&undo_stack[--undo_top]);  /* nothing changed: discard snapshot */
    } else {
        printf("Replaced %d occurrence(s).\n", total);
    }
}

static void cmd_stats(void)
{
    int words = 0;
    for (int i = 0; i < doc.count; i++) {
        int in_word = 0;
        for (const char *p = doc.lines[i]; *p; p++) {
            if (isspace((unsigned char)*p)) in_word = 0;
            else if (!in_word) { in_word = 1; words++; }
        }
    }
    printf("Lines: %d   Words: %d\n", doc.count, words);
}

static void cmd_help(void)
{
    printf(
        "Commands:\n"
        "  i <n> <text>      Insert text as line n (existing lines shift down)\n"
        "  a <text>          Append text at the end\n"
        "  d <n>             Delete line n\n"
        "  p                 Display the document\n"
        "  s <file>          Save to file\n"
        "  l <file>          Load from file (replaces current document)\n"
        "  f <text>          Search for a word/phrase\n"
        "  r <n|all> <old>/<new>   Find & replace on line n or whole document\n"
        "  u                 Undo last change\n"
        "  c                 Line and word count\n"
        "  h                 Show this help\n"
        "  q                 Quit\n");
}

/* ---------- main loop ---------- */

int main(int argc, char *argv[])
{
    char input[MAX_INPUT];

    doc_init(&doc);

    if (argc > 1) {
        if (load_file(argv[1]))
            printf("Loaded %d line(s) from '%s'.\n", doc.count, argv[1]);
        else
            printf("Could not open '%s'. Starting with an empty document.\n", argv[1]);
    }

    printf("Line Editor - type 'h' for help.\n");

    for (;;) {
        const char *p;
        char cmd;

        printf("> ");
        if (!fgets(input, sizeof input, stdin)) break;     /* EOF */
        trim_newline(input);

        p = skip_spaces(input);
        if (!*p) continue;
        cmd = (char)tolower((unsigned char)*p);
        p++;

        if (cmd != 'a' && cmd != 'i' && *p && !isspace((unsigned char)*p) && !isdigit((unsigned char)*p)) {
            printf("Unknown command. Type 'h' for help.\n");
            continue;
        }

        switch (cmd) {
            case 'i': cmd_insert(p);  break;
            case 'a': cmd_append(p);  break;
            case 'd': cmd_delete(p);  break;
            case 'p': cmd_display();  break;
            case 's': cmd_save(p);    break;
            case 'l': cmd_load(p);    break;
            case 'f': cmd_search(p);  break;
            case 'r': cmd_replace(p); break;
            case 'u': cmd_undo();     break;
            case 'c': cmd_stats();    break;
            case 'h': cmd_help();     break;
            case 'q':
                doc_free(&doc);
                for (int k = 0; k < undo_top; k++) doc_free(&undo_stack[k]);
                return 0;
            default:
                printf("Unknown command. Type 'h' for help.\n");
        }
    }

    doc_free(&doc);
    for (int k = 0; k < undo_top; k++) doc_free(&undo_stack[k]);
    return 0;
}