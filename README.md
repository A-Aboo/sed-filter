# c-filter

A small command-line utility written in C that behaves similarly to:

sed 's/pattern/***/g'

## Features

- Reads from stdin using read()
- Handles arbitrary read buffer sizes
- Replaces every occurrence of a pattern with *
- Dynamic buffer growth using realloc()
- Proper error handling with perror()

## Example

echo abcdefabc | ./filter abc

Output:

`***def***`
