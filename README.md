# CS 210 Portfolio - Corner Grocer Item-Tracking Program

## Project Summary
The Corner Grocer program is a C++ console application designed to help a grocery store analyze daily purchase records. It reads an input text file of purchased items ('CS210_Project_Three_Input_File.txt'), tracks item frequencies, and provides a menu-driven interface  to look up specific item counts, print all frequencies, or display a text-based histogram. It also automatically generates a backup data file ('frequency.dat') for record-keeping.

## What I Did Particularly Well
I did well keeping my code organized and easy to follow. By separating the file-reading, frequency-tracking, and display logic into dedicated functions rather than crowding everything into main(), the program is much cleaner to read, test, and maintain.

## Areas for Enhancement
I could enhance the program by adding case-insensitive search (so searching for "peaches" matches "Peaches") and stronger input validation to handle unexpected user input or missing/corrupted input files more elegantly. Improving error handling and file-path checks would make the application more secure and reliable in a real-world setting.

## Challenges and Support Network
The challenging part of this project was decoding and implementing the logic for reading and inputting the grocery items accurately into the program. Even when it got tricky, I stayed committed to figuring it out. I was breaking the problem down and testing step-by-step in Visual Studio's debugger until everything worked properly. Along the way, I leaned on C++ documentation (such as cppreference.com or cplusplus.com), zyBooks, and course resources, all of which I am adding to my support network going forward.

## Transferable Skills
This project strengthened my skills in object-oriented design, file input/output, using standard library data structures ('std::map'), and debugging in the IDE program (Visual Studios). These fundamentals transfer directly to future computer science coursework and software development projects in C++ and other languages.

## Maintainability, Readability, and Adaptability
To keep the code maintainable and easy for other developers to read, I used descriptive variable and function names, consistent indentation, and clear inline comments explaining key logic. Breaking the program into focused functions also makes it adaptable. New menu options or data formats can be added without rewriting the entire codebase.
