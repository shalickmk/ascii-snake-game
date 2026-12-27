

#include <iostream>
#include <conio.h>
#include <sstream>
#include <string>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <vector>
#include <windows.h>
#include <random>


const int gridSize = 20; 
char grid[gridSize][gridSize];
std::string DeadMessage = "= = = = = =  U   K I S S E D   T H E   W A L L  = = = = = = \n \n";

struct snakePart
{
	int cordsX = 10;
	int cordsY = 10;
	bool isHead = false;
};

std::string FrameGen();

bool HitChecking(std::vector<snakePart> snake);


int main()
{
	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_int_distribution<int> dist(0, gridSize - 1);

	int appleLocationX = dist(gen);
	int appleLocationY = dist(gen);


	std::vector<snakePart> snake;

	char key = 'p';

	bool runAgain = true;

	snakePart Head;

	Head.cordsX = 10;
	Head.cordsY = 10;
	Head.isHead = true;

	snake.push_back(Head);

	std::chrono::duration<float> duration;
	std::chrono::steady_clock::time_point s_time;
	std::chrono::steady_clock::time_point e_time;

	int score = 0;


	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)
		{
			grid[i][j] = '.';
		}
	}

	

	while (runAgain)
	{

		
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, 0 });

		if (duration.count() > 0.2)
		{
			s_time = std::chrono::high_resolution_clock::now();

			std::string Frame = "";

			for (snakePart& x : snake)
			{
				grid[x.cordsX][x.cordsY] = '.';
			}

			for (int i = snake.size() - 1; i > 0; i--)
			{
				snake[i].cordsX = snake[i - 1].cordsX;
				snake[i].cordsY = snake[i - 1].cordsY;

			}

			if (key == 'a')
			{

				snake[0].cordsY = snake[0].cordsY - 1;
				
			}

			if (key == 'd')
			{

				snake[0].cordsY = snake[0].cordsY + 1;
				
			}

			if (key == 'w')
			{

				snake[0].cordsX = snake[0].cordsX - 1;
				

			}

			if (key == 's')
			{

				snake[0].cordsX = snake[0].cordsX + 1;
				
			}


			for (snakePart& x : snake)
			{
				if (x.isHead)
				{
					grid[x.cordsX][x.cordsY] = '0';
				}
				else
				{
					grid[x.cordsX][x.cordsY] = 'O';
				}
				
			}

			grid[appleLocationX][appleLocationY] = '*';

			runAgain = HitChecking(snake);

			if (!runAgain)
				break;

			if (appleLocationX == snake[0].cordsX && appleLocationY == snake[0].cordsY)
			{
				grid[appleLocationX][appleLocationY] = '0';

				snakePart Tail;
				bool corrctGen = false;

				Tail.cordsX = snake.back().cordsX;
				Tail.cordsY = snake.back().cordsY;

				snake.push_back(Tail);
				while (!corrctGen)
				{
					appleLocationX = dist(gen);
					appleLocationY = dist(gen);

					for (int i = 0; i < snake.size(); i++)
					{
						corrctGen = true;

						if (snake[i].cordsX == appleLocationX && snake[i].cordsY == appleLocationY)
						{
							corrctGen = false;
							break;
						}

					}

				}
				

				score++;

			}


			Frame = FrameGen();

			std::cout << Frame;

			std::cout << "\n= = = = = =  S C O R E   :   " << score << "  = = = = = =";

		}
		
		if (_kbhit())
		{
			char press = _getch();

			if(key != 's')
				if (press == 'w')
					key = 'w';
			
			if(key != 'd')
				if (press == 'a')
					key = 'a';
			
			if(key != 'w')
				if (press == 's')
					key = 's';
			
			if(key != 'a')
				if (press == 'd')
					key = 'd';
			
			
		}

		e_time = std::chrono::high_resolution_clock::now();
		
		duration = e_time - s_time;

	}
	system("cls");

	std::cout << "= = = = = = = = = =  G A M E   O V E R  = = = = = = = = = = \n \n";
	std::cout << DeadMessage;
	std::cout << "= = = = = = = = = =  S C O R E   :   " << score << "  = = = = = = = = = = \n";

    
}




std::string FrameGen()
{
	std::string Frame;

	for (int i = 0; i < gridSize; i++)
	{
		Frame += "= ";
	}
	Frame += "= =\n";


	for (int i = 0; i < gridSize; i++)
	{
		Frame += "=";
		for (int j = 0; j < gridSize; j++)
		{
			Frame += " ";
			Frame += grid[i][j];
		}
		Frame += " =\n";
	}

	for (int i = 0; i < gridSize; i++)
	{
		Frame += "= ";
	}
	Frame += "= =\n";

	return Frame;

}

bool HitChecking(std::vector<snakePart> snake)
{
	bool runAgain = true;

	if (snake[0].cordsX > gridSize - 1)
		runAgain = false;
	if (snake[0].cordsY > gridSize - 1)
		runAgain = false;
	if (snake[0].cordsX < 0)
		runAgain = false;
	if (snake[0].cordsY < 0)
		runAgain = false;

	for (int i = 1; i < snake.size(); i++)
	{
		bool isHitX = false;
		bool isHitY = false;

		if (snake[i].cordsX == snake[0].cordsX)
		{
			isHitX = true;
		}

		if (snake[i].cordsY == snake[0].cordsY)
		{
			isHitY = true;
		}

		if (isHitX && isHitY)
		{
			runAgain = false;
			DeadMessage = " = = = = = =   U   K I S S E D   Y O U R   S E L F   = = = = = = \n \n";
		}

	}

	return runAgain;
}



