ASSIGNMENT 15 | C FILE HANDLING AND DATASET PREPROCESSING

Open this extracted folder in VS Code, and run commands from this folder.
Each Q file is a separate program with its own main().

macOS and Linux (example):
  clang -std=c11 -Wall -Wextra -pedantic Q1.c -o Q1
  ./Q1

Compile all 14 without running them (macOS zsh or Bash):
  for i in {1..14}; do clang -std=c11 -Wall -Wextra -pedantic "Q$i.c" -o "Q$i" || break; done

Run the programs one at a time so you can enter their inputs:

  Q1  Enter name, roll number, course and three marks, one per line.
  Q2  Reads the supplied notes.txt (or the one made by Q1).
  Q3  Reads source.txt and creates destination.txt.
  Q4  Enter a record count, then roll number, name and marks for each.
      It appends to students.txt, so each run can add more records.
  Q5  Reads story.txt and displays the longest line.
  Q6  For the sample, enter cat then dog. It replaces complete words
      case-sensitively and writes output.txt.
  Q7  For the sample, enter statistics.txt. Tabs and newlines count as
      characters, but do not count as literal spaces or special characters.
  Q8  Enter roll number, name and marks for each of five students.
      It creates or overwrites students.dat on your computer.
  Q9  Enter a record count, then ID, name, department and salary.
      It appends to employees.dat and displays all records.
  Q10 Run Q8 first, then enter a saved roll number to look up.
  Q11 Run Q8 first, then enter a saved roll number and new marks.
      Use Q10 again to confirm. Running Q8 again overwrites the update.
  Q12 Enter ten integers, then a position from 1 to 10.
  Q13 Analyzes complete, valid rows of students.csv as supplied. Shows the
      original nonblank row count separately from the rows analyzed.
      Does not remove duplicate IDs; that is the job of Q14.
  Q14 Cleans students.csv; keeps the first valid occurrence of each ID,
      removes invalid rows, and fills missing marks with the mean of the
      remaining known marks. Blank lines and the header are not counted
      as records. Rows invalid for reasons other than missing marks count as
      invalid before ID deduplication. Corrected rows are included in final.
      If all retained marks are missing, there is no mean; the program
      reports an error without changing either output file.

For Q14's included sample: Original 8, Duplicate 1, Invalid 2,
Corrected 1, Final 5. The missing mark becomes 80.

Q13 and Q14 accept a header in the stated order and quoted fields with commas
and doubled quotes. Each CSV record is expected to occupy one line.
The .dat files are created as native binary records. Create them with
these programs on the same computer/compiler that reads them.
