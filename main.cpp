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

class Snake
{
public:
  deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
  Vector2 direction = {1, 0};

  void draw()
  {
    for (int i{}; i < body.size(); ++i)
    {
      int x = body[i].x;
      int y = body[i].y;
      Rectangle segment = Rectangle{static_cast<float>(x * cellSize),
                                    static_cast<float>(y * cellSize),
                                    static_cast<float>(cellSize),
                                    static_cast<float>(cellSize)};
      DrawRectangleRounded(segment, 0.5, 6, darkGreen);
    }
  }

  void update()
  {
    body.pop_back();
    body.push_front(Vector2Add(body[0], direction));
  }
};

class Food
{
public:
  Vector2 position;
  Texture texture;

  Food()
  {
    Image image = LoadImage("images/food.png");
    if (image.data == nullptr)
    {
      std::cout << "Failed to load image\n";
      return;
    }
    texture = LoadTextureFromImage(image);
    UnloadImage(image);
    position = GenerateRandomPosition();
  }

  ~Food()
  {
    cout << " destructor is called" << endl;
    UnloadTexture(texture);
  }

  void draw()
  {
    DrawTexture(texture, position.x * cellSize, position.y * cellSize, WHITE);
  }

  Vector2 GenerateRandomPosition()
  {
    float x = GetRandomValue(0, cellCount - 1);
    float y = GetRandomValue(0, cellCount - 1);
    return Vector2{x, y};
  }
};

class Game
{
public:
  Snake snake;
  Food food;

  void draw()
  {
    snake.draw();
    food.draw();
  }

  void update()
  {
    snake.update();
    checkCollisionWithFood();
  }

  void checkCollisionWithFood()
  {
    if (Vector2Equals(snake.body[0], food.position))
    {
      food.position = food.GenerateRandomPosition();
    }
  }
};
int main()
{

  cout << "Starting the game..." << endl;
  InitWindow(side_length, side_length, "Retro Snake");
  SetTargetFPS(60);

  // Food food{};
  // Snake snake{};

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
    }

    if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
    {
      game.snake.direction = {0, 1};
    }

    if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
    {
      game.snake.direction = {-1, 0};
    }

    if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
    {
      game.snake.direction = {1, 0};
    }

    // Drawing
    ClearBackground(green);
    game.draw();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}