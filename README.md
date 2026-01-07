# Text file inspector
## Author: Michael Feeney
## Date: 2025-01-06

### Description:

- The goal is to have a program that examines a text-based structured data file
	(usually CSV), and parse through to identify problems that may prevent accurate 
	import to a data analysis program.
 
- This includes delimiter issues, incorrect number of columns, improper quotes, and 
	maybe other things like encoding problems.

- The idea is also to be able to read in quickly, perhaps using multithreading, and 
	be able to identify the row where the issue is found, and possibly write a copy 
	of the data with the offending rows removed.
