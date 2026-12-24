#include <limits.h>

typedef struct Node {
	Point point;
	int parrent;
} Node;

const double BIAS = 0.1; //percent of time we bias to end
const int STEP_SIZE = 5; //step size in units
const int ALLOCATION_SIZE = 100; //nodes of inital allocation
const int MAX_TRIES = 100000; //max number of points we will randomly select before declaring the labyrinth impossible

Point randomPoint(Labyrinth* labyrinth) {
	if((double)rand()/(double)RAND_MAX <= BIAS) {
		return labyrinth->end;
	} else {
		return (Point){rand() % labyrinth->width, rand() % labyrinth->height};
	}
}

int nearestNeighbor(Node* nodes, int nodeCount, Point p) {
	int m = INT_MAX;
	int n;
	for(int i = 0; i < nodeCount; i++) {
		int d = sq(p.x - nodes[i].point.x) + sq(p.y - nodes[i].point.y);
		if(d < m) {
			n = i;
			m = d;
		}
	}
	return n;
}

Point takeStep(Labyrinth* labyrinth, Point s, Point e) { //returns true when colliding
        int dx = abs(e.x - s.x); //distances
        int dy = abs(e.y - s.y);
        int sx = (e.x > s.x ? 1 : -1); //signs
        int sy = (e.y > s.y ? 1 : -1);
        int error = dx - dy;
        int x = s.x;
        int y = s.y;
        for(int i = 0; i < STEP_SIZE; i++) {
                if(sampleHit(labyrinth, (Point){x, y})) {
                        return s;
                }
                if(x == e.x && y == e.y) {
                        return e;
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
	return (Point){x, y};
}

Path* rrt(Labyrinth* labyrinth) {
	int nodeCount = 1;
	int nodeCapacity = ALLOCATION_SIZE;
	Node* nodes = smock(sizeof(Node) * ALLOCATION_SIZE);
	nodes[0] = (Node){labyrinth->start, 0};
	int i = 0;
	while(true) {
		i++;
		if(i > MAX_TRIES) {
			return NULL;
		}
		Point sample = randomPoint(labyrinth);
		int neighbor = nearestNeighbor(nodes, nodeCount, sample);
		Point canidate = takeStep(labyrinth, nodes[neighbor].point, sample);
		if(canidate.x == nodes[neighbor].point.x && canidate.y == nodes[neighbor].point.y) {
			continue;
		}
		if(nodeCount == nodeCapacity) {
			nodes = rock(nodes, sizeof(Node) * nodeCapacity * 2);
			nodeCapacity += ALLOCATION_SIZE;
		}
		nodeCount++;
		nodes[nodeCount - 1] = (Node){canidate, neighbor};
		if(canidate.x == labyrinth->end.x && canidate.y == labyrinth->end.y) {
			break;
		}
	}

	Node node;
	node = nodes[nodeCount - 1];
	int pathSize = 2; //one for the start and one for the end
	while(node.parrent != 0) {
		node = nodes[node.parrent];
		pathSize++;
	}
	Point pointPath[pathSize];
	node = nodes[nodeCount - 1];
	for(int i = pathSize - 1; i >= 0; i--) {
		pointPath[i] = node.point;
		node = nodes[node.parrent];
	}
	
	free(nodes);
		
	return allocatePath(pathSize, pointPath);
}
