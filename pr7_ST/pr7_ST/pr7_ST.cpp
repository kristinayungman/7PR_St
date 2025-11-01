// pr7_ST.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
#include <Windows.h>
#include <iostream>
#include <conio.h>

using namespace std;

struct SnakeTelo
{
    int x; 
    int y; 
    SnakeTelo* next; 
};

class Snake
{
public:
    SnakeTelo* head;
    SnakeTelo* tail;

    Snake()
    {
        head = NULL;
        tail = NULL;
    }

    void StartSpisok(int x, int y)
    {
        SnakeTelo* newTelo = new SnakeTelo;
        newTelo->x = x;
        newTelo->y = y;
        newTelo->next = NULL;

        if (head == NULL)
        {
            head = newTelo;
            tail = newTelo;
        }
        else
        {
            newTelo->next = head;
            head = newTelo;
        }
    }
    void RemoveLast()
    {
        if (head == NULL) return;
        if (head == tail)
        {
            delete head;
            head = NULL;
            tail = NULL;
            return;
        }
        SnakeTelo* current = head;
        while (current->next != tail)
        {
            current = current->next;
        }
        delete tail;
        tail = current;
        tail->next = NULL;
    }
    void Move(int moveX, int moveY, bool eatFood = false)
    {
        int newX = head->x + moveX;
        int newY = head->y + moveY;
        StartSpisok(newX, newY);
        if (!eatFood)
        {
            RemoveLast();
        }
    }
    SnakeTelo* GetHead()
    {
        return head;
    }
    
};

int main()
{
    setlocale(0, "rus");

    Snake mySnake;

    mySnake.StartSpisok(10, 10);
    int foodX = 5;
    int foodY = 5;

    int chet = 0;

    int napravX = 1; 
    int napravY = 0;

    bool rost = false;

    while (true)
    {
        system("cls");

        for (int i = 0; i < 20; i++) 
        {
            for (int j = 0; j < 20; j++) 
            {
                if (i == 0 || i == 19 || j == 0 || j == 19)
                {
                    cout << "1 ";
                }
                else if (j == foodX && i == foodY)
                {
                    cout << "E ";
                }
                else
                {
                    bool foundSnake = false;
                    SnakeTelo* current = mySnake.GetHead();

                    while (current != NULL)
                    {
                        if (current->x == j && current->y == i)
                        {
                            foundSnake = true;
                            break;
                        }
                        current = current->next;
                    }

                    if (foundSnake)
                    {
                        if (current == mySnake.GetHead())
                            cout << "O ";
                        else
                            cout << "o ";
                    }
                    else
                    {
                        cout << ". ";
                    }
                }
            }
            cout << endl;
        }
        cout << "Счет: " << chet << endl;

        cout << "Управление: 8-Вверх, 2-Вниз, 4-Влево, 6-Вправо, 5-Выход" << endl;

        if (_kbhit()) 
        {
            int key = _getch(); 

            if (key == '8' && napravY != 1)
            {
                napravX = 0;
                napravY = -1;
            }
            else if (key == '2' && napravY != -1)
            {
                napravX = 0;
                napravY = 1;
            }
            else if (key == '4' && napravX != 1)
            {
                napravX = -1;
                napravY = 0;
            }
            else if (key == '6' && napravX != -1)
            {
                napravX = 1;
                napravY = 0;
            }
            else if (key == '5')
            {
                cout << "Выход из игры" << endl;
                break;
            }
        }

        mySnake.Move(napravX, napravY, rost);
        rost = false;

        if (mySnake.GetHead()->x == foodX && mySnake.GetHead()->y == foodY)
        {
            chet++;
            rost = true;

            foodX = rand() % 18 + 1;
            foodY = rand() % 18 + 1;

        }

        if (mySnake.GetHead()->x <= 0 || mySnake.GetHead()->x >= 19 ||
            mySnake.GetHead()->y <= 0 || mySnake.GetHead()->y >= 19)
        {
            cout << "Столкнулись со стеной" << endl;
            break;
        }

        Sleep(300);
    }

    cout << "Конец игры.счет: " << chet << endl;

    return 0;
}