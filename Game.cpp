#include "stdafx.h"
#include "Game.h"

Game::Game()
{
	Reset();
}

void Game::Reset()
{
	// Reset the game state
	gameWon = false;
	gameLost = false;

	Console::SetWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	Console::CursorVisible(false);
	paddle.width = 12;
	paddle.height = 2;
	paddle.x_position = 32;
	paddle.y_position = 30;

	ball.visage = 'O';
	ball.color = ConsoleColor::Cyan;
	ResetBall();

	// TODO #2 - Add this brick and 4 more bricks to the vector

	bricks.clear(); // Reset the vector to ensure it starts empty

	// Create 5 bricks and add them to the vector
	for (int i = 0; i < 5; i++)
	{
		Box brick; // Create a new brick for each iteration

		brick.width = 10;
		brick.height = 2;

		brick.x_position = i * 12; // new position for each brick in the vector
		brick.y_position = 5;

		brick.doubleThick = true;
		brick.color = ConsoleColor::DarkCyan; // Change starter of bricks to add an extra hit

		bricks.push_back(brick); // Add the new brick to the vector
	}
}

void Game::ResetBall()
{
	ball.x_position = paddle.x_position + paddle.width / 2;
	ball.y_position = paddle.y_position - 1;
	ball.x_velocity = rand() % 2 ? 1 : -1;
	ball.y_velocity = -1;
	ball.moving = false;
}

bool Game::Update()
{
	if (GetAsyncKeyState(VK_ESCAPE) & 0x1)
		return false;

	if (GetAsyncKeyState(VK_RIGHT) && paddle.x_position < WINDOW_WIDTH - paddle.width)
		paddle.x_position += 2;

	if (GetAsyncKeyState(VK_LEFT) && paddle.x_position > 0)
		paddle.x_position -= 2;

	if (GetAsyncKeyState(VK_SPACE) & 0x1)
		ball.moving = !ball.moving;

	if (GetAsyncKeyState('R') & 0x1)
		Reset();

	ball.Update();
	CheckCollision();
	return true;
}

//  All rendering, including text, should occur in the Render function
void Game::Render() const
{
	Console::Lock(true);
	Console::Clear();
	
	paddle.Draw();
	ball.Draw();

	// TODO #3 - Update render to render all bricks
	for (const auto& brick : bricks)
	{
		brick.Draw();
	}

	// Render victory text if the game is won
	if (gameWon)
	{
		Console::SetCursorPosition(20, 15);
		Console::ForegroundColor(ConsoleColor::Green);
		std::cout << "You win! Press R to reset.";
		Console::ResetColor();
	}

	// Render defeat text if the game is lost
	if (gameLost)
	{
		Console::SetCursorPosition(20, 15);
		Console::ForegroundColor(ConsoleColor::Red);
		std::cout << "You lose! Press R to reset.";
		Console::ResetColor();
	}

	Console::Lock(false);
}

void Game::CheckCollision()
{
	// TODO #4 - Update collision to check all bricks
	for (size_t i =0; i < bricks.size(); i++)
	{
		if (bricks[i].Contains(ball.x_position + ball.x_velocity, ball.y_position + ball.y_velocity))
		{
			bricks[i].color = ConsoleColor(bricks[i].color - 1);
			ball.y_velocity *= -1;

			// TODO #5 - If the ball hits the same brick 3 times (color == black), remove it from the vector

			if (bricks[i].color == ConsoleColor::Black)
			{
				bricks.erase(bricks.begin() + i);
			}

			break;
		}
	}

	// TODO #6 - If no bricks remain, pause ball and display (render) victory text with R to reset

	if (bricks.empty())
	{
		gameWon = true;
		ball.moving = false;
	}


	if (paddle.Contains(ball.x_position + ball.x_velocity, ball.y_velocity + ball.y_position))
	{
		ball.y_velocity *= -1;
	}

	// TODO #7 - If ball touches bottom of window, pause ball and display (render) defeat text with R to reset

	if (ball.y_position + ball.y_velocity >= paddle.y_position) // Check if the ball has reached the bottom of the window
	{
		gameLost = true;
		ball.moving = false;
	}
}
