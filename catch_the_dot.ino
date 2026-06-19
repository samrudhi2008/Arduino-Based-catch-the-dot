#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pins
#define LEFT_BTN 2
#define RIGHT_BTN 3
#define LED_PIN 8
#define BUZZER_PIN 10

// Player
int playerX = 54;
const int playerY = 56;
const int playerW = 22;
const int playerH = 6;

// Dot
float dotX;
float dotY;
float dotSpeed;

// Scores
int score = 0;
int lastScore = 0;
int bestScore = 0;
int level = 1;

// Stars
const int STAR_COUNT = 35;
int starX[STAR_COUNT];
int starY[STAR_COUNT];

enum GameState {
  SPLASH,
  SCOREBOARD,
  PLAYING,
  GAMEOVER
};

GameState state = SPLASH;

// ------------------------------------------------
void setup() {

  pinMode(LEFT_BTN, INPUT_PULLUP);
  pinMode(RIGHT_BTN, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  randomSeed(analogRead(A0));

  initStars();
}

// ------------------------------------------------
void loop() {

  switch (state) {

    case SPLASH:
      splashScreen();
      delay(2500);
      state = SCOREBOARD;
      break;

    case SCOREBOARD:
      scoreBoard();
      waitForButton();
      startGame();
      break;

    case PLAYING:
      playGame();
      break;

    case GAMEOVER:
      gameOverScreen();
      waitForButton();
      state = SCOREBOARD;
      break;
  }
}

// ------------------------------------------------
void initStars() {

  for (int i = 0; i < STAR_COUNT; i++) {

    starX[i] = random(0, 128);
    starY[i] = random(0, 64);
  }
}

// ------------------------------------------------
void updateStars() {

  for (int i = 0; i < STAR_COUNT; i++) {

    starY[i]++;

    if (starY[i] > 63) {
      starY[i] = 0;
      starX[i] = random(0, 128);
    }
  }
}

// ------------------------------------------------
void drawStars() {

  for (int i = 0; i < STAR_COUNT; i++) {
    display.drawPixel(starX[i], starY[i], WHITE);
  }
}

// ------------------------------------------------
void splashScreen() {

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(WHITE);

  display.setCursor(15, 10);
  display.println("CATCH");

  display.setCursor(18, 32);
  display.println("THE DOT");

  display.setTextSize(1);
  display.setCursor(10, 56);
  display.println("Developed by Samruddhi");

  display.display();
}

// ------------------------------------------------
void scoreBoard() {

  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(18, 0);
  display.println("SCORE");

  display.setTextSize(1);

  display.setCursor(15, 25);
  display.print("Last Score: ");
  display.println(lastScore);

  display.setCursor(15, 40);
  display.print("Best Score: ");
  display.println(bestScore);

  display.setCursor(5, 56);
  display.println("Press Any Button");

  display.display();
}

// ------------------------------------------------
void startGame() {

  score = 0;
  level = 1;

  playerX = 54;

  dotX = random(10, 118);
  dotY = 0;

  dotSpeed = 1.5;

  state = PLAYING;
}

// ------------------------------------------------
void caughtEffect() {

  digitalWrite(LED_PIN, HIGH);

  tone(BUZZER_PIN, 1200, 80);

  delay(30);

  digitalWrite(LED_PIN, LOW);
}

// ------------------------------------------------
void gameOverTune() {

  for (int i = 0; i < 4; i++) {

    digitalWrite(LED_PIN, HIGH);
    delay(100);

    digitalWrite(LED_PIN, LOW);
    delay(100);
  }

  tone(BUZZER_PIN, 700, 200);
  delay(250);

  tone(BUZZER_PIN, 500, 250);
  delay(300);

  tone(BUZZER_PIN, 300, 500);
  delay(550);

  noTone(BUZZER_PIN);
}

// ------------------------------------------------
void playGame() {

  if (digitalRead(LEFT_BTN) == LOW)
    playerX -= 4;

  if (digitalRead(RIGHT_BTN) == LOW)
    playerX += 4;

  if (playerX < 0)
    playerX = 0;

  if (playerX > SCREEN_WIDTH - playerW)
    playerX = SCREEN_WIDTH - playerW;

  level = (score / 5) + 1;

  dotSpeed = 1.5 + (level * 0.55);

  dotY += dotSpeed;

  // Catch Dot
  if ((dotY + 5 >= playerY) &&
      (dotX >= playerX) &&
      (dotX <= playerX + playerW)) {

    score++;

    caughtEffect();

    dotX = random(10, 118);
    dotY = 0;
  }

  // Game Over
  if (dotY > 64) {

    lastScore = score;

    if (score > bestScore)
      bestScore = score;

    gameOverTune();

    state = GAMEOVER;
    return;
  }

  updateStars();

  display.clearDisplay();

  drawStars();

  // Top Score Bar
  display.fillRect(0, 0, 128, 10, WHITE);

  display.setTextColor(BLACK);

  display.setCursor(2, 1);
  display.print("S:");
  display.print(score);

  display.setCursor(48, 1);
  display.print("L:");
  display.print(level);

  display.setCursor(85, 1);
  display.print("B:");
  display.print(bestScore);

  display.setTextColor(WHITE);

  // Glow Dot
  display.drawCircle((int)dotX, (int)dotY, 5, WHITE);
  display.fillCircle((int)dotX, (int)dotY, 3, WHITE);

  // Catcher
  display.fillRoundRect(
    playerX,
    playerY,
    playerW,
    playerH,
    2,
    WHITE
  );

  display.display();

  delay(15);
}

// ------------------------------------------------
void gameOverScreen() {

  display.clearDisplay();

  display.setTextSize(2);

  display.setCursor(15, 5);
  display.println("GAME");

  display.setCursor(15, 25);
  display.println("OVER");

  display.setTextSize(1);

  display.setCursor(5, 48);
  display.print("Score:");
  display.print(lastScore);

  display.setCursor(70, 48);
  display.print("Best:");
  display.print(bestScore);

  if (lastScore == bestScore && bestScore > 0) {

    display.setCursor(8, 58);
    display.print("NEW HIGH SCORE!");
  }
  else {

    display.setCursor(5, 58);
    display.print("Better Luck Next!");
  }

  display.display();
}

// ------------------------------------------------
void waitForButton() {

  while (true) {

    if (digitalRead(LEFT_BTN) == LOW ||
        digitalRead(RIGHT_BTN) == LOW) {

      delay(300);
      break;
    }
  }
}
