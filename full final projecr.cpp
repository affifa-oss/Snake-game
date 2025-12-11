#include<iostream>
#include<bits/stdc++.h>
#include<conio.h> 
#include<windows.h>

using namespace std;

#define MAX_LENGTH 1000

// Directions
const char DIR_UP = 's';
const char DIR_DOWN = 'a';
const char DIR_LEFT = 'w';
const char DIR_RIGHT = 'd';

int consoleWidth, consoleHeight;

void initScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    
    consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    
    consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    
}

struct Point{
    int xCoord;
    int yCoord;
    Point(){
    }
    Point(int x, int y)
    {
        xCoord = x;
        yCoord = y;
    }
};

class Snake{
    int length;
    char direction;
    
public:
    Point body[MAX_LENGTH];
    Snake(int x, int y)
    {
       length = 1;
       body[0] = Point(x,y);
       direction = DIR_RIGHT;
    }

    int getLength(){
        return length;
    }

    void changeDirection(char newDirection){
        if(newDirection == DIR_UP && direction != DIR_DOWN)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_DOWN && direction != DIR_UP)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_LEFT && direction != DIR_RIGHT)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_RIGHT && direction != DIR_LEFT)
        {
            direction = newDirection;
        }
    }

    bool move(Point food){

        for(int i= length-1;i>0;i--)  // length = 4
        {
            body[i] = body[i-1];
        }

        switch(direction)
        {
            int val;
            case DIR_UP:
                val = body[0].yCoord;
                body[0].yCoord = val-1;
                break;
            case DIR_DOWN:
                val = body[0].yCoord;
                body[0].yCoord = val+1;
                break;
            case DIR_RIGHT:
                val = body[0].xCoord;
                body[0].xCoord = val+1;
                break;
            case DIR_LEFT:
                val = body[0].xCoord;
                body[0].xCoord = val-1;
                break;
        }

        //snake bites itself
        for(int i=1;i<length;i++)
        {
            if(body[0].xCoord == body[i].xCoord && body[0].yCoord == body[i].yCoord)
            {
                return false;
            }
        }

        //snake eats food
        if(food.xCoord == body[0].xCoord && food.yCoord == body[0].yCoord)
        {
            body[length] = Point(body[length-1].xCoord, body[length-1].yCoord);
            length++;
        }

        return true;

    }
};

class Board{
    Snake *snake;
    const char SNAKE_BODY = 219; // ASCII block character for snake body
    Point food;
    const char FOOD = 'O'; // ASCII circle character for food
    int score;
    string playerName;  // Added player name
public:
    Board(){
        getPlayerInfo();  // Added function to get player info
        spawnFood();
        snake = new Snake(10,10);
        score = 0;
    }

    ~Board(){
        delete snake;
    }

    int getScore(){
        return score;
    }

    string getPlayerName(){
        return playerName;
    }

    void getPlayerInfo(){
        cout << "Enter your name: ";
        cin >> playerName;
    }

    void spawnFood(){
        int x = rand() % consoleWidth;
        int y = rand() % consoleHeight;
        food = Point(x, y);
    }

    void displayCurrentScore(){
        gotoxy(consoleWidth/2, 0);
        cout << "Player: " << playerName << " | Current Score: " << score;
    }

    void gotoxy(int x, int y)
    {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
    }

    void draw(){
        system("cls");
        for(int i=0; i<snake->getLength(); i++)
        {
            gotoxy(snake->body[i].xCoord, snake->body[i].yCoord);
            cout << SNAKE_BODY;
        }

        gotoxy(food.xCoord, food.yCoord);
        cout << FOOD;

        displayCurrentScore();
    }

    bool update(){
       bool isAlive = snake->move(food);
       if(isAlive == false)
       {
           return false;
       }

        if(food.xCoord == snake->body[0].xCoord && food.yCoord == snake->body[0].yCoord)
        {
            score++;
            spawnFood();
        }
       return true;
    }

    void getInput(){
        if(kbhit())
        {
            int key = getch();
            if(key == 'w' || key == 'W')
            {
                snake->changeDirection(DIR_UP);
            }
            else if(key == 'a' || key == 'A')
            {
                snake->changeDirection(DIR_LEFT);
            }
            else if(key == 's' || key == 'S')
            {
                snake->changeDirection(DIR_DOWN);
            }
            else if(key == 'd' || key == 'D')
            {
                snake->changeDirection(DIR_RIGHT);
            }
        }
    }

};

int main(){
	system("color E2");
	system("color E2");
    string userName;
    string userPassword;
    int loginAttempt = 0;
    
    while (loginAttempt < 3)
    {
        cout << "Please enter your user name: ";
        cin >> userName;
        cout << "Please enter your user password: ";
        cin >> userPassword;

        if (userName == "Alisha" && userPassword == "alisha123")
        {
            cout << "\t\t\t\t\t\Welcome Alisha!\n\n\n";
            break;
        }
        else if (userName == "Affifa" && userPassword == "affifa123")
        {
            cout << "\t\t\t\t\t\Welcome Affifa!\n\n\n";
            break;
        }
        else
        {
            cout << "Invalid login attempt. Please try again.\n" << '\n';
            loginAttempt++;
        }
    }
    if (loginAttempt == 3)
    {
            cout << "Invalid USER & Password";
            return 0;
    }

    cout <<  "\t\t\t\t\t\Thank you for logging in\n""\t\t\t\t\t\Welcome to Snake Game!!\n\n\n";
    
    srand(time(0));
    initScreen();

    do {
        Board *board = new Board();
        while(board->update())
        {
            board->getInput();
            board->draw();
            Sleep(100);
        }

        system("cls");
        cout << "Game over" << endl;
        cout << "Final score for player " << board->getPlayerName() << " is: " << board->getScore() << endl;

        // Ask the user if they want to play again
        char playAgain;
        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;

        delete board;

        if (playAgain != 'y' && playAgain != 'Y') {
            cout << "Thank you for playing!" << endl;
            break;
        }

    } while (true);

    return 0;
}
