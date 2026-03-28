# text2pointer

A Small **recursive-descent source-to-source** compiler that converts natural language pointer descriptions into valid C declarations.

Parses a simple English-like DSL describing pointers, arrays, functions, and structs, and outputs the equivalent C type declaration.

--- 
# Features

- Recursive-descent parser
- Simple lexer + parser implementation
- Interactive REPL mode
- Built-in test suite
- Supports:
  - pointers
  - arrays
  - functions
  - structs
  - deeply nested declarations

## Build
Compile using `make`:

```bash
make
```
This will produce the `./text2pointer` executable 

## Run

Interactive mode:
```bash
./text2pointer
< x is a pointer to int
> int *x

< y is an array of 10 floats
> float y[10]
```

## Options

Run tests:
```bash
./text2pointer -t
```
Run tests with input/output:
```bash
./text2pointer -t -v
```
