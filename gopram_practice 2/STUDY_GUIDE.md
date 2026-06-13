# 고급프로그래밍 (Advanced Programming) — Final Study Guide

**Exam:** 6/19 (Thu) 13:00–14:50 · cumulative ("whole chapter") · Prof. 이태규

This guide is built from your two slide decks. The final is cumulative, so it
reviews the midterm material (lec0–7) and then goes deep on the lecture 6–9
content that the final emphasizes: **pointers, structs, dynamic memory, linked
lists, strings, and qsort/command-line args.** Spend most of your time on Part 2.

How to use this: read a section, then do the matching exercise in
`exercises/` (compile + run, don't just read). Pitfalls are where exam points
are won and lost — read those twice.

---

## PART 0 — Mental model (read this first)

C has no garbage collector, no bounds checking, and no objects. Coming from
JavaScript, the three things that will trip you up:

1. **Memory is manual.** If you `malloc`, you must `free`. Nobody cleans up.
2. **A variable IS a box at an address.** A pointer is another box holding that
   address. This is the whole second half of the course.
3. **Arrays are not values.** An array name decays into a pointer to its first
   element. You cannot assign, copy, or return an array by name.

Keep this picture in your head for every pointer question:

```
int  x = 5;        // x:   [ 5 ]            at address 0x100
int *p = &x;       // p:   [ 0x100 ]        at address 0x200
                   // *p reads/writes the box p points to  → 5
                   // &x is the address of x               → 0x100
```

---

## PART 1 — Midterm review (lec0–lec5) — fast refresher

You said you forgot this. It's lower-yield on the final but still fair game, and
everything in Part 2 is built on it. Skim, then do the warmup exercises.

### 1.1 Program skeleton, compiling, I/O (lec0–1)
- Every program: `#include <stdio.h>` → `int main(void) { ... return 0; }`.
- Compile: `gcc first.c -o first` then run `./first`. (`.c` → `.o` object →
  `.exe`/binary, linked by gcc.)
- **Output:** `printf("text %d %f %c %s\n", i, f, ch, str);`
- **Input:** `scanf("%d", &x);` — note the **`&`**. You pass the *address* so
  scanf can write into your variable. Forgetting `&` is the #1 scanf bug.

Format specifiers you must know cold:
`%d` int · `%f` float/double in printf · `%lf` double in scanf · `%c` char ·
`%s` string · `%p` pointer/address · `%x` hex · `%u` unsigned.

### 1.2 Types, operators, casting (lec3)
- Integer types: `char` (1B), `int` (4B), `long`; `unsigned` variants.
- Floating: `float` (4B), `double` (8B).
- **Integer division truncates:** `5 / 2 == 2`. Use `5.0 / 2` or cast
  `(double)5 / 2` to get `2.5`.
- **Implicit promotion** in mixed expressions; **explicit cast** with
  `(type)value`.
- `sizeof(type)` gives bytes — central to Part 2's malloc calls.

### 1.3 Control flow (lec2)
- `if / else if / else`; cascaded ifs.
- `switch (x) { case 1: ...; break; default: ...; }` — **forgetting `break`
  causes fall-through** (a classic trick question).
- `for (init; cond; update)`, `while`, `do { } while (cond);` (runs at least
  once).
- `break` exits the loop; `continue` skips to next iteration; `goto label;`
  jumps (rarely used, but it was taught).

### 1.4 Arrays (lec3)
- 1D: `int a[5];` indices `0..4`. **No bounds checking** — `a[5]` is undefined
  behavior.
- 2D: `int m[3][4];` → row-major in memory. `m[i][j]`.
- An array's name is the address of element 0: `a == &a[0]`.

### 1.5 Functions & recursion (lec4)
- Declare: `int add(int a, int b);` Define with a body. Call `add(2,3)`.
- **C is pass-by-value.** A function gets *copies* of arguments; it cannot
  change the caller's variables — unless you pass a pointer (→ lec6 swap).
- `void` = returns nothing. A non-void function must `return` a value on every
  path.
- **Recursion:** a function calling itself; needs a base case or it never stops.
  Classic: factorial, Fibonacci, countdown.

```c
int fact(int n) {
    if (n <= 1) return 1;       // base case
    return n * fact(n - 1);     // recursive step
}
```

---

## PART 2 — Final core (lec6–lec9) — THIS IS THE EXAM

### 2.1 Pointers (lec5–7)

Two operators, opposite directions:
- `&x` → "address of x" (variable → pointer)
- `*p` → "value at p" / dereference (pointer → value)

```c
int  x = 10;
int *p = &x;     // p holds x's address
printf("%d", *p);// 10
*p = 20;         // changes x to 20  (writing THROUGH the pointer)
```

**Pointers and arrays.** `arr` decays to `&arr[0]`. So:
- `*(arr + i)` is the same as `arr[i]`.
- `p + 1` advances by `sizeof(*p)` bytes, not 1 byte (**pointer arithmetic**).

**Passing arrays to functions:** the array decays to a pointer, so the function
receives the address — meaning it *can* modify the caller's array, and
`sizeof` inside the function gives the pointer size, not the array size. Always
pass the length separately.

```c
void fill(int *a, int n) { for (int i=0;i<n;i++) a[i]=i; }
```

#### Swap — the canonical pointer exam question (lec6)
Pass-by-value fails; pass-by-pointer works. Know *why*.

```c
void swap_bad (int a, int b){ int t=a; a=b; b=t; }      // changes COPIES → no effect
void swap_good(int *a,int *b){ int t=*a; *a=*b; *b=t; } // changes ORIGINALS
// call: swap_good(&x, &y);
```

#### Pitfalls (high-value)
- **Uninitialized / wild pointer:** `int *p; *p = 5;` → crash. Always point
  somewhere valid first.
- **NULL deref:** check `if (p != NULL)` before using a pointer that might be
  null (e.g. after malloc).
- **`*p++` vs `(*p)++`:** `*p++` dereferences then advances the pointer;
  `(*p)++` increments the pointed-to value. Precedence trap.

### 2.2 Structs, typedef, union, enum (lec8)

**struct** = a bundle of named fields (a record).

```c
struct part { int number; char name[NAME_LEN+1]; int on_hand; };
struct part p1 = {528, "SSD", 10};
p1.on_hand = 12;                  // dot for a struct variable
struct part *pp = &p1;
pp->on_hand = 13;                 // arrow for a pointer to struct  (== (*pp).on_hand)
```

**typedef** makes an alias so you can drop the `struct` keyword:

```c
typedef struct { int year, month, day; } Date;
Date d = {2026, 6, 19};           // no 'struct' needed
```

- Structs **can** be copied by assignment (`p2 = p1;` copies all fields) and
  passed/returned by value — unlike arrays. (Passing a pointer is cheaper for
  big structs.)

**union** — all members share the *same* memory; only one is valid at a time.
`sizeof(union)` = size of its largest member.

```c
typedef union { int integer; float fp; char *string; } Value;
Value v; v.integer = 2;           // writing .fp now would overwrite it
```

**enum** — named integer constants, auto-numbered from 0.

```c
enum Color { RED, GREEN, BLUE };               // RED=0, GREEN=1, BLUE=2
typedef enum { MON, TUE, WED, THU, FRI } Weekday;
```

#### Pitfalls
- `.` for a struct value, `->` for a pointer to struct. Mixing them = compile
  error.
- In a union, reading a member you didn't last write = garbage.
- `char name[NAME_LEN+1]` — the **+1** is for the `'\0'` terminator. Know why.

### 2.3 Dynamic memory allocation (lec9_1) — heavily tested

Stack memory dies when a function returns; **heap** memory lives until you
`free` it. Use the heap when size is known only at runtime or data must outlive
the function. Needs `#include <stdlib.h>`.

```c
int *a = (int*)malloc(n * sizeof(int));   // UNinitialized memory
int *b = (int*)calloc(n, sizeof(int));    // zero-initialized; (count, size)
a = realloc(a, 2*n * sizeof(int));        // grow/shrink, preserves old data
free(a);                                  // release
a = NULL;                                 // good habit: avoid dangling pointer
```

**The malloc ritual (memorize this pattern):**
```c
int *p = malloc(n * sizeof(int));
if (p == NULL) { /* handle failure, e.g. return -1 */ }
... use p ...
free(p);
```

#### Pitfalls (examiners love these)
- **Forgetting to check NULL** after malloc.
- **Memory leak:** losing the only pointer to a block without freeing it.
- **Use-after-free / double-free:** using or freeing a block twice.
- **`sizeof` mistake:** `malloc(n)` when you meant `malloc(n*sizeof(int))`.
- **realloc trap:** always assign the result back (`p = realloc(p, ...)`); the
  block may move.

### 2.4 Dynamic strings & string.h (lec9_2)

A C string is a `char` array ending in `'\0'`. With dynamic memory:

```c
char *s = malloc(50 * sizeof(char));
strcpy(s, "hello");          // copies including '\0'
size_t len = strlen(s);      // 5  — does NOT count '\0'
free(s);
```

Key `<string.h>`: `strlen` (length, no `\0`), `strcpy`/`strncpy` (copy),
`strcmp` (0 if equal), `strcat` (append). **Array of strings** uses a double
pointer: `char **strings = malloc(n * sizeof(char*));` then malloc each row.

#### Pitfalls
- Buffer must be **`strlen + 1`** to hold the `'\0'`. Off-by-one here = overflow.
- `strcmp` returns 0 for equal — `if (strcmp(a,b))` is true when they DIFFER.

### 2.5 Linked lists (lec9_4) — likely a big problem

Self-referential struct: each node holds data + a pointer to the next node.

```c
typedef struct Node {
    int data;
    struct Node *next;     // must use the tag 'struct Node' here
} Node;

Node *createNode(int val) {
    Node *n = malloc(sizeof(Node));
    n->data = val;
    n->next = NULL;
    return n;
}
```

Traverse:
```c
for (Node *cur = head; cur != NULL; cur = cur->next)
    printf("%d ", cur->data);
```

Know how to: **build** a list, **insert** at head/tail, **traverse/print**, and
**free** the whole list (walk it, saving `next` before freeing each node).

#### Pitfalls
- Inside the struct you must write `struct Node *next;` (the typedef alias
  `Node` isn't defined yet at that point).
- Freeing: save `next` *before* `free(cur)`, or you lose the rest of the list.
- Always set a new node's `next` to `NULL`.

### 2.6 Dynamic 2D arrays / matrices (lec9_5)

Two common layouts:
- **Single block:** `int *m = malloc(rows*cols*sizeof(int));` access
  `m[i*cols + j]`.
- **Array of row pointers:** `int **m = malloc(rows*sizeof(int*));` then
  `m[i] = malloc(cols*sizeof(int));` — free each row, then `free(m)`.

### 2.7 Function pointers + qsort (lec9_6)

A function name is an address; a **function pointer** stores it so you can pass
functions as arguments or keep a table of them.

```c
void greet(void (*func)()) { func(); }    // takes a function as a parameter
greet(hello);                             // pass the function by name

int (*ops[4])(int,int) = {add, sub, mul, divide};   // array of function pointers
ops[2](10, 5);                            // calls mul(10,5)
```

**qsort** (from `<stdlib.h>`) is the headline use — it sorts any array given a
**comparator function pointer**:
```c
int cmp(const void *a, const void *b) {       // exact signature matters
    return (*(int*)a - *(int*)b);             // ascending; swap a/b for descending
}
qsort(arr, n, sizeof(int), cmp);
```

Read the prof's `lec9_6_1.c` (function as parameter), `lec9_6_2.c` (qsort), and
`lec9_6_3.c` (array of function pointers). Declaration syntax
`int (*name)(int,int)` is a classic "read this declaration" exam question.

### 2.8 Strings in depth (lec10) — full of exam traps

The single most-tested distinction: **`char arr[]` vs `char *p`** to a literal.

```c
char  date1[8] = "June 14";   // a modifiable COPY in an array
char *date2    = "June 14";   // a pointer to a read-only string LITERAL

date1[3] = 'a';   // OK  — modifying array contents
// date2[3]='a';  // CRASH — literals are read-only
// date1 = "x";   // ERROR — an array name can't be reassigned
date2 = "July 13";// OK  — the pointer can point elsewhere
```

Memorize this 2x2: arrays can be **modified but not reassigned**; pointers-to-
literals can be **reassigned but not modified**.

`<string.h>` essentials and their traps:
- `strlen(s)` — length, excludes `'\0'`. Returns `size_t` (print with `%zu`).
- `strcpy(dst, src)` / `strncpy(dst, src, n)` — the **safe** copy is `strncpy`;
  it may not null-terminate, so you do `dst[n-1] = '\0'` yourself.
- `strcat(dst, src)` — append; `dst` must be a big enough **array/heap buffer**,
  never a string literal.
- `strcmp(a, b)` — returns `0` if equal, `<0` / `>0` for ordering. **`==` on two
  strings compares addresses, not contents** (`str3 == str4` is the trap).

Traverse a string by pointer (the prof shows both forms):
```c
for (int i = 0; s[i] != '\0'; ++i) { ... }   // index form
for (; *s != '\0'; ++s) { ... }              // pointer form
```

**Arrays of strings:** `char *planets[]` (array of pointers, ragged) vs
`char planets[][8]` (rectangular 2D char array). Know the difference.

### 2.9 The preprocessor (lec11)

Runs **before** compilation — pure text substitution. Needs no `;`.

```c
#define PI 3.14159                  // object-like macro (a constant)
#define MAX(x,y) ((x) > (y) ? (x) : (y))   // function-like macro
```

**Macro hygiene — the whole point of the exam questions here:**
- **Parenthesize everything.** `#define TWO_PI 2*PI` breaks inside `360/TWO_PI`;
  write `#define TWO_PI (2*PI)`. Wrap each parameter *and* the whole body.
- **No side effects in arguments.** `MAX(++a, ++b)` evaluates an argument twice →
  increments twice. A real function `max_func(++a, ++b)` does not. Know *why*
  macro ≠ function.
- A macro has **no type** and isn't a statement; `#define N 100` then using `N`
  just pastes `100`. A stray `=` or `;` (`#define NC2 = 100;`) gets pasted too.

**Predefined macros:** `__DATE__`, `__TIME__`, `__LINE__`, `__FILE__`.

**Conditional compilation** (code included/excluded at compile time):
```c
#define DEBUG 1
#if DEBUG == 0
    ...
#elif DEBUG == 1
    printf("debug\n");
#else
    ...
#endif
```
Also `#ifdef NAME / #ifndef NAME / #endif` — the basis of include guards.

> ⚠️ **Scope check:** lec10 (strings) and lec11 (preprocessor) are in the
> professor's code but were **not** in the Final slide deck you gave me. Confirm
> with the syllabus/professor whether the final reaches lec11. I've included them
> because "whole chapter" implies it — better to over-prepare.

### Bonus: the prof's own practice (already in your zip)
These are the closest thing to real exam questions you have:
- `lec6/lec6_example1–4` — array max/min/avg, 2D student-score tables (each has a
  `_q` question and `_a` answer version).
- `hw2/contacts_q.c` — a struct-array address book (`Contact{name,phone,email}`)
  with add/search using `strcpy`, `fgets`, `strcmp`. Pure struct + string drill.

---

## PART 3 — One-page cheat sheet

| Concept | Syntax | Gotcha |
|---|---|---|
| address-of / deref | `&x` / `*p` | scanf needs `&` |
| struct member | `s.field` / `ptr->field` | `.` value, `->` pointer |
| typedef | `typedef struct {…} Name;` | drops `struct` keyword |
| union | shared memory | only last-written member valid |
| enum | starts at 0 | just named ints |
| malloc | `(T*)malloc(n*sizeof(T))` | check NULL, then free |
| calloc | `calloc(n, sizeof(T))` | zero-initialized; (count,size) |
| realloc | `p = realloc(p, newsize)` | assign back; may move |
| free | `free(p); p=NULL;` | no double-free / use-after-free |
| string len | `strlen(s)` | excludes `'\0'`; buffer = len+1 |
| strcmp | `strcmp(a,b)==0` | 0 means equal |
| linked node | `struct Node *next;` | use tag inside struct |
| qsort cmp | `int cmp(const void*,const void*)` | cast & deref inside |
| function pointer | `int (*fp)(int,int) = add;` | `fp(2,3)` calls it |
| main args | `main(int argc,char*argv[])` | `argv[0]` is program name |
| char arr vs ptr | `char a[]="x"` / `char *p="x"` | arr: modify not reassign; ptr: reassign not modify |
| string equal | `strcmp(a,b)==0` | `a==b` compares addresses! |
| object macro | `#define PI (3.14159)` | parenthesize; no `;` |
| func macro | `#define MAX(x,y) ((x)>(y)?(x):(y))` | wrap args; no `++` inside |
| conditional | `#if/#elif/#else/#endif`, `#ifdef` | compile-time include/exclude |
| int division | `5/2==2` | cast for real division |
| switch | needs `break;` | fall-through |
| array→func | decays to pointer | pass length separately |

**Memory bug checklist** (run through every dynamic-memory answer):
☐ checked malloc/calloc for NULL ☐ multiplied by `sizeof` ☐ every malloc has a
matching free ☐ no use-after-free ☐ realloc result assigned back ☐ string
buffer = `strlen+1`.

---

## PART 4 — Study plan for the days before 6/19

1. **Day 1:** Part 1 review + warmup exercises (`01`–`03`). Get fluent again
   fast.
2. **Day 2:** Pointers + structs (`04`–`07`). These are the conceptual core.
3. **Day 3:** Dynamic memory + strings (`08`–`10`). Drill the malloc ritual.
4. **Day 4:** Linked list + matrix + function pointers/qsort (`11`–`13`). The
   big problems.
5. **Day 5:** Strings deep-dive + preprocessor (`14`–`15`), plus the prof's own
   `lec6_example` and `hw2/contacts` problems from your zip.
6. **Day before:** redo any exercise you couldn't do from a blank file, plus the
   cheat sheet. Hand-trace one pointer diagram and one linked-list free loop.

The single best predictor of your grade: can you write each pattern **from a
blank file without looking**? Reading ≠ knowing in C. Use the practice package.

See `README.md` for how to run the exercises (in Claude Code or plain gcc).
