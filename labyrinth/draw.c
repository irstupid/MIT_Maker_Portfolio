void startNcurses() {
	initscr();
	curs_set(0);
	noecho();

	start_color();
	init_pair(1, COLOR_RED, COLOR_BLACK);
	init_pair(2, COLOR_GREEN, COLOR_BLACK);
	init_pair(3, COLOR_CYAN, COLOR_BLACK);
	init_pair(4, COLOR_BLUE, COLOR_BLACK);
}

void addPoint(int y, int x) {
	move(y/2, x);
	char c = inch();
	char h = (y % 2 == 0 ? '\'' : '.');
	if(c == ' ') {
		addch(h);
	} else if(c != h) {
		addch(':');
	} else {
		addch(c);
	}
}

void drawLine(Point s, Point e) {
	int dx = abs(e.x - s.x); //distances
	int dy = abs(e.y - s.y);
	int sx = (e.x > s.x ? 1 : -1); //signs
	int sy = (e.y > s.y ? 1 : -1);
	int error = dx - dy;
	int x = s.x;
	int y = s.y;
	while(true) {
		addPoint(y, x);
		if(x == e.x && y == e.y) {
			break;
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

void drawPath(Path* path) {
	attrset(COLOR_PAIR(3) | A_BOLD);	
	for(int i = 1; i < path->size; i++) {
		drawLine(path->nodes[i - 1], path->nodes[i]);
	}
	attrset(COLOR_PAIR(4));
	for(int i = 1; i < path->size; i++) { //0 is excluded becuase that is right infront of the robot
		addPoint(path->nodes[i].y, path->nodes[i].x);
	}
}

void drawLabyrinth(Labyrinth* labyrinth) {
	attrset(COLOR_PAIR(0));
	Box* walls = labyrinth->walls;
	for(int i = 0; i < labyrinth->wallCount; i++) {
		for(int x = walls[i].x; x < walls[i].w + walls[i].x; x++) {
		for(int y = walls[i].y; y < walls[i].h + walls[i].y; y++) {
			addPoint(y, x);
		}
		}
	}
	
	//drawLine((Point){rand() % WIDTH, rand() % HEIGHT}, (Point){rand() % WIDTH, rand() % HEIGHT});
}

void drawMarkers(Labyrinth* labyrinth) {
	attrset(COLOR_PAIR(1) | A_BOLD);
	mvaddch(labyrinth->end.y/2, labyrinth->end.x, 'X');
	
	attrset(COLOR_PAIR(2) | A_BOLD);
	//addPoint(labyrinth->robot.y, labyrinth->robot.x);
	mvaddch(labyrinth->robot.y/2, labyrinth->robot.x, '@');
}
