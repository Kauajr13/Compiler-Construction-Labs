# Compiler Construction Labs

Repository dedicated to projects developed for the Compiler Construction course at UNESP.

## Projects

### 1. [Lexical Analyzer](./Lexical-Analyzer)
A standalone scanner written in C that tokenizes source code based on a predefined grammar. It handles symbol table lookups, state transitions for multi-character operators (e.g., `:=`, `<=`), and comment filtering.

### 2. [Syntactic Analyzer](./Syntactic-Analyzer)
A Recursive Descent Parser that validates the syntax of the source code. It implements a top-down approach, containing functions for each non-terminal symbol of the grammar (e.g., `program`, `block`, `statement`).
---

## Technologies
* **Language:** C (Standard Library)
* **Tools:** GCC Compiler

