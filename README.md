# Dynamic Food Web Analysis 

This project implements a **dynamic food web system** in C using fully manual dynamic memory management.  
Users can build a food web, add relationships, remove species (extinction), and run multiple structural analyses.

---

## 🌱 Features

### ✔ Build the food web
- Users create organisms (names stored in struct array)
- Array grows dynamically without using realloc()

### ✔ Add predator–prey relationships
- Each organism stores a dynamic `prey[]` array
- Memory extended manually with new malloc calls

### ✔ Species extinction
- Remove organism from array
- Shift elements and update all prey lists
- Adjust indices for every affected organism

### ✔ Food Web Analysis
Program identifies:
- Apex predators  
- Producers  
- Most flexible eaters  
- Tastiest prey species  
- Food web height  
- Vore types (producer / herbivore / omnivore / carnivore)

---

## 🧩 Data Structures

### Organism Struct
```c
typedef struct Org_struct {
    char name[20];
    int* prey;
    int numPrey;
} Org;


---

## 🎬 Demo Video (with audio explanation)

👉 Video link: https://drive.google.com/file/d/1dVKOEBDnhnEWabTXh4OKTQ92e8CRoR7Q/view?usp=drive_link

This short demo shows:
- How to compile the project using gcc  
- How to run the program with input files  
- Example outputs for food web analysis  
- Explanation of dynamic memory and food web logic  
