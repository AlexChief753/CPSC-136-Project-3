Some notes about this project:

> "The [] operator must be updated to only permit access to in-use elements."
I am not sure how to demonstrate this without aborting the program, as the denial of access
results in an assertion failure and causes the program to abort. See Array.h lines 258-285.

Not sure how many changes were supposed to be included in the .xlsx file, so I only 
included major changes to Array.h.

The other text file exists to be read into an Array via the overloaded stream insertion operator.