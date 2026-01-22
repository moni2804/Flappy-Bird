#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// display oled
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET 4
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// buton
#define FLAP_BUTTON 2

// led
#define LED1 8
#define LED2 9
#define LED3 10

// obstacle / sprite
#define SPRITE_HEIGHT 16
#define SPRITE_WIDTH 16

// flappy bird bitmaps
static const unsigned char PROGMEM wing_down_bmp[] =
{ B00000000, B00000000,
  B00000000, B00000000,
  B00000011, B11000000,
  B00011111, B11110000,
  B00111111, B00111000,
  B01111111, B11111110,
  B11111111, B11000001,
  B11011111, B01111110,
  B11011111, B01111000,
  B11011111, B01111000,
  B11001110, B01111000,
  B11110001, B11110000,
  B01111111, B11100000,
  B00111111, B11000000,
  B00000111, B00000000,
  B00000000, B00000000,
};

static const unsigned char PROGMEM wing_up_bmp[] =
{ B00000000, B00000000,
  B00000000, B00000000,
  B00000011, B11000000,
  B00011111, B11110000,
  B00111111, B00111000,
  B01110001, B11111110,
  B11101110, B11000001,
  B11011111, B01111110,
  B11011111, B01111000,
  B11111111, B11111000,
  B11111111, B11111000,
  B11111111, B11110000,
  B01111111, B11100000,
  B00111111, B11000000,
  B00000111, B00000000,
  B00000000, B00000000,
};

// viteza
#define GAME_SPEED 50

int game_state = 1; // 0=in game, 1=over
int score = 0;
int high_score = 0;

int bird_x = (int)display.width() / 4;
int bird_y;
int momentum = 0;

int wall_x[2];
int wall_y[2];
int wall_gap = 30;
int wall_width = 10;

bool scored[2] = { false, false };

void screenWipe(int speed);
void textAt(int x, int y, String txt);
void textAtCenter(int y, String txt);
void outlineTextAtCenter(int y, String txt);
void boldTextAtCenter(int y, String txt);

void setup() {
  Serial.begin(9600);

  // initializarea display-ului
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.setTextColor(WHITE);
  display.clearDisplay();

  // buton
  pinMode(FLAP_BUTTON, INPUT_PULLUP);

  // random
  randomSeed(analogRead(0));

  // LED
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);

  // init joc 
  bird_y = display.height() / 2;
  momentum = -4;

  wall_x[0] = display.width();
  wall_y[0] = display.height() / 2 - wall_gap / 2;

  wall_x[1] = display.width() + display.width() / 2;
  wall_y[1] = display.height() / 2 - wall_gap / 1;

  score = 0;
  high_score = 0;
}

void loop() {

  // ===== IN GAME =====
  if (game_state == 0) {

    display.clearDisplay();

    // buton -> flap
    if (digitalRead(FLAP_BUTTON) == LOW) {
      momentum = -4;
    }

    // gravitate
    momentum += 1;
    bird_y += momentum;

    // limite sus
    if (bird_y < 0) {
      bird_y = 0;
    }

    // limite jos
    if (bird_y > display.height() - SPRITE_HEIGHT) {
      bird_y = display.height() - SPRITE_HEIGHT;
      momentum = -2;
    }

    // desen pasare
    if (momentum < 0) {
      if (random(2) == 0) {
        display.drawBitmap(bird_x, bird_y, wing_down_bmp, 16, 16, WHITE);
      } else {
        display.drawBitmap(bird_x, bird_y, wing_up_bmp, 16, 16, WHITE);
      }
    } else {
      display.drawBitmap(bird_x, bird_y, wing_up_bmp, 16, 16, WHITE);
    }

    // obstacole
    for (int i = 0; i < 2; i++) {

      // sus
      display.fillRect(wall_x[i], 0, wall_width, wall_y[i], WHITE);

      // jos
      display.fillRect(
        wall_x[i],
        wall_y[i] + wall_gap,
        wall_width,
        display.height() - (wall_y[i] + wall_gap),
        WHITE
      );

      // ===== SCOR (cand obstacolul a trecut de pasare) =====
      if (!scored[i] && (wall_x[i] + wall_width < bird_x)) {
        score++;
        scored[i] = true;
        high_score = max(score, high_score);
      }

      // coliziune -> game over
      if ((bird_x + SPRITE_WIDTH > wall_x[i] && bird_x < wall_x[i] + wall_width) &&
          (bird_y < wall_y[i] || bird_y + SPRITE_HEIGHT > wall_y[i] + wall_gap)) {

        display.display();
        delay(500);

        game_state = 1; // mergi la game over
      }

      // miscare obstacole
      wall_x[i] -= 4;

      // reset obstacol cand iese din ecran
      if (wall_x[i] < 0) {
        wall_y[i] = random(0, display.height() - wall_gap);
        wall_x[i] = display.width();
        scored[i] = false; // important: permite punctarea din nou
      }
    }

    // ===== LED-uri =====
    digitalWrite(LED1, (score >= 1  && score < 5)  ? HIGH : LOW);
    digitalWrite(LED2, (score >= 5  && score < 10) ? HIGH : LOW);
    digitalWrite(LED3, (score >= 10)               ? HIGH : LOW);

    // scor pe ecran
    boldTextAtCenter(0, (String)score);

    display.display();
    delay(GAME_SPEED);
  }

  // ===== GAME OVER =====
  else {

    screenWipe(10);

    outlineTextAtCenter(1, "Flappy Bird");

    textAtCenter(display.height() / 2 - 8, "GAME OVER");
    textAtCenter(display.height() / 2, String(score));

    boldTextAtCenter(display.height() - 16, "HIGH SCORE");
    boldTextAtCenter(display.height() - 8, String(high_score));

    display.display();

    // asteapta sa NU fie apasat (debounce simplu)
    while (digitalRead(FLAP_BUTTON) == LOW) { }

    // reseteaza joc
    bird_y = display.height() / 2;
    momentum = -4;

    wall_x[0] = display.width();
    wall_y[0] = display.height() / 2 - wall_gap / 2;

    wall_x[1] = display.width() + display.width() / 2;
    wall_y[1] = display.height() / 2 - wall_gap / 1;

    score = 0;
    scored[0] = false;
    scored[1] = false;

    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);

    // asteapta apasarea ca sa porneasca jocul
    while (digitalRead(FLAP_BUTTON) == HIGH) { }

    screenWipe(10);
    game_state = 0;
  }
}

// ===== FUNCTII =====

void screenWipe(int speed) {
  for (int i = 0; i < display.height(); i += speed) {
    display.fillRect(0, i, display.width(), speed, WHITE);
    display.display();
  }
  for (int i = 0; i < display.height(); i += speed) {
    display.fillRect(0, i, display.width(), speed, BLACK);
    display.display();
  }
}

void textAt(int x, int y, String txt) {
  display.setCursor(x, y);
  display.print(txt);
}

void textAtCenter(int y, String txt) {
  textAt(display.width() / 2 - txt.length() * 3, y, txt);
}

void outlineTextAtCenter(int y, String txt) {
  int x = display.width() / 2 - txt.length() * 3;

  display.setTextColor(WHITE);
  textAt(x - 1, y, txt);
  textAt(x + 1, y, txt);
  textAt(x, y - 1, txt);
  textAt(x, y + 1, txt);

  display.setTextColor(BLACK);
  textAt(x, y, txt);

  display.setTextColor(WHITE);
}

void boldTextAtCenter(int y, String txt) {
  int x = display.width() / 2 - txt.length() * 3;
  textAt(x, y, txt);
  textAt(x + 1, y, txt);
}
