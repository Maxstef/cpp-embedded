// What does the compiler see after preprocessing?
// Run these commands from the repository root, one line at a time.
//
// mkdir -p build
// clang++ -std=c++17 -E -P 01-compilation/examples/build_stages.cpp -o build/stages.ii
// cat build/stages.ii
// clang++ -std=c++17 -O0 -S build/stages.ii -o build/stages.s
// clang++ -c build/stages.s -o build/stages.o
// clang++ build/stages.o -o build/stages
// ./build/stages
// echo $?
//
// -E stops after preprocessing. -P hides line markers to keep the output short.
// The .ii suffix tells Clang the input is already preprocessed C++.
// -S emits assembly for this machine. -O0 keeps optimization to a minimum.
// With assembly as input, -c assembles it into an object file without linking.
// The last clang++ command links the object with the runtime into an executable.

// The preprocessor replaces each use of this macro below with the token 7.
// There is no C++ variable called SAMPLE_COUNT and no header to expand.
#define SAMPLE_COUNT 7

// This declaration tells the compiler how to check the call inside main.
// The semicolon ends the declaration. The function body appears further down.
int remaining(int received);

int main() {
    // Predict the exit status before running. This program prints no text.
    // A nonzero status normally signals failure. Here we use it only to
    // make a small result visible in the shell without including <iostream>.
    return remaining(SAMPLE_COUNT);
}

// This definition supplies the code for the function declared above.
// The argument initializes received. Subtraction happens in the function,
// and return passes the result back to main.
int remaining(int received) {
    return 10 - received;
}

// Expected: ./build/stages prints nothing. The following echo $? prints 3.


// RESULTS:
// cpp-embedded % ./build/stages
// cpp-embedded % echo $?
// 3
// cpp-embedded % file build/stages.ii
// build/stages.ii: c program text, ASCII text
// cpp-embedded % file build/stages.s
// build/stages.s: assembler source text, ASCII text
// cpp-embedded % file build/stages.o
// build/stages.o: Mach-O 64-bit object arm64
// cpp-embedded % file build/stages
// build/stages: Mach-O 64-bit executable arm64