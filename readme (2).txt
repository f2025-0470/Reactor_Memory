=========================================
  Game Name : Reactor Memory
  Course    : Object Oriented Programming (CSC-213)
  Instructor: Huda Sarfraz
  Student   : Syeda Misha Fatima Kazmi
  Roll No   : F2025-0470
=========================================

PURPOSE OF FILE
---------------
main.cpp
  Contains the complete Reactor Memory game in a single file.
  The ISS Omega reactor is overheating! Watch the sequence
  of reactor codes flash on screen then repeat them in exact
  order. Each round adds one more code. Survive 10 rounds
  to save the station!

  The file contains the following classes:

  Game (Base Class)
    - Abstract base class provided by the instructor
    - Contains pure virtual function play()
    - All game classes must inherit from this

  ReactorCore (Composition Class)
    - Tracks reactor temperature from 0 to 100
    - Heats up when player enters wrong code
    - Cools down when player enters correct code
    - Displays ASCII temperature bar e.g. [####......] 40%
    - Status changes: STABLE / WARNING / CRITICAL / MELTDOWN

  SequenceBuffer (Composition Class)
    - Stores and manages the growing sequence of reactor codes
    - Holds 5 reactor codes: ALPHA DELTA GAMMA BETA SIGMA
    - Adds one new random code every round
    - Checks player input against stored sequence
    - Displays the sequence and available choices

  ReactorMemory (Derived Class)
    - Inherits from Game base class
    - Overrides play() function (Polymorphism)
    - Contains ReactorCore and SequenceBuffer (Composition)
    - Features sarcastic AI companion comments
    - Saves best round reached to reactor_scores.txt (File Handling)

HOW TO COMPILE
--------------
  g++ main.cpp -o ReactorMemory

HOW TO RUN
----------
  Windows : ReactorMemory.exe
  Linux   : ./ReactorMemory

HOW TO PLAY
-----------
  - Watch the reactor codes flash on screen carefully
  - Press ENTER when you are ready to enter the sequence
  - Type the number matching each code in exact order
  - Correct code = reactor cools down
  - Wrong code   = reactor heats up + round ends
  - 3 wrong per round allowed before round fails
  - Reactor hits 100% = MELTDOWN Game Over
  - Survive 10 rounds = YOU WIN!

  Available Codes:
  [1] ALPHA  [2] DELTA  [3] GAMMA  [4] BETA  [5] SIGMA

OOP CONCEPTS DEMONSTRATED
--------------------------
  Concept          Where Used
  -------          ----------
  Inheritance    : ReactorMemory derives from Game base class
  Polymorphism   : play() is called via Game* pointer in main()
  Composition    : ReactorCore + SequenceBuffer inside ReactorMemory
  Encapsulation  : All private data with public interface only
  Abstraction    : Pure virtual play() in Game hides complexity
  File Handling  : Best round saved to reactor_scores.txt

CLO COVERAGE
------------
  CLO1 : Demonstrates understanding of OOP benefits through
         clean separation of reactor and sequence logic
  CLO2 : Designed OOP solution with multiple interacting objects
         (Game, ReactorCore, SequenceBuffer, ReactorMemory)
  CLO3 : Implemented, tested and debugged in C++ with proper
         use of inheritance, polymorphism and file handling

AI DISCLOSURE
-------------
  Game concept and class structure designed with assistance
  from Claude AI (claude.ai). All code was reviewed,
  understood and can be defended by the student.

=========================================