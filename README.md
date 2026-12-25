# Bangla Compiler

A compiler that translates Bangla programming language (`.bn` files) into C++ code and executes it. This project allows developers to write code in Bangla and run it natively.

## Prerequisites

- C++ compiler (g++)
- Windows operating system
- Basic understanding of Bangla language

## Installation

1. Clone this repository or download the source code
2. Make sure you have g++ compiler installed and added to your system PATH
3. Compile the compiler using:
   ```bash
   g++ compiler_driver.cpp -o bangla.exe
   ```

## Usage

To compile and run a Bangla program:

```bash
./bangla <filename.bn>
```

For example:
```bash
./bangla test.bn
```
if you add the bangla.exe containing directory to your system's PATH environment variable. You can simply use


```bash
bangla <filename.bn>
```

For example:
```bash
bangla test.bn
```

## Project Structure

- `compiler_driver.cpp`: Main compiler driver that handles file I/O and compilation process
- `lexer.cpp`: Lexical analyzer for tokenizing Bangla code
- `parser.cpp`: Parser that converts Bangla code to C++ code
- `test.bn`: Sample Bangla code file

## Features

- UTF-8 support with BOM handling
- Direct compilation to executable
- Automatic cleanup of temporary files
- Error handling and reporting
- Simple command-line interface

## Error Handling

The compiler provides error messages for common issues:
- File reading errors
- Compilation errors
- Runtime errors
- Invalid command usage

## Contributing

Feel free to contribute to this project by:
1. Forking the repository
2. Creating a new branch for your feature
3. Submitting a pull request

## License

This project is open source. Feel free to use and modify as needed.

## Note

This is an experimental compiler and should be used for educational purposes. Make sure your Bangla source files are saved with UTF-8 encoding for proper character handling.