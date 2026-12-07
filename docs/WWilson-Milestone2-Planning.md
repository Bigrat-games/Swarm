> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   Swarm
  
**What does your program currently do? (1–3 sentences)**   
→ My project currently has a home base where you can manage your troops including training, upgrading, trading, and proliferating. It can also generate the dungeons, although nothing is in them yet!

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   The shop, the upgrades, the training, the map generation, and the proliforating.
  
**What is NOT working or incomplete?**   
→   The dungeons do not have anything in them yet.
  
**What feels confusing or messy in your code?**   
→ My destructors have been giving me read access violations so I have sprinkled elements of destructors in other parts of my code as they are needed.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Proper destructors.
  
**What does this feature do?**   
→   Clean up the dynamic memory
  
**Why is this feature important?**   
→   Deletes the garbage memory and prevents it from bloating the code.
  
---
### Feature 2  
**Name:**   
→   Add enemies 
  
**What does this feature do?**   
→   Adds enemies and related loot to the dungeon rooms.
  
**Why is this feature important?**   
→   We need something for the rat army to fight in order to provide drops to loot and gold to earn.
  
---
  
### Feature 3 (optional)  
**Name:**   
→   
  
**What does this feature do?**   
→   
  
**Why is this feature important?**   
→   
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   No
  
**Will you modify any existing classes? How?**   
→  The dungeon class will need many new functions added to provide map navigation, enemy generation, and loot drops. 
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   The dungeon class already comes with a room struct that contains the loot enemies will drop and a vector to contain the enemies and compartmentalize them to each room.
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   Home base opens. 
2. User chooses →   Entering the dungeon, shopping, training, or making more rats.
3. Program responds → Opens menus to provide the shopping, training, and proliforation.   
4. Loop/next step → This continues until user saves and exits.   
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→   Home base menus are all working and intuitive. The real challenge will be making the combat system and dungeon navigation.
  
- Better error handling:   
→   My inputcheck function for the home base still crashes after the user enters characters rather than numbers multiple times. Needs to be debugged.
  
- Improved menu/navigation:   
→   Home base menus are already implemented and debugged. Need to do the dungeon menus next.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   Making all of the enemies for the rats to fight. Will need to update the loot table as well as the dungeon class.
  
**What is your plan if you get stuck?**   
→   Using booleans to check if each part of the program is working as it compiles has made many functions much easier to deal with and i plan to continue this strategy.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   Making proper destructors
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→   If I cannot debug it myself then I will have to pop in to office hours.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [ ]   Generate enemies
- [ ]   Generate bosses in the boss rooms
- [ ]   Dungeon navigation
- [ ]   Combat
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [ ] Do I know what I’m building this week?   
- [ ] Do I know where to start?   
- [ ] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.