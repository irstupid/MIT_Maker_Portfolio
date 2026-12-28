# MIT Maker Portfolio

Hi MIT reviewer! I wasn't exactly sure how I should compile all of my programming stuff into a thing to put in my portfolio, but eventually I decided on putting a few of my favorite projects into a repository and giving you that, so here we are. I hope that's what i was supposed to do (or at least not what i was supposed to not do). It also felt wrong not to include a little explanation of what each thing is, so I did that here. all art and music is also made by me.

## What Is In This Repository

There are 9 projects in this repository, each which has its own folder that has its source code, and a BUILDS folder that contains folders with executables for each project. three of the projects (julia, labyrinth, and smallFarm) were programmed in C, and the other 5 were programmed in java using the processing framework. The executables for the three C projects are dynamically linked x86_64 glibc linux executables and the other five are windows executables that require a java runtime 17+. Sorry if that's super inconvenient!

## julia

julia is a little project I built to render julia sets. The original reason I made this was to make a background for a portrait of Ada Lovelace I was painting, but then I got curious and just kept messing with it. running the program generates an out.bmp with the julia set (this file is also in the build in case you can't run the program). The source code also contains a bunch of parameters that I found interesting, so if you want you can plug them in and compile it using gcc julia.c -o main -lm. as an additional note this project uses stpdbmp, a custom bitmap manipulation library i wrote and keep on my system. I included a copy so you can actually compile this program, it shouldn't cause any issues.

## labyrinth

labyrinth is a little project that i made to play around with motion planning, specifically RRT. It's like a screen saver that generates a maze of boxes and then solves it using RRT. if you dont know. motion planning is a robotics problem where you have to get a robot (in this case our valiant @ symbol) to the goal (X) without hitting any of the walls. Rapidly exploring Random Trees (RRT) is an approach to that problem that generates an expanding tree by sampling the space at random points. It's one of my favorite algorithms, so I made this program to play around with it more. the paths that it generate are very unoptimal (there is no post processing and in this specific situation a discrete algorithm like A* would have worked much better), but i think its very fun to just sit and watch. I would definitely recommend running the binary with the -path flag so you can see the full path the robot is going to take. If you want to compile this, it’s a unity build and you need ncurses, the command is gcc labyrinth.c -o main -lm -lncurses. as an additional note this project uses stpdmem, a custom memory allocation library i wrote and keep on my system. I included a copy so you can actually compile this program, it shouldn't cause any issues.

## smallFarm

smallFarm is a tiny little terminal farming game. i originally made it for a Hackclub thing (Terra) but then i dropped out of that and continued developing smallFarm, so it has become a stand alone thing. i HIGHLY recommend reading the manual before playing because that is the only form of tutorial (side note all of the tutorials in the games im presenting here are text walls. I promise I can make an actually good tutorial, I just didn't do it with any of these projects. sorry!). you can check out my save file in the source code folder if you want (theBig). If you want to compile this, it’s a unity build and you need ncurses, the command is gcc smallFarm.c -o main -lm -lncurses. as an additional note this project uses stpdmem, a custom memory allocation library i wrote and keep on my system. I included a copy so you can actually compile this program, it shouldn't cause any issues.

## happy_purgitory_v1

seizure warning! happy_purgitory_v1 is a weird project. I made it durring FTC season when I was feeling super stressed out and conflicted about programming. I made this project to kinda blow off steam, as a way of reminding myself that I like programming and that programming is fun. Because of that this project holds a very special place in my heart, and I find myself coming back to it whenever I need a reminder of why I'm doing all of this. Also, there is no happy_purgitory_v2. I have no idea why I named it that. Also Also, this is the oldest project here! This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## sillyLittleGuy

sillyLittleGuy is a similar project to happy purgatory, as in writing it was super therapeutic to me. I wrote this around AP exam season last year when I had the quadruple threat of AP US History, AP Government, AP Lang, and AP Seminar (only AP Seminar was a class I actually enjoyed). I was feeling super down and like I didn't have any time in my life for doing the things I actually wanted to do. I was wallowing about this one night trying to sleep, and then my brain decided "you know what lets just program something" so i stayed up 5 hours programming this. if you couldn't tell the silly little guy is a squirmle. This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## particle_soup

particle_soup is a particle life simulation. i initially wrote it for genuary 2024, when the theme was "particles. lots of them.". it is a particle life simulation, a very simple simulation that's basically just a bunch of particles that randomly attract/repel each other. But despite its simplicity it leads to super cool emergent behavior. you can press the space key to randomize the rules and shake up the particles. I could stare at this one for hours (I actually got distracted by it several times while compiling this repository). I am learning how Vulkan works so I can re-make this as a compute shader and simulate way more particles, but right now I have 500 lines of C and only a magenta background to show for my efforts. This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## silly_putty

silly_putty is a metaballs and physics simulation. I called it silly putty because it is bouncy and squishy, just like silly putty! If you dont know, metaballs are balls defined by a distance function and you can render them by adding up the distance functions and taking a slice, making them get pulled around and merged with each other. This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## pew_pew_zap_zap

pew_pew_zap_zap (also known as strange place) is a video game I programmed for my school's arcade. It initially started as a project for my computer science class that spiraled out of control. because it was built for an arcade cabinet it is a little awkward to play with a keyboard. Here are all the mappings:

<img width="365" height="244" alt="ArcadeButtonLayout" src="https://github.com/user-attachments/assets/94bca9b8-2f2c-46e5-9e45-349de159080f" />

you can aim back and forth with a/d and shoot different stuff with 1-4. I have also included some of my own scores if you want to try and beat them! (because of my shoddy programming the game is actually way easier with a bigger screen which isn't an issue when it's just an arcade cabinet but becomes one when you try to distribute it like this. sorry!) This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

## Built_to_scale

Built_to_scale (also known as block garden) is a video game I programmed for my school's arcade. I initially programmed it for the GMTK game jam, where the theme was "built to scale". I never ended up submitting it to the actual jam, but my computer science teacher saw me working on it and asked me to port it to the arcade. because it was built for an arcade cabinet it is a little awkward to play with a keyboard. Here are all the mappings:

<img width="365" height="244" alt="ArcadeButtonLayout" src="https://github.com/user-attachments/assets/94bca9b8-2f2c-46e5-9e45-349de159080f" />

The tutorial is bad but included. This project was written using the processing graphics framework, so if you want to mess with it you will have to download that.

##

ok thats it. Thanks so much! I hope you had fun looking at my portfolio, I sure had fun putting it together!
