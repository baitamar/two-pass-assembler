# Two-pass assembler in C

An assembler, written from scratch in C, for a small teaching assembly language: 16 instructions, 8 registers, 4 addressing modes and 24-bit machine words. It expands macros, translates the source in two passes and writes the machine code in hexadecimal.

I wrote it in spring 2025, without AI tools, as the final project of the Systems Programming Laboratory course at the Open University of Israel, and uploaded it here later. It is about 2,000 lines of ANSI C and uses only the standard library.

## How it works

| Stage | File | What it does |
| --- | --- | --- |
| Setup | `initiating.c` | Loads the instructions, directives and registers, with the addressing modes each instruction allows |
| Preprocessing | `preprocess.c` | Expands macros and writes the expanded source (`.am`) |
| First pass | `firstPass.c` | Checks each line, records labels and encodes everything that doesn't depend on a label |
| Second pass | `secondPass.c` | Fills in label addresses and writes the output files |

`generalfuncs.c` holds the functions that several stages share.

Two data structures do most of the work:

- **A sorted linked list of names.** One list holds the language's own reserved words and lasts for the whole run. A second holds the macros, labels, entries and externals of the current file, and is rebuilt for each file.
- **Growing arrays of encoded lines.** Code and data are collected separately, extended when they fill up, and merged at the end of the first pass.

## Build and run

You need Linux, `gcc` and `make`.

```
make
./assembler examples/meantToSucceed
```

Give file names without the `.as` ending. You can pass several at once.

The program writes its files next to the input:

| File | Contents |
| --- | --- |
| `.am` | Source after macro expansion |
| `.ob` | Machine code, one word per line |
| `.ent` | Labels this file offers to other files |
| `.ext` | Places where this file uses labels from other files |

Delete these files before assembling the same source again, because the program adds to existing files instead of replacing them.

## Example

Two instructions from `examples/meantToSucceed.as`, where `aaa` is a data label:

```
fff: add #1, r0
mov #1, aaa
```

They become the first five words in `meantToSucceed.ob`. Each line is an address followed by its contents:

```
0000100 08180c
0000101 00000c
0000102 000804
0000103 00000c
0000104 000332
```

The instruction itself comes first, followed by one extra word for each number or label it uses. Registers fit inside the instruction word.

`meantToSucceed.as` covers all 16 instructions, and `meantToFail.as` triggers a wide range of error messages. The results of both are in `examples/expected`.

## Current limits

Negative numbers aren't fully supported, including relative jumps to an earlier line. Some invalid input isn't reported as an error.
