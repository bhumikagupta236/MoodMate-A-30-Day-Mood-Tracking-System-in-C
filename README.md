MoodMate – 30-Day Mood Tracking System

MoodMate is a C-based console application that allows users to track their daily mood over a 30-day period.
It uses stack data structures for mood entry management, includes a user login system, and enforces a 24-hour entry rule to maintain authenticity.

📋 Features

🔐 User Login System
Each user must log in before using the tracker. Credentials are verified to ensure secure access.

🗓️ 30-Day Mood Tracking
Users can log their mood once per day for up to 30 days.

⏰ 24-Hour Entry Restriction
Prevents multiple entries within the same 24-hour period.

📚 Stack-Based Mood Logging
Utilizes stack operations (push, pop) to manage daily mood entries efficiently.

💬 Mood Suggestions
Offers helpful or uplifting suggestions based on mood entries.

🧾 Day-wise Display
Displays a numbered calendar showing which days have entries.

💾 File Handling (Optional)
Mood entries can be stored and loaded from a file to preserve data between sessions.

⚙️ Technologies Used

Language: C

Core Concepts:

Stack (LIFO) operations

File handling

Structures

Conditional logic and loops

Time-based entry validation

🧩 Project Structure
MoodMate/
│
├── moodmate.c           # Main source code
├── moodmate.h           # Header file (if modularized)
├── moods.txt            # Optional data file for storing mood logs
└── README.md            # Project documentation

🚀 How to Run

Clone the repository

git clone https://github.com/<your-username>/MoodMate.git
cd MoodMate


Compile the program

gcc moodmate.c -o moodmate


Run the executable

./moodmate

🧱 Data Structure Overview
Operation	Function	Description
push()	Adds a new mood entry	Ensures no duplicate entry for the same day
pop()	Removes the latest entry	Allows undoing the last logged mood
display()	Shows all moods logged so far	Visualizes daily progress
suggestMood()	Gives feedback or suggestion	Based on user’s current mood
💡 Example Interaction
Welcome to MoodMate!
Enter username: bhumika
Enter password: ******
Login successful.

Day 1: How are you feeling today?
> Happy
Mood logged successfully!

Would you like a mood suggestion? (y/n): y
✨ Keep spreading positivity today, Bhumika! ✨

You can log your next entry after 24 hours.

🧭 Future Enhancements

Add graphical interface (using C graphics or Python GUI integration)

Export mood data to CSV or JSON

Display mood trends with ASCII charts

Introduce multiple user profiles

Integrate reminder system
