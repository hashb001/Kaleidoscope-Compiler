# Kaleidoscope Compiler

Building a compiler for the toy language "Kaleidoscope" by following LLVM's
official "My First Language Frontend" tutorial.

Reference: https://llvm.org/docs/tutorial/MyFirstLanguageFrontend/index.html

## Progress

- [x] Chapter 1: Lexer
- [x] Chapter 2: Parser and AST
- [ ] Chapter 3: LLVM IR codegen
- [ ] Chapter 4: JIT and optimizer
- [ ] Chapter 5: Control flow
- [ ] Chapter 6: User-defined operators
- [ ] Chapter 7: Mutable variables
- [ ] Chapter 8: Object files
- [ ] Chapter 9: Debug info
- [ ] Chapter 10: Wrap-up

## Building

Requires clang and LLVM dev tools.

\`\`\`bash
clang++ -o lexer lexer.cpp
./lexer
\`\`\`

## Environment

Built and tested on WSL2 (Ubuntu) with LLVM 18.
