LittleGuy littleGuy;
PGraphics canvas;

PImage background;

// i am more proud of this than i reasonably should be

void setup() {
  noSmooth();
  size(960, 640); //silly little aspect ratio
  canvas = createGraphics(960/4, 640/4, JAVA2D);
  background = loadImage("lillypad.jpg");
  
  littleGuy = new LittleGuy();
}

void draw() {
  littleGuy.update();
  
  canvas.beginDraw();
  canvas.clear();
  littleGuy.draw(canvas);
  canvas.endDraw();
  
  image(background, 0, 0, 960, 640);
  image(canvas, 0, 0, 960, 640);
}
