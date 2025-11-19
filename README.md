*This project has been created as part of the 42 curriculum by epetrill.*

# ft_printf — small printf reimplementation

## Description

This project is a focused reimplementation of a subset of the C standard library `printf` function. It supports the following conversion specifiers: `c`, `s`, `d`/`i`, `u`, `x`, `X`, `p`, and `%%`.

The goal is pedagogical: to implement formatting and output using low-level I/O (`write`) and simple helper routines, without dynamic memory allocation. The implementation emphasizes correct null-handling for strings and pointers and uses recursive base conversion routines for numeric output.

## Instructions

1. Build the library from the repository root:

```bash
make
```

The Makefile produces `libftprintf.a`.

2. Example test program (`test.c`):

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s, num=%d, hex=%x\n", "world", 42, 255);
    return 0;
}
```

Compile and link with the produced archive:

```bash
gcc -I. test.c libftprintf.a -o test
./test
```

## Files of interest

- `ft_printf.c` — main parser and entry point `ft_printf`.
- `ft_printf_utils.c` — output helpers: `ft_putchar_mod`, `ft_putstr_mod`, number printers.
- `ft_printf.h` — public prototypes and small `t_info` struct (unused by current code).
- `ft_strlen.c` — local `ft_strlen` implementation used by number printers.
- `Makefile` — build rules producing `libftprintf.a`.

## Detailed algorithm and data-structure explanation (with justification)

This section explains the concrete choices made and why they fit the project constraints.

1) Parsing model
- Approach: single-pass, character-by-character scan of the format string. `ft_printf` advances through the format string; when it sees a `%` it delegates handling to `ft_print_distr` (and `ft_print_distr2`) which map specifiers to the appropriate output routine.
- Justification: This simple linear parser is sufficient for the limited set of supported specifiers and keeps the control flow easy to follow and test. It avoids building complex parse trees or state machines which would be overkill here.

2) Variadic argument handling
- Approach: Standard `va_list` usage. Each specifier consumes the correctly-typed argument (e.g., `int` for `d`, `unsigned` for `u`, `void *` for `p`).
- Justification: Using `va_list` is the canonical and portable way to implement variadic functions in C.

3) Numeric conversion and printing
- Approach: Recursive base conversion. Numeric printers divide the value by the base size, recursively print the higher-order digits, then print the current digit character. Functions in play include `ft_putnbr_hexa`, `ft_putnbr_dec`, and references to `ft_putnbr_base` / `ft_putnbr_base2` (from `libft`). Output is emitted directly with `write` via `ft_putchar_mod`.
- Data structures: none (no heap allocations). All operations use scalar local variables and recursion.
- Justification:
  - Simplicity: Recursive divide-and-conquer is concise and easy to implement for digit extraction.
  - No heap: The 42 pedagogical constraints often disallow dynamic allocations for small library reimplementations; recursion avoids buffers.
  - Readability: Implementation mirrors the mathematical process of base conversion and keeps functions small.

- Tradeoffs and when to change: recursion depth equals the number of digits; for standard 32/64-bit integers this is a small, predictable depth and safe. If you need to support arbitrarily large integers or optimize throughput, prefer an iterative conversion into a fixed-size stack buffer and issue a single `write` call to reduce syscalls and avoid recursion.

4) String and pointer edge cases
- Strings: `ft_putstr_mod` prints `(null)` when passed `NULL`. This behavior is preserved across the codebase.
- Pointers: `%p` prints `0x` followed by the hex representation. For a `NULL` pointer the implementation prints `(nil)` (controlled by the `f` flag in `ft_putnbr_hexa`).
- Justification: These choices match common `printf` behaviors used in testing at 42 and make behavioral expectations explicit for graders and automated tests.

## Resources

- POSIX `printf` documentation: https://man7.org/linux/man-pages/man3/printf.3.html
- C `va_list` / variadic functions reference: https://en.cppreference.com/w/c/variadic
- Typical recursive number-to-string patterns: standard C tutorials and textbooks.

## How AI was used

An AI assistant was used to generate project documentation files (this `README.md`), summarize implementation details, and suggest small improvements (e.g., adding tests and clarifying include-path expectations). No production C code behaviour was changed by the AI.

## Authors / Attribution

- epetrill (author shown in file headers).