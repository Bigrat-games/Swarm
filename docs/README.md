# Docs.

This folder is for miscellaneous documentation. 

It's common for repositories to contain documentation provided by the developers or team working on projects together.   

In this class you may be asked to work on documentation that can be stored in this folder. 



So far this week I have been pulling 12 hour shifts so I have not had much time. Despite that, I got my github set up and few issues noted. The first thing I am going to work on is the initial classes which will be the dungeon, the rats, and the enemies. The rats are going to be the player's army which will go into the dungeon and fight the various monsters that I am going to program most likely in week 2 or maybe later this week. This week, as well as the rest of the course, I will be focusing on my time management, as this is something I struggled with the first time around in this class. So far, I have found github and the project board to be a very helpful tool in organizing my work. However, I have multiple repositories so getting issues to appear in the proper repository project is rather annoying.


So far this week I have the classes built and the dungeon generation complete but not debugged. The dungeon generation was challenging because I had to make sure the rooms did not generate outside of the dungeon which is a 7x7 grid made out of a vector of size 49. The next thing I am going to be working on is the display dungeon function which will be essential to both debugging the generate function as well as the game itself. Over this last week, I have been practicing my use of pointers. I gave iterators a shot with my vector in the generate dungeon class but that vector already is a vector of pointers so creating pointers of pointers just seemed to complicate things especially when it comes time to make the destructors. As long as I can get the generate dungeon function debugged either sunday or monday i should be good to start generating the rat armies and the enemies.



This week I completed and debugged the dungeon generation. The dungeons now generate a starting room in a random location and randomly select an adjacent room to start the generation. From that point, the dungeon does a loop to pick adjacent rooms from already generated rooms to flush out the dungeon. I got the display dungeon function to show the rooms and everything seems to be working on that front! However, I am running into some access violations in the destructor for the dungeon class that I can't seem to figure out. Something to worry about in week 4. This week, I want to add the menus in both the homebase class as well as the dungeons to navigate the game. I will start by adding a helper function to automatically check for improper inputs in the menus. Then I will add the functions needed to actually navigate the dungeons and the home base.


This week I got the menu for the homebase class done along with a helper function to verify inputs. So far the helper function only works a single time for non integer characters before causing a crash so it needs some work. Dungeon generation is done however, so all there is to do is to add the base management functions and the enemies to the dungeon. The enemies will be varied so coding all of them will take some time but week 3 is looking pretty straightforward!


This week I started to code the main gameplay loop after getting the menus coded and functioning. Right now, the player can enter the dungeon with an army of rats that they assemble in the enter dungeon function. The player can also navigate the dungeon, and even enter the next floor upon reaching the boss room. There are 4 classes of rats in my game, with 2 usable moves in combat each of which I have coded 5 .My inputCheck function needs a little work, as it still crashes when a player enters characters rather than integers multiple times. My focus this week is adding enemies to the dungeon so the combat function can actually do its work, along with finishing the remaining combat moves. Overall, the core gameplay loop needs a lot of work, but the skeleton of a game is there. My level up goal this week is to properly implement the transferring of pointers from one vector to another without causing massive memory leaks.


I pulled an all nighter since wednesday and got a lot done! My combat function still needs some debugging but i got the enemies to spawn and the loot to spawn as well. The core gameplay, the combat, is throwing an error due to (i think) corrupted memory being read. During my other functions, I clear the vectors containing the enemy pointers and get them ready to have things added to them. The game works so far up until the party encounters a room with enemies in it. This is what is causing me to think that it is the combat function. Debugging combat will be my main focus tomorrow and I plan on spending most of the day on that. The features are all there with the exception of the return to homebase function, counting the loot and adding it to the homebase, and the combat function being bugged. Doing all of that plus the save functionality will be what I will be focusing on in week 4.


