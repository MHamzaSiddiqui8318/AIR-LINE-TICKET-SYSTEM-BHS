# BHS Airline Ticket Booking System

## 1. Project Overview

The BHS Airline Ticket Booking System is a professional console-based application designed to manage airline seat bookings efficiently. The system allows users to:

- Book seats in different categories (Upper Class / Lower Class)
- Cancel booked seats
- View available seats and booked seats
- Maintain a waiting queue for unavailable seats
- Track payments and unpaid tickets
- Handle plane departure and reset the system for new bookings

This project demonstrates the practical use of Data Structures and Object-Oriented Programming concepts in C++.

---

## 2. Data Structures Used and Justifications

The system uses a combination of linked lists, stacks, queues, binary search trees, AVL trees, and heaps to manage seat booking and payment efficiently.

### 2.1 Linked Lists
- Classes: `SeatNode`, `LinkedListStack`, `LinkedListQueue`
- Use Cases:
  - Maintaining available seats (`availableUpper` and `availableLower`)
  - Maintaining booked seats (`bookedSeats`)
  - Implementing stack and queue manually without STL
- Justification:
  - Linked lists allow dynamic memory allocation and flexible insertion/removal of seats without shifting elements, which is ideal for real-time seat bookings and cancellations.

### 2.2 Stack
- Types:
  - `LinkedListStack` (custom)
  - `stack` from STL (`paymentStackSTL`, `cancellationStackSTL`)
- Use Cases:
  - Tracking payment history
  - Tracking cancelled seats
- Justification:
  - Stack ensures Last-In-First-Out (LIFO) order, which is suitable for recent payments or cancellations, enabling quick access to the most recent transaction.

### 2.3 Queue
- Types:
  - `LinkedListQueue` (custom)
  - `queue` from STL (`waitingQueueSTL`)
- Use Cases:
  - Managing waiting passengers when requested seats are unavailable
- Justification:
  - Queue ensures First-In-First-Out (FIFO) order, which fairly assigns seats to passengers in the order they requested, mimicking real-world waiting lists.

### 2.4 Binary Search Tree (BST)
- Class: `BSTNode`
- Use Cases:
  - Organizing booked seats for quick search
- Justification:
  - BST allows efficient seat lookup with average O(log n) search time, useful for checking seat availability or cancellations quickly.

### 2.5 AVL Tree
- Class: `AVLNode`
- Use Cases:
  - Storing booked seats in a balanced manner
- Justification:
  - AVL tree ensures balanced search operations, maintaining optimal lookup, insertion, and deletion time (O(log n)), which is critical when bookings are frequent.

### 2.6 Max Heap
- Type: `vector<int>` with heapify operations
- Use Cases:
  - Tracking priority seats (Upper Class)
- Justification:
  - Max heap allows efficient retrieval of the highest-priority seat, ensuring premium seats are assigned correctly and dynamically updated after cancellations.

### 2.7 STL Containers
- Containers: `stack`, `queue`, `vector`
- Use Cases:
  - Simplifying the implementation of standard operations
- Justification:
  - STL containers reduce development time and ensure correctness for common operations like push/pop and enqueue/dequeue.

---

## 3. Module Responsibilities (Team Contribution)

| Member | Contribution |
|--------|--------------|
| Saifur Rahman | Implemented the linked-list stack and queue classes manually to demonstrate non-STL data structures. Managed waiting queue functionality and seat assignment for waiting passengers. |
| Mohammed Hamza Siddiqui | Developed `SeatNode` linked lists, including booking and cancellation logic. Implemented seat availability checks, seat display functions, and seat categorization (Upper/Lower). |
| Mohammed Bilal Uddin | Implemented BST, AVL, and Max Heap functionalities for booked seats and priority seat tracking. Integrated payment stack management using STL and linked list stack. |

---

## 4. Conclusion

The BHS Airline Ticket Booking System effectively showcases:

- Dynamic seat management with linked lists
- Efficient transaction handling using stacks and queues
- Optimized seat search with BST and AVL trees
- Priority seat management using max heaps

By combining custom data structures and STL containers, the project demonstrates the importance of choosing the right data structure for the right task. Each team member contributed to different aspects of the system, ensuring modularity and clarity.

---
