#include "stdafx.h"
#include "Game.h"

Game::Game()
{
	Reset();
}

void Game::Reset()
{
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
	//loop to add each brick
	for (int i = 0; i < 5; ++i)
	{
		//temp variable to hold each brick while being added
		Box brick;
		brick.width = 10;
		brick.height = 2;
		//i times twelve for better spacing maybe
		brick.x_position = i * 16 ;
		brick.y_position = 5;
		brick.doubleThick = true;
		brick.color = ConsoleColor::DarkGreen;
		//add to vector
		bricks.push_back(brick);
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
	//loop through the vector and draw each
	for (int i = 0; i < bricks.size(); ++i)
	bricks[i].Draw();

	//win
	if (bricks.empty())
	{
		std::string win = "You Win! press r to play again...";
		Console::SetCursorPosition((Console::WindowWidth() - win.length()) / 2, Console::WindowHeight() / 2);
		std::cout << win;
	}

	//lose
	if (ball.y_position >= Console::WindowHeight() - 1)
	{
		std::string lose = "You Lose! press r to play again...";
		Console::SetCursorPosition((Console::WindowWidth() - lose.length()) / 2, Console::WindowHeight() / 2);
		std::cout << lose;
	}
	Console::Lock(false);
}

void Game::CheckCollision()
{
	// TODO #4 - Update collision to check all bricks
	//more loop
	for (int i = 0; i < bricks.size(); ++i)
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
		}
	}
		// TODO #6 - If no bricks remain, pause ball and display (render) victory text with R to reset
		if (bricks.empty())
		{
			ball.x_velocity = 0;
			ball.y_velocity = 0;

		}
	

	if (paddle.Contains(ball.x_position + ball.x_velocity, ball.y_velocity + ball.y_position))
	{
		ball.y_velocity *= -1;
	}

	// TODO #7 - If ball touches bottom of window, pause ball and display (render) defeat text with R to reset
	if (ball.y_position >= Console::WindowHeight() - 1)
	{
		ball.x_velocity = 0;
		ball.y_velocity = 0;
	}
}
