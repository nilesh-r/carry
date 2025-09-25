SimpleLang Compiler
A minimalist compiler for SimpleLang, an educational high-level language. This program, written in a single C file, translates SimpleLang code into assembly language for a custom 8-bit CPU, demonstrating the core principles of compiler design.

About SimpleLang
SimpleLang is a tiny, C-like procedural language designed for simplicity. It includes only the most basic constructs, making it an ideal target for a first compiler project.

Features
Variable Declaration: All variables are integers (int).

Assignment: Use the = operator to assign values.

Arithmetic: Supports addition (+) and subtraction (-).

Conditionals: if (a == b) { ... } for equality checks.

Comments: Single-line comments starting with //.

C

// --- Sample SimpleLang Code ---

// Declare variables that will be used
int a;
int b;
int result;

// Assign initial values
a = 42;
b = 12;

// Perform a calculation
result = a - b;

// Check a condition
if (result == 30) {
  result = result + 1;
}
Getting Started
To use the compiler, you will need a C compiler like GCC installed on your system.

1. Compile the Compiler
First, compile the compiler.c source code to create an executable program.

Bash

gcc compiler.c -o compiler
This command creates an executable file named compiler.

2. Write a Program
Create a text file and write your SimpleLang code. Save it with a .sl extension, for example, my_program.sl.

3. Generate Assembly Code
Run the compiler and provide your .sl file as an argument. The resulting 8-bit assembly code will be printed to the terminal.

Bash

./compiler my_program.sl
Example Workflow
Here is a complete example from start to finish.

1. Create example.sl:

C

// example.sl
int x;
int y;
x = 15;
y = 20;
y = y + x;
2. Run the compiler:

Bash

./compiler example.sl
3. View the Output:

The command will produce the following assembly code, ready to be run on the 8-bit CPU simulator.

Code snippet

LDI 15
STA 0x10 ; Store x
LDI 20
STA 0x11 ; Store y
LDA 0x11 ; Load y
ADD 0x10 ; Add x
STA 0x11 ; Store y
HLT
