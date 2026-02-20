OOP CLI (C++)

Ovo je fakultetski projekat Command Line Interpretera koji je implementiran u jeziku C++.

## Podrzane komande



* echo
* time
* date
* tr
* touch
* head
* prompt
* rm
* truncate
* batch
* wc



* input/output redirekcije (<, >, >>)
* PIPE (`|`)



\## PRIMER KORISCENJA



```bash

echo "Hello World"

wc -w input.txt

echo "I love C" | tr "C" "C++" | wc -c

head -n 3 < file.txt

