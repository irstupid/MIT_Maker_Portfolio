class LittleGuy {
  final int SIZE = 102;
  
  PImage sheet;
  PImage[] head;
  PImage nose;
  PImage[] toes; //this was supposed to be head shoulders knees and toes
  
  float x;
  float y;
  float r;
  
  float[] segx = new float[SIZE];
  float[] segy = new float[SIZE]; //segy
  
  LittleGuy() {
    x = width/8;
    y = height/8;
    for(int i = 0; i < SIZE; i++) {
      segx[i] = -10;
      segy[i] = -10;
    }
    //segx[SIZE - 1] = width/8 - 1;
    //segy[SIZE - 1] = height/8 - 1;
    
    
    sheet = loadImage("SillyLittleGuy.png");
    head = new PImage[3];
    toes = new PImage[5];
    head[0] = sheet.get( 0, 0, 8, 8);
    head[1] = sheet.get( 8, 0, 8, 8);
    head[2] = sheet.get(16, 0, 8, 8);
    nose    = sheet.get(24, 0, 8, 8);
    toes[0] = sheet.get(32, 0, 8, 8);
    toes[1] = sheet.get(40, 0, 8, 8);
    toes[2] = sheet.get(48, 0, 8, 8);
    toes[3] = sheet.get(56, 0, 8, 8);
    toes[4] = sheet.get(64, 0, 8, 8);
  }
  
  void update() {
    for(int i = SIZE - 1; i > 0; i--) {
      segx[i] = segx[i - 1];
      segy[i] = segy[i - 1];
    }
    segx[0] = x;
    segy[0] = y;
    
    r = atan2(mouseY/4 - y, mouseX/4 - x);
    x += cos(r) * dist(mouseX/4, mouseY/4, x, y)/100;
    y += sin(r) * dist(mouseX/4, mouseY/4, x, y)/100;
  }
  
  void draw(PGraphics canvas) {
    canvas.push();
    for(int i = SIZE - 1; i >= 0; i--) {
      if(i == SIZE - 1) {
        canvas.push();
          canvas.translate(segx[i], segy[i]);
          canvas.rotate(atan2(segy[i] - segy[i - 1], segx[i] - segx[i - 1]));
          canvas.image(toes[colorMap(i)], -4, -4);
          canvas.image(nose, 4, -4);
        canvas.pop();
      } else {
        canvas.image(toes[colorMap(i)], segx[i] - 4, segy[i] - 4);
      }
    }
    canvas.pop();
    canvas.push();
      canvas.translate(x, y);
      canvas.rotate(r);
      canvas.image(head[0], -4, -4);
      canvas.image(nose, 4, -4);
    canvas.pop();
  }
  
  int colorMap(int i) {
    return ((i + 5)/4) % 5;
  }
}
