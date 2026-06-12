#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <deque>
using namespace std;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int cellSize{30};
int cellCount{25};
int side_length = cellSize * cellCount;
int padding = 75;

double lastUpdateTime = 0;

bool eventTriggered(double interval)
{
  double currentTime = GetTime();
  if (currentTime - lastUpdateTime >= interval)
  {
    lastUpdateTime = currentTime;
    return true;
  }
  return false;
}

bool elementinDeque(const Vector2 &element, const deque<Vector2> &deque)
{

  for (const auto &item : deque)
  {
    if (Vector2Equals(item, element))
    {
      return true;
    }
  }
  return false;
}

class Snake
{
public:
  deque<Vector2> body{Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
  Vector2 direction{1, 0};
  bool addSegment{false};

  void draw()
  {
    for (int i{}; i < body.size(); ++i)
    {
      int x = body[i].x;
      int y = body[i].y;
      Rectangle segment = Rectangle{static_cast<float>(padding + x * cellSize),
                                    static_cast<float>(padding + y * cellSize),
                                    static_cast<float>(cellSize),
                                    static_cast<float>(cellSize)};
      DrawRectangleRounded(segment, 0.5, 6, darkGreen);
    }
  }

  void update()
  {
    body.push_front(Vector2Add(body[0], direction));
    if (addSegment == true)
    {
      addSegment = false;
    }
    else
    {
      body.pop_back();
    }
  }

  void reset()
  {
    body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    direction = {1, 0};
  }
};

class Food
{
public:
  Vector2 position;
  Texture texture;

  Food(const deque<Vector2> &snakeBody)
  {
    Image image = LoadImage("images/food.png");
    if (image.data == nullptr)
    {
      std::cout << "Failed to load image\n";
      return;
    }
    texture = LoadTextureFromImage(image);
    UnloadImage(image);
    position = GenerateRandomPosition(snakeBody);
  }

  ~Food()
  {
    cout << " destructor is called" << endl;
    UnloadTexture(texture);
  }

  void draw()
  {
    DrawTexture(texture, padding + position.x * cellSize, padding + position.y * cellSize, WHITE);
  }

  Vector2 generateRandomCell()
  {
    return {
        static_cast<float>(GetRandomValue(0, cellCount - 1)),
        static_cast<float>(GetRandomValue(0, cellCount - 1))};
  }

  Vector2 GenerateRandomPosition(const deque<Vector2> &snakeBody)
  {
    Vector2 position = generateRandomCell();
    while (elementinDeque(position, snakeBody))
    {
      position = generateRandomCell();
    }
    return position;
  }
};

class Game
{
public:
  Snake snake;
  Food food;
  bool running;
  int score;
  Sound eatSound;
  Sound wallSound;

  Game()
      : snake(),
        food(snake.body),
        running{true},
        score{0}
  {
    InitAudioDevice();
    eatSound = LoadSound("sounds/eat.mp3");
    wallSound = LoadSound("sounds/wall.mp3");
  }

  ~Game()
  {
    UnloadSound(eatSound);
    UnloadSound(wallSound);
    CloseAudioDevice();
  }

  void draw()
  {
    snake.draw();
    food.draw();
  }

  void update()
  {
    if (running)
    {
      snake.update();
      checkCollisionWithFood();
      checkCollisionWithEdges();
      checkCollisionWithTail();
    }
  }

  void checkCollisionWithFood()
  {
    if (Vector2Equals(snake.body[0], food.position))
    {
      food.position = food.GenerateRandomPosition(snake.body);
      snake.addSegment = true;
      score++;
      PlaySound(eatSound);
    }
  }

  void checkCollisionWithEdges()
  {
    if (snake.body[0].x == cellCount || snake.body[0].x == -1)
    {
      gameOver();
    }

    if (snake.body[0].y == cellCount || snake.body[0].y == -1)
    {
      gameOver();
    }
  }

  void checkCollisionWithTail()
  {
    const Vector2 &head = snake.body.front();
    // headlessBody.pop_front();
    for (size_t i{1}; i < snake.body.size(); ++i)
    {
      if (Vector2Equals(head, snake.body[i]))
      {
        gameOver();
      }
    }
  }

  void gameOver()
  {
    snake.reset();
    food.GenerateRandomPosition(snake.body);
    running = false;
    score = 0;
    PlaySound(wallSound);
  }
};
int main()
{

  cout << "Starting the game..." << endl;
  InitWindow(2 * padding + side_length, 2 * padding + side_length, "Retro Snake");
  SetTargetFPS(60);

  Game game;

  while (WindowShouldClose() == false)
  {
    BeginDrawing();

    if (eventTriggered(0.2))
    {
      game.update();
    }

    if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1)
    {
      game.snake.direction = {0, -1};
      game.running = true;
    }

    if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
    {
      game.snake.direction = {0, 1};
      game.running = true;
    }

    if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
    {
      game.snake.direction = {-1, 0};
      game.running = true;
    }

    if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
    {
      game.snake.direction = {1, 0};
      game.running = true;
    }

    // Drawing
    ClearBackground(green);
    DrawRectangleLinesEx(
        Rectangle{
            static_cast<float>(padding - 5),
            static_cast<float>(padding + 5),
            static_cast<float>(cellSize * cellCount + 10),
            static_cast<float>(cellSize * cellCount + 10)},
        5,
        darkGreen);
    DrawText("Retro Snake", padding - 5, 20, 40, darkGreen);
    DrawText(TextFormat("%i", game.score), padding - 5, padding + cellSize * cellCount + 20, 40, darkGreen);
    game.draw();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}