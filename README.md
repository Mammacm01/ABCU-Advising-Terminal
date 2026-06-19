ABCU Academic Advising Terminal
What this project does
This project is a command-line utility built in C++ to help academic advisors manage and browse university course details. The application allows an advisor to read a comma-delimited text file containing course numbers, names, and prerequisites, load that data into memory, and then instantly print a sorted list of classes or look up specific course details during an advising session.
The Data Structure Choice
I chose a Binary Search Tree (BST) to handle the course storage for this project. Since the requirements specifically called for displaying the full catalog in alphabetical order, a BST is ideal. Running an in-order traversal over the tree allows the program to print the courses from A to Z naturally without needing a separate sorting function or extra processing time.
Each node in the tree stores a custom structure that groups the course ID, its official title, and a vector of its prerequisite course strings together. To keep the runtime overhead small and protect memory, the database insertion utilizes a simple loop that checks left and right pointers to traverse the tree rather than nesting recursive calls.
How the Code Works
The program is split into a user menu and a file validation pipeline:
•	The Interface: Advisors interact with a clear number menu (options 1, 2, 3, and 9) to run files, display data, or close the tool. When searching for a course, the input automatically converts lowercase characters to uppercase to prevent search failures from typos.
•	Input Validation: When reading the text file, the code uses a multi-stage parser. It splits lines by commas, strips out trailing whitespace, and verifies that each entry contains at least a course code and title.
•	Dependency Checking: Before adding anything to the final tree, the program loops through the catalog list to ensure any listed prerequisite actually has a matching class declaration in the file. If an unknown prerequisite is found, the system alerts the user instead of letting corrupt data enter the program.
Future Improvements
Right now, the BST doesn't use self-balancing algorithms. If the input file happened to be fed into the program in a perfectly pre-sorted alphabetical list, the tree would grow straight down a single line, causing search speeds to drop to a linear timeline. If I were to build on this program further, I would implement node rotations to turn this into an AVL tree, guaranteeing efficient search speeds no matter how the input document is arranged.

