# Self-assessment (no pressure, nothing is graded)

Answer honestly. "I don't know" is a perfectly useful answer. Paste your answers to Claude, and
the next modules will be tuned to them: we skip what you already know and slow down where you need it.

**Don't run the code.** Just predict.

### A. Basics
1. What does this print, and why?
   ```cpp
   int a = 7, b = 2;
   double r = a / b;
   std::cout << r;
   ```
2. What's the difference between `void f(int x)`, `void f(int& x)` and `void f(const int& x)`?
   When would you use each one?
3. What's wrong here?
   ```cpp
   int* make() { int x = 42; return &x; }
   ```

### B. OOP
4. What's the difference between a `struct` and a `class` in C++?
5. What does `virtual` do? What goes wrong in this code?
   ```cpp
   struct Base { ~Base() {} };
   struct Derived : Base { std::vector<int> big; };
   Base* p = new Derived;
   delete p;
   ```
6. What's a constructor initializer list, and why use it instead of assigning in the constructor body?
7. When does a class need you to write a copy constructor yourself?

### C. Memory
8. What's the difference between the stack and the heap?
9. What happens if you call `new` and never call `delete`? What if you call `delete` twice?
10. Have you used `std::unique_ptr` or `std::shared_ptr`? (yes / heard of them / no)

### D. Library and modern features (yes / heard of / no for each)
11. `std::vector`, `std::map`, `std::string`
12. `auto`, range-based `for`, lambdas
13. `std::sort` with a custom comparison
14. Templates (writing your own)
15. `std::thread`, `std::mutex`

### E. Practical
16. Have you ever split a program into several `.cpp`/`.h` files yourself?
17. Have you used git (commit, push, branches)?
18. Have you used a debugger (breakpoints, stepping)?
19. Largest program you've written: roughly how many lines, and what did it do?
20. Do you know any other language well (Python, Java, C#, JavaScript…)?
