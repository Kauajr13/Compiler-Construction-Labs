# Syntactic Analyzer (Recursive Descent Parser)

A C implementation of a Recursive Descent Parser for a Pascal-like language. This component verifies the grammatical structure of the source code against defined production rules.

## Overview

The parser consumes tokens produced by an integrated lexical analyzer and traverses the grammar tree. If the input violates the grammar rules (e.g., missing semicolon, invalid keyword order), the parser halts with an error.



## Grammar Rules Supported

The parser handles the following constructs:

* **Program Structure:** `program <id>; <block> .`
* **Declarations:** Variables (`var`), Procedures (`procedure`), and Functions (`function`).
* **Control Flow:** `if-then-else`, `while-do`.
* **Commands:** Assignments (`:=`), Compound blocks (`begin ... end`), Read/Write calls.
* **Expressions:** Arithmetic and logical operations with precedence handling.

## Integrated Components

Unlike the standalone Lexical Analyzer, this project includes a simplified tokenizer within `parser.c` that normalizes inputs to generic types:
* `ident`: Any valid identifier.
* `numero`: Any numeric literal.
* Reserved words are matched literally.

## Compilation and Usage

1.  **Compile:**
    ```bash
    gcc src/parser.c -o parser
    ```

2.  **Run:**
    ```bash
    ./parser tests/valid_code.txt
    ```
