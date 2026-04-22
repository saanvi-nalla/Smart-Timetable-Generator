# Smart Dynamic Timetable Generator
## Project description
A C-based smart timetable generator that dynamically schedules study sessions based on class timings, subject priorities, and user-defined constraints. The system supports persistent storage and generates both console and HTML-based visual outputs.

## Features
- Dynamic TimeTable Generation
- Priority-based study allocation
- Persistent storage of slots and classes using files (slots.txt,classes.txt)
- Automatic merging of consecutive time slots
- HTML timetable generation with colour coding (gives one colour to each subject lighter shade for study slot and darker for class slot)
- Console based output is also generated (To allow modifications before creating the table,if any)
- User friendly menu-driven interface

## How It Works

- The user begins by defining custom time slots (e.g., 50-minute intervals), assigning each slot a name along with its start and end time.

- Next, the user provides the class schedule by entering:
  - Number of subjects  
  - How many times each subject occurs per week  
  - The specific days and slots for each class  

- If the user is running the program for the first time, this data is stored in slots.txt and classes.txt. Otherwise, the system automatically loads the existing data from these files.

- The user also has the flexibility to add new slots or modify class schedules at any time.

- After setting up the class schedule, the system generates a study plan by taking:
  - Number of subjects  
  - Subject names  
  - Their priorities  
  - Required number of study slots  

- The program then allocates study slots dynamically. It distributes time as evenly as possible across subjects to ensure a fair and balanced schedule for the entire week.

- The generated timetable can be viewed directly in the console for quick inspection.

- If any changes are needed, the user can manually modify slots using the menu options provided.

- Once satisfied, the user can generate a fully formatted HTML timetable, which visually represents the weekly schedule with proper structure and styling.

## Project Structure
- main.c -> Menu system 
- timetable.c → Slot management and table initialization
- classes.c → Class input and storage
- functions.c → Utility functions and file handling
- generate_html.c → HTML timetable generation
- timetable.h → Structure definitions and function declarations

## How to run 
1. Compile the project:
 gcc *.c -o timetable
2. Run the executable:
./timetable
3. Open the generated HTML file:
Run the following command in the terminal
explorer.exe timetable.html

## Author 
N.Saanvi

