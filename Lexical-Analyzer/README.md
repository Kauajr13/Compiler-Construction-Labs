# Lexical Analyzer (Scanner)

A C implementation of a Lexical Analyzer for a Pascal-like language subset. This component is the first phase of a compiler, responsible for reading the source code character by character and grouping them into meaningful tokens.

## Features

* **Token Recognition:** Identifies keywords (PROGRAM, VAR, BEGIN, END, etc.), operators (+, -, *, :=), and delimiters.
* **Case Insensitivity:** The scanner converts input to uppercase, treating `begin` and `BEGIN` as identical tokens.
* **Comment Handling:** Ignores comments enclosed in `(* ... *)`.
* **Error Detection:** Reports lexical errors for unrecognized characters.

## Token Support

The analyzer maps the input to the following internal codes:

| Category | Examples |
| :--- | :--- |
| **Keywords** | PROGRAM, IF, WHILE, READ, WRITE, INTEGER, BOOLEAN |
| **Operators** | +, -, *, DIV, OR, AND, NOT, >, <, = |
| **Delimiters** | ;, ., ,, (, ), [, ] |
| **Assignment** | := |
| **Literals** | Integers (digits sequences) |
| **Identifiers** | Alphanumeric sequences starting with a letter |

## Structure

* `src/analyzer.c`: Main source code containing the state machine and symbol table.
* `tests/error_code.txt`: Sample source code used for validation.
* `tests/valid_code.txt`: Sample source code used for validation.

## Compilation and Usage

1.  **Compile the source code:**
    ```bash
    gcc src/analyzer.c -o lexer
    ```

2.  **Run with valid input:**
    ```bash
    ./lexer tests/valid_code.txt
    ```

3.  **Run with error test case:**
    ```bash
    ./lexer tests/error_code.txt
    ```
