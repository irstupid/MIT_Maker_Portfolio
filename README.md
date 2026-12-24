# MIT Maker Portfolio

Hi MIT reviewer! I Wasent exactly sure how i should compile all of my programming stuff into a thing to put in my portfolio, but eventually i decided on putting a few of my favorite projects into a repository and giving you that, so here we are. i hope that's what i was supposed to do (or at least not what i was supposed to not do). it also felt wrong not to include a little explanation of what each thing is, so i did that here.

## What Is In This Repository

There are 9 projects in this repository, each which has its own folder that has its source code, and a BUILDS folder that contains folders with executables for each project. three of the projects (julia, labyrinth, and smallFarm) were programed in C, and the other 5 were programed in java using the processing framework. the executables for the three C projects are linux executables and the other five are windows executables that require a java runtime 17+. sorry if thats super inconvenient!

## julia

julia is a little project i built to render julia sets. the original reason i made this to make a background for a portrait of Ada Lovelace i was painting, but then i got curious and just kept messing with it. running the program generates a out.bmp with the julia set (this file is also in the build in case you cant run the program). the source code also contains a bunch of parameters that i found interesting, so if you want you can plug them in and compile it using gcc julia.c -o main -lm. as an additional note this projects uses stpdbmp, a custom bitmap manipulation library i wrote and keep on my system. i included a copy so you can actually compile this program.

## labyrinth

labyrinth is a little project that i made to play around with motion planning, specifically RRT. its like a screen saver that generates a maze of boxes and then solves it using RRT. if you dont know. motion planning is a robotics problem where you have to get a robot (in this case our valiant @ symbol) to the goal (X) without hitting any of the walls. Rapidly exploring Random Trees (RRT) is an approach to that problem that generates and expanding tree by sampling the space at random points. its one of my favorite algorithms, so i made this program to play around with it more. the paths that it generate are very unoptimal (there is no post processing and in this specific situation a discrete algorithm like A* would have worked much better), but i think its very fun to just sit and watch. i would defiantly recommend running the binary with the -path flag so you can see the full path the robot is going to take. if you want to compile this, it is unity build and you need ncurses, the command is gcc labyrinth.c -o main -lm -lncurses. as an additional note this projects uses stpdmem, a custom memory allocation library i wrote and keep on my system. i included a copy so you can actually compile this program.

## smallFarm

smallFarm is a tiny little terminal farming game. i originally made it for a Hackclub thing (Terra) but then i dropped out of that and continued developing smallFarm, so it has become a stand alone thing. i HIGHLY recommend reading the manual before playing because that is the only form of tutorial (side note all of the tutorials in the games im presenting here are text walls. i promise i can make an actually good tutorial i just dident do it with any of these projects. sorry!). you can check out my save file in the source code folder if you want (theBig). if you want to compile this, it is unity build and you need ncurses, the command is gcc smallFarm.c -o main -lm -lncurses. as an additional note this projects uses stpdmem, a custom memory allocation library i wrote and keep on my system. i included a copy so you can actually compile this program.

## happy_purgitory_v1

seizure warning! happy_purgitory_v1 is a weird project. i made it durring FTC season when i was feeling super stressed out and conflicted about programming. I made this project to kinda blow off steam, as a way of reminding myself that i like programming and that programming is fun. because of that this project holds a very special place in my heart, and i find myself coming back to it whenever i need a reminder of why im doing all of this. Also, there is no happy_purgitory_v2. I have no idea why I named it that. Also Also, this is the oldest project here! this project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## sillyLittleGuy

sillyLittleGuy is a similar project to happy purgitory, as in writing it was super therapeutic to me. i wrote this around AP exam season last year when i had the quadruple threat of AP US History, AP Government, AP Lang, and AP Seminar (only AP Seminar was a class i actually enjoyed). i was feeling super down and like i dident have any time in my life for doing the things i actually wanted to do. i was wallowing about this one night trying to sleep, and then my brain decided "you know what lets just program something" so i stayed up 5 hours programming this. if you couldent tell the silly little guy is a squirmle. this project was written using the processing graphics framework, so if you want to mess with it you will have to download that.
