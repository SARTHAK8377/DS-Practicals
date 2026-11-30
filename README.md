# Data Structures Practicals (DSC 07)

C++ solutions to the practical list of **Data Structures (DSC 07)**, B.Sc. (H) Computer Science, Semester III, University of Delhi (NEP UGCF 2022).

Click a question to open its program.

## Index

| Q. No. | Question |
|:---:|---|
| 1 | [Write a program to implement singly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the singly linked list (ii) Insert an element x at ith position in the singly linked list (iii) Remove an element from the beginning of the singly linked list (iv) Remove an element from ith position in the singly linked list (v) Search for an element x in the singly linked list and return its pointer](Q1_Singly_Linked_List.cpp) |
| 2 | [Write a program to implement doubly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the doubly linked list (ii) Insert an element x at the end of the doubly linked list (iii) Remove an element from the beginning of the doubly linked list (iv) Remove an element from the end of the doubly linked list](Q2_Doubly_Linked_List.cpp) |
| 3 | [Write a program to implement circular linked list as an ADT which supports the following operations: (i) Insert an element x in the list (ii) Remove an element from the list (iii) Search for an element x in the list and return its pointer](Q3_Circular_Linked_List.cpp) |
| 4 | [Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.](Q4_Stack_Expression_Evaluation.cpp) |
| 5 | [Implement Queue as an ADT.](Q5_Queue.cpp) |
| 6 | [Write a program to implement Binary Search Tree as an ADT which supports the following operations: (i) Insert an element x (ii) Delete an element x (iii) Search for an element x in the BST (iv) Display the elements of the BST in preorder, inorder, and postorder traversal](Q6_Binary_Search_Tree.cpp) |
| 7 | [Write a program to implement insert and search operation in AVL trees.](Q7_AVL_Tree.cpp) |

## How to run

Each program is a single menu-driven file. Compile and run it with g++:

```bash
g++ Q1_Singly_Linked_List.cpp -o q1
./q1
```

For Q4, type expressions with spaces between tokens, for example `6 2 3 + - 3 8 2 / + *` (postfix, result 7) or `- * 2 3 / 8 4` (prefix, result 4).
