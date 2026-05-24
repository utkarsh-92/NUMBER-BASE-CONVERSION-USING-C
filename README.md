# Number Base Converter Using C

A beginner-friendly C project that converts a number from one base to another. For example, it can convert binary to decimal, decimal to binary, decimal to hexadecimal, hexadecimal to binary, and more.

## Objective

The objective of this project is to understand number systems and base conversion using the C programming language.

The user enters:

- A number
- The current/source base of that number
- The target base for conversion

The program validates the input and prints the converted result.

## Supported Bases

This project supports bases from `2` to `36`.

Allowed digits:

```text
0 1 2 3 4 5 6 7 8 9 A B C ... Z
```

Examples:

```text
Base 2  : 0, 1
Base 8  : 0 to 7
Base 10 : 0 to 9
Base 16 : 0 to 9 and A to F
Base 36 : 0 to 9 and A to Z
```

## Features

- Convert from any base `2` to `36`
- Convert to any base `2` to `36`
- Binary to decimal conversion
- Decimal to binary conversion
- Decimal to hexadecimal conversion
- Hexadecimal to binary conversion
- Input validation
- Supports uppercase and lowercase letters
- Supports negative numbers
- Multiple conversions in one run
- Stores successful conversions in `history.csv`
- Beginner-friendly modular C code
- Simple console interface
- Makefile included

## Folder Structure

```text
NUMBER-BASE-CONVERTER-USING-C/
|
|-- main.c
|-- converter.c
|-- converter.h
|-- history.c
|-- history.h
|-- README.md
|-- Makefile
|-- .gitignore
|-- docs/
|   |-- algorithm.md
|-- examples/
|   |-- sample-runs.txt
```

## How It Works

The conversion happens in two steps:

1. Convert the input number from its source base to decimal.
2. Convert that decimal value to the target base.

Example:

```text
Input number : 1010
Source base  : 2
Target base  : 10
Result       : 10
```

## Compilation And Run

### Windows Using MSYS2 / MinGW64

Open **MSYS2 MINGW64** terminal and go to the project folder:

```bash
cd "/c/Users/kambl/OneDrive/Documents/New project/NUMBER-BASE-CONVERTER-USING-C"
```

Compile:

```bash
make
```

Run:

```bash
./base_converter.exe
```

### Linux

Compile:

```bash
make
```

Run:

```bash
./base_converter
```

### Manual Compilation

Windows:

```bash
gcc main.c -o base_converter.exe
```

Linux:

```bash
gcc main.c -o base_converter
```

## Sample Output

```text
========================================
        Number Base Converter
========================================
Supported bases: 2 to 36
Digits allowed: 0-9 and A-Z

Examples:
  Binary 1010 base 2 to base 10 = 10
  Decimal 255 base 10 to base 16 = FF
  Hexadecimal FF base 16 to base 2 = 11111111

Enter number: 1010
Enter current/source base: 2
Enter target base: 10

----------------------------------------
Input number : 1010
From base    : 2
To base      : 10
Result       : 10
----------------------------------------
Saved to     : history.csv

Do you want to convert another number? (y/n): n

Thank you for using Number Base Converter.
```

## Data Storage

Every successful conversion is stored in `history.csv`.

Example:

```csv
input_number,source_base,target_base,result
1010,2,10,10
255,10,16,FF
FF,16,2,11111111
```

This satisfies the requirement that projects taking user input should store data properly in a `.txt` or `.csv` file.

## Code Organization

The project is organized into multiple files:

```text
main.c       - Handles user input, menu loop, and output display
converter.c  - Contains base validation and conversion logic
converter.h  - Function declarations and constants for conversion
history.c    - Saves conversion records into history.csv
history.h    - Function declaration and history file name
```

## Presentation Explanation Points

### Why This Approach Was Chosen

The project first converts the input number into decimal, then converts decimal into the target base. This approach is simple, reliable, and easy to explain because decimal acts as a common intermediate form between any two bases.

### Why These Data Structures Were Used

- `char array`: Used to store input numbers because bases above 10 require letters such as `A-F`.
- `unsigned long long`: Used to store the intermediate decimal value and support reasonably large positive values.
- `int`: Used for source base, target base, digit values, and status checks.
- `CSV file`: Used for history storage because it is simple, readable, and can be opened in Excel.

### Logic Behind Implementation

Source base to decimal:

```text
decimal_value = decimal_value * source_base + digit_value
```

Decimal to target base:

```text
repeatedly divide decimal_value by target_base
store remainders
reverse the remainders to get final answer
```

## GitHub Collaboration Checklist

For group submission:

- Add every group member using GitHub repository collaboration settings.
- Make sure every member accepts the collaboration request.
- Each member should make meaningful commits.
- Do not upload only executable files; source code files must be present.
- Keep commits clear, for example:
  - `Add base conversion logic`
  - `Add CSV history storage`
  - `Improve README documentation`

## More Examples

```text
1010 base 2  to base 10 = 10
10   base 10 to base 2  = 1010
255  base 10 to base 16 = FF
FF   base 16 to base 10 = 255
77   base 8  to base 10 = 63
Z    base 36 to base 10 = 35
```

## Error Handling

The program checks:

- Empty input
- Invalid base values
- Invalid digits for the selected base
- Numbers that are too large for this beginner version

Example:

```text
Enter number: 102
Enter current/source base: 2
Enter target base: 10
Error: '102' is not valid for base 2.
```

## Future Improvements

- Add support for floating-point numbers
- Add arbitrary large number conversion
- Add GUI version
- Add conversion history
- Add unit tests

## GitHub Project Description

Number Base Converter built using C. Converts numbers between base 2 and base 36 with input validation, negative number support, and beginner-friendly modular code.
