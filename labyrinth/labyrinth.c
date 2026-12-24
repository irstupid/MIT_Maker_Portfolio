#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>

#include <ncurses.h>

#include "stpdmem.h"

//i am relying on compilers to optimize this
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

#define divup(a, b) ((a + b - 1) / b)

#define sq(x) ((x) * (x))

#define WIDTH (COLS)
#define HEIGHT (LINES * 2)

typedef struct {
	int x;
	int y;
	int w;
	int h;
} Box;

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
	int width;
	int height;
	double density;
	Box robot;
	int wallCount;
	Box* walls;
	Point start;
	Point end;
} Labyrinth;

typedef struct {
	int size;
	Point* nodes;
} Path;

bool colliding(Box a, Box b) { //returns true when colliding
	return !(a.x + a.w < b.x ||
	         b.x + b.w < a.x ||
	         a.y + a.h < b.y ||
	         b.y + b.h < a.y);
} 

bool sampleHit(Labyrinth* labyrinth, Point p) { //returns true when colliding
	Box point = (Box){p.x, p.y, labyrinth->robot.w, labyrinth->robot.h};
	for(int i = 0; i < labyrinth->wallCount; i++) {
		if(colliding(point, labyrinth->walls[i])) {
			return true;
		}
	}
	return false;
}

bool checkLine(Labyrinth* labyrinth, Point s, Point e) { //returns true when colliding
	int dx = abs(e.x - s.x); //distances
	int dy = abs(e.y - s.y);
	int sx = (e.x > s.x ? 1 : -1); //signs
	int sy = (e.y > s.y ? 1 : -1);
	int error = dx - dy;
	int x = s.x;
	int y = s.y;
	while(true) {
		if(sampleHit(labyrinth, (Point){x, y})) {
			return true;
		}
		if(x == e.x && y == e.y) {
			return false;
		}
		int e2 = error * 2;
		if(e2 > -dy) {
			error -= dy;
			x += sx;
		}
		if(e2 < dx) {
			error += dx;
			y += sy;
		}
	}
}

Path* allocatePath(int size, Point* points) {
	Path* path = smock(sizeof(Path) + sizeof(Point) * size);
	path->size = size;
	path->nodes = (Point*)(path + 1);
	memcpy(path->nodes, points, size * sizeof(Point));
	return path;
}

Labyrinth* allocateLabyrinth(int width, int height, double density) { //density in boxes per unit
	Labyrinth* labyrinth = smock(sizeof(Labyrinth) + sizeof(Box) * (int)floor((double)width * (double)height * density));
	labyrinth->width = width;
	labyrinth->height = height;
	labyrinth->density = density;
	labyrinth->walls = (Box*)(labyrinth + 1);
	return labyrinth;
}

void generateLabyrinth(Labyrinth* labyrinth, int startx, int starty, int goalBoundsSquared, int maxw, int maxh, int wallBounds) {
	int width = labyrinth->width; //width and height of labyrinth
	int height = labyrinth->height;
	Point start = (Point){startx, starty};
	Point end = (Point){startx, starty}; //we initalize it like this to gaurentee the first while loop check fails
	while(sq(start.x - end.x) + sq(start.y - end.y) <= goalBoundsSquared) {
		end = (Point){rand() % width, rand() % height};
	}
	labyrinth->start = start;
	labyrinth->end = end;
	labyrinth->robot = (Box){start.x, start.y, 1, 2};
	labyrinth->wallCount = (int)floor((double)width * (double)height * labyrinth->density);
	for(int i = 0; i < labyrinth->wallCount;) {
		int w = rand() % (maxw - 1) + 1; //width and height of generated box
		int h = rand() % (maxh - 1) + 1;
		int x = rand() % (width  - w);
		int y = rand() % (height - h);
		Box wall = {x, y, w, h};
		if(colliding(wall, (Box){start.x - wallBounds/2, start.y - wallBounds/2, wallBounds, wallBounds})) {
			continue;
		}
		if(colliding(wall, (Box){end.x - wallBounds/2, end.y - wallBounds/2, wallBounds, wallBounds})) {
			continue;
		}
		labyrinth->walls[i] = wall;
		i++;
	}
}

bool decayLabyrinth(Labyrinth* labyrinth) { //returns true on fully decayed labyrinth
	if(labyrinth->wallCount <= 0) {
		return true;
	}
	for(int i = 0; i < labyrinth->wallCount; i++) {
		labyrinth->walls[i].x++;
		labyrinth->walls[i].y++;
		labyrinth->walls[i].w -= 2;
		labyrinth->walls[i].h -= 2;
		if(labyrinth->walls[i].w <= 0 || labyrinth->walls[i].h <= 0) {
			memmove(&labyrinth->walls[i], &labyrinth->walls[i] + 1, sizeof(Box) * (labyrinth->wallCount - i));
			i--;
			labyrinth->wallCount--;
		}
	}
	return false;
}

bool moveRobot(Labyrinth* labyrinth, Path* path) { //returns true on end of path
	if(labyrinth->robot.x == labyrinth->end.x && labyrinth->robot.y == labyrinth->end.y) {
		return true;
	}

	labyrinth->robot.x = path->nodes[0].x;
	labyrinth->robot.y = path->nodes[0].y;
	
	int dx = path->nodes[1].x - path->nodes[0].x;
	int dy = path->nodes[1].y - path->nodes[0].y;
	int sx = (dx > 0) - (dx < 0); 
	int sy = (dy > 0) - (dy < 0);
	path->nodes[0].x += (abs(dx) >= abs(dy) ? sx : 0);
	path->nodes[0].y += (abs(dy) >= abs(dx) ? sy : 0); 

	if(path->nodes[0].x == path->nodes[1].x && path->nodes[0].y == path->nodes[1].y) {
		path->size--;
		memmove(path->nodes, path->nodes + 1, path->size * sizeof(Point));
	}

	return false;
}

#include "draw.c"

#include "rrt.c"

int main(int argc, char** argv) {
	bool toDrawPath = false; //this is a bad name but i cant think of anything else
	for(int i = 1; i < argc; i++) {
		if(strcmp(argv[i], "-path") == 0) {
			toDrawPath = true;
		}
	}
	
	
	srand(time(NULL));
	startNcurses();

	struct timespec frameTime =   {.tv_sec = 0, .tv_nsec = 100000000};
	struct timespec endWaitTime = {.tv_sec = 0, .tv_nsec = 200000000};
	struct timespec decayTime =   {.tv_sec = 0, .tv_nsec = 100000000};
	struct timespec buildTime =   {.tv_sec = 0, .tv_nsec = 10000000};
	struct timespec pathTime =    {.tv_sec = 0, .tv_nsec = 100000000};
		
	Labyrinth* labyrinth = allocateLabyrinth(WIDTH, HEIGHT, 0.015);
	Path* path;
	
	labyrinth->robot.x = WIDTH/2;
	labyrinth->robot.h = HEIGHT/2;
		
	while(true) {
		generateLabyrinth(labyrinth, labyrinth->robot.x, labyrinth->robot.y, sq(50), 10, 10, 5);
		path = rrt(labyrinth);
		if(path == NULL) {
			continue;
		}

		int labyrinthSize = labyrinth->wallCount;
		for(int i = 1; i <= labyrinthSize; i++) {
			labyrinth->wallCount = i;
			erase();
			drawLabyrinth(labyrinth);
			drawMarkers(labyrinth);
			refresh();
			nanosleep(&buildTime, NULL);
		}

		if(toDrawPath) {
			int pathSize = path->size;
			for(int i = 2; i <= pathSize; i++) {
				path->size = i;
				erase();
				drawLabyrinth(labyrinth);
				drawPath(path);
				drawMarkers(labyrinth);
				refresh();
				nanosleep(&pathTime, NULL);
			}
		}
		
		while(true) {
			erase();
			drawLabyrinth(labyrinth);
			if(toDrawPath) { drawPath(path); }
			drawMarkers(labyrinth);
			refresh();
			if(moveRobot(labyrinth, path)) {
				break;
			}
			nanosleep(&frameTime, NULL);
		}
	
		nanosleep(&endWaitTime, NULL);
		free(path);
		
		while(true) {
			erase();
			drawLabyrinth(labyrinth);
			drawMarkers(labyrinth);
			refresh();
			if(decayLabyrinth(labyrinth)) {
				break;
			}
			nanosleep(&decayTime, NULL);
		}
	}

	free(labyrinth);	
	endwin();
}
