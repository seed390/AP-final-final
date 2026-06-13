# 고급프로그래밍 Final — Hands-on Practice Pack

13 exercises covering the whole course, weighted toward the final's lec6–9
material. Each `exercises/NN_*.c` is a stub with TODOs; `solutions/NN_*.c` is a
working, warning-clean answer. **Try the stub first, check the solution after.**

## Exercise map (★ = high yield for the final)

| #  | Topic | Lecture |
|----|-------|---------|
| 01 | loops & I/O (warmup) | lec1–3 |
| 02 | arrays 1D & 2D | lec3 |
| 03 | functions & recursion | lec4 |
| 04 ★ | pointers & swap | lec5–7 |
| 05 ★ | struct, typedef, `.` vs `->` | lec8 |
| 06 | union & enum | lec8 |
| 07 | array of structs | lec8 |
| 08 ★ | malloc/calloc/realloc/free | lec9_1 |
| 09 | dynamic strings & string.h | lec9_2 |
| 10 | array of strings (`char**`) | lec9_2 |
| 11 ★ | singly linked list | lec9_4 |
| 12 | dynamic 2D matrix | lec9_5 |
| 13 ★ | function pointers & qsort | lec9_6 |
| 14 ★ | strings in depth (array vs pointer, strcmp, strncpy) | lec10 |
| 15 | preprocessor (macros, conditional compilation) | lec11 |

> ⚠️ lec10–11 weren't in the Final slide deck — confirm with your professor
> whether the final reaches the preprocessor. Included here to be safe.

### The professor's own practice (in the original code zip, not this pack)
Closest thing to real exam questions — drill these too:
- `lec6/lec6_example1–4` (`_q` = problem, `_a` = answer): array max/min/avg,
  2D student-score tables.
- `hw2/contacts_q.c`: a struct-array address book with strcpy/fgets/strcmp.

## Run with plain gcc

```bash
cd exercises
gcc -Wall -Wextra -std=c11 04_pointers.c -o 04 && ./04
# exercise 13 takes command-line numbers:
gcc 13_qsort_argv.c -o 13 && ./13 9 3 7 1 5
```

Or use the helper (compiles + runs by number):

```bash
./check.sh 04            # runs exercises/04
./check.sh 04 sol        # runs solutions/04
./check.sh 13 sol 9 3 7  # pass args after
```

## Recommended Claude Code workflow

This pack is built to be a live tutor inside Claude Code.

1. Download and unzip this folder, then in a terminal:
   ```bash
   cd 고프램_practice
   claude
   ```
2. Open an exercise stub, fill in the TODOs yourself, then ask Claude Code to
   **grade it without showing the answer first** — e.g.:
   > "Compile exercises/11_linked_list.c, run it, and tell me what's wrong.
   > Give me a hint, not the solution."
3. When stuck, ask for **one hint at a time**. Only diff against
   `solutions/` once you've made a real attempt.
4. Ask it to **quiz you**: "Ask me 5 rapid pointer/memory questions from the
   study guide and check my answers."
5. Drill the danger zone: "Give me a buggy malloc/free snippet and ask me to
   find the leak or use-after-free."

The goal is to be able to write each ★ pattern **from a blank file**. That's
what the final tests.

See `STUDY_GUIDE.md` for the full concept review and cheat sheet.
