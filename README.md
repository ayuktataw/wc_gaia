# Word Count (wc) Utility

A lightweight C implementation of the Unix `wc` command for counting lines, words, and characters in files and standard input.

## Features

- **Line counting** (`-l`): Count the number of lines in input
- **Word counting** (`-w`): Count the number of words in input
- **Character counting** (`-c`): Count the number of characters in input
- **Combined options**: Support for combined short flags (e.g., `-lw` for lines and words)
- **Multiple input modes**: Read from files or standard input
- **Default behavior**: When no options are specified, display all three counts

## Building

Build the main program using the Makefile:

```bash
make
```

Or compile manually:

```bash
gcc -std=c11 -Wall -Wextra -o wc_gaia src/program.c src/hillman_wc.c
```

### Installation

You can install the executable and its man page with:

```bash
make install                # installs to /usr/local by default
# or
make PREFIX=/usr install    # install under /usr
```

To remove the files again:

```bash
make uninstall
```

The man page is installed to `$(PREFIX)/share/man/man1/wc_gaia.1`.
You may need to run `mandb` or `makewhatis` to update the manual database.


## Usage

### Basic syntax

```bash
./wc_gaia [OPTIONS] [FILE]
```

### Options

- `-l`: Count lines only
- `-w`: Count words only
- `-c`: Count characters only
- Combinations like `-lw`, `-lc`, `-wc` are supported

### Examples

Count all metrics (lines, words, characters) from a file:

```bash
./wc_gaia myfile.txt
```

Count lines only from stdin:

```bash
echo "hello world" | ./wc_gaia -l
```

Count words and characters from a file using combined options:

```bash
./wc_gaia -wc myfile.txt
```

## Testing

Run the unit test suite:

```bash
make test
```

Or manually:

```bash
gcc -std=c11 -Wall -Wextra -I. -D_POSIX_C_SOURCE=200809L -o tests/test_wc tests/test_wc.c hillman_wc.c
./tests/test_wc
```

## Project Structure

```
.
├── Makefile               # Build configuration
├── README.md              # This file
├── AUTHORS                # Author information
├── COPYING                # GPL v3 license
├── src/
│   ├── program.c          # Main entry point
│   ├── hillman_wc.c       # Implementation of wc functions
│   └── hillman_wc.h       # Public header with function declarations
├── tests/
│   └── test_wc.c          # Unit tests for all functions
└── doc/                   # Documentation (future: man pages, etc.)
```

## Architecture

### Core Components

- **`program.c`**: Entry point; orchestrates stdin detection, option parsing, data reading, and result display
- **`hillman_wc.c`**: Implements counting functions and option parsing
- **`hillman_wc.h`**: Public interface and global state definitions

### Key Functions

- `fn_stdin_has_data()`: Detects if data is available on stdin using `poll()`
- `fn_inteprete_options()`: Parses command-line options
- `fn_process_options()`: Handles individual option flags
- `fn_read_data_from_file()`: Reads and counts data from a file
- `fn_read_data_from_stdin()`: Reads and counts data from stdin
- `fn_execute_count()`: Accumulates line, word, and character counts
- `fn_count_lines()`: Counts newline characters
- `fn_count_words()`: Counts whitespace-delimited tokens
- `fn_count_characters()`: Counts bytes using `strlen()`
- `fn_display_result()`: Formats and prints output

### Global State

- `opts`: Configuration struct tracking which metrics to display
- `res`: Result struct accumulating counts across input

## Cleaning

Remove build artifacts:

```bash
make clean
```

## Notes

- Input is read line-by-line using `fgets()` with a 2046-byte buffer
- Words are detected by whitespace boundaries (spaces, tabs, newlines)
- Character counts include newline characters
- When no options are specified, all three counts are displayed by default
- Combined short options are fully supported (e.g., `-lwc`, `-cw`)

## Future Extensions

- Support for multiple files
- GNU-style long options (`--lines`, `--words`, `--characters`)
- Additional metrics (byte count, width detection)
- Performance optimizations for very large files
