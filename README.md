# ANIMAL-SHELTER-FEEDING-AND-MEDICATION-LOG

Files:
- Garv_CAP455_CA2_Animal_Shelter.cpp : C++ source code
- data/records.dat                  : created automatically by the program

IMPORTANT:
1. Place the source file in a project folder.
2. Create a folder named data in the same working directory from which you run the executable.
3. Compile: g++ Garv_CAP455_CA2_Animal_Shelter.cpp -o animal_shelter
4. Run from that working directory: ./animal_shelter (Windows: animal_shelter.exe)
5. The program stores records in data/records.dat relative to the current working directory.

Menu:
1 Add Animal Record
2 Display All Records
3 Search by ID (seekg)
4 Update Feeding/Medication (seekp)
5 Show Total Records
6 Exit

The binary file is compiler/build-layout dependent. Keep the same class definition and compatible build when
reading records previously written by the program. Do not edit records.dat manually.

Before submission:
- Compile and run the program.
- Capture genuine screenshots for add, duplicate rejection, display, search, update and restart.
- Verify file size as number of records multiplied by sizeof(Animal) for the compiled program.
- Confirm student name, registration number and faculty details in the report.
