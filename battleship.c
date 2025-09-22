# -*- coding: utf-8 -*-
"""
Created on Tue Jan 23 12:53:10 2024

@author: lucas
"""

#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// milton bradley version of battleship
//structs for ship
int sizes[5] = {2, 3, 3, 4, 5};
string names[5] = {"Destroyer", "Cruiser", "Submarine", "Battleship", "Carrier" };

//struct for board
typedef struct
{
    int water[10][10]; /* 0: unknown; 1: boat; 2: hit; 3: water */
}
board;

enum
{
    UNKNOWN,
    BOAT,
    HIT,
    WATER
};
board playerboard[2];

board targetboard[2];
int hits[2];


//functions
//sets up the board and prompts user for boats
void setup(void);
//draws the board
void draw(board my_board);

//player (n)'s turn
bool turn(int nplayer);

// clears board
void clear(void);
//appears once player makes move and other board dissappears


int main(void)
{
    while(true)
    {
        printf("WELCOME TO BATTLESHIP!\n");
        //draws initial board
//        draw_board();
                //prompts user to set up board
        setup();
        clear();
        while(true)
        {
            for (int nplayer = 0; nplayer < 2; nplayer++)
            {
                if (turn(nplayer) == true)
                {
                    hits[nplayer] = hits[nplayer] + 1;
                    if (hits[nplayer] == 17)
                    {
                        printf("PLAYER %i WON THE GAME! \n", nplayer);
                        exit(0);
                    }
                }
            }
        }
    }
}
void setup(void)
{
    int row = 0;
    int column = 0;
    int orientation;
    for (int nplayer = 0; nplayer <= 1; nplayer++)
    {
        printf("PLAYER %i SET UP YOUR BOARD\n", nplayer);

        int numships = 0;
        for (int i = 0; i <= 4; i++)
        {

            while(true)
            {
                row = 10;
                column = 10;
                orientation = 10;
                printf("NEW SHIP: %s (%i squares)\n", names[i], sizes[i]);
                while (row < 0 || row > 9)
                {
                    row = get_int("ENTER TOP-LEFT ROW COORDINATE(0-9): \n");
                }
                while (column < 0 || column > 9)
                {
                    column = get_int("ENTER TOP-LEFT COLUMN COORDINATE(0-9): \n");
                }
                while (orientation != 0 && orientation != 1)
                {
                    orientation = get_int("ENTER ORIENTATION (0 - horizontal / 1 - vertical)\n");
                }
            //validation if boats aren't overlapping or outside of board


                if (orientation == 1)
                {
                    if (row + sizes[i] > 9)
                    {
                        printf("ERROR: POSITION OUT OF BOUNDS\n");
                        continue;
                    }
                }
                else
                {
                    if (column + sizes[i] > 9)
                    {
                        printf("ERROR: POSITION OUT OF BOUNDS\n");
                        continue;
                    }
                }

                // validation if boats are overlapping
                bool occupied = false;
                for(int k = 0; k < sizes[i]; k++)
                {
                    if (orientation == 1)
                    {
                        if (playerboard[nplayer].water[row + k][column] == 1)
                        {
                            occupied = true;
                        }
                    }
                    else
                    {
                        if (playerboard[nplayer].water[row][column + k] == 1)
                        {
                            occupied = true;
                        }
                    }
                }
                if(occupied)
                {
                    printf("THIS POSITION IS ALREADY OCCUPIED\n");
                    continue;
                }
                break;
            }


            for(int k = 0; k < sizes[i]; k++)
            {
                if (orientation == 1)
                {
                    playerboard[nplayer].water[row + k][column] = BOAT;
                }
                else
                {
                    playerboard[nplayer].water[row][column + k] = BOAT;
                }
            }
            draw (playerboard[nplayer]);
        }


    }
}
void draw(board my_board)
{
    for (int i = 0; i <= 9; i++)
    {
        for (int j = 0; j <= 9; j++)
        {
            if (my_board.water[i][j] == UNKNOWN)
            {
                printf(" .");
            }
            //hits(we need the hit function)
            if (my_board.water[i][j] == HIT)
            {
                printf(" H");
            }
            if (my_board.water[i][j] == BOAT)
            {
                printf(" #");
            }
            if (my_board.water[i][j] == HIT)
            {
                printf(" H");
            }
            if (my_board.water[i][j] == WATER)
            {
                printf(" O");
            }
        }
        printf("\n");
    }
}

bool turn(int nplayer)
{
    printf("PLAYER BOARD\n");
    draw (playerboard[nplayer]);
    printf("TARGET BOARD\n");
    draw (targetboard[nplayer]);

    int row_shotcoord = 10;
    int column_shotcoord = 10;
    while (row_shotcoord < 0 || row_shotcoord > 9)
    {
        row_shotcoord = get_int("ENTER ROW SHOT COORDINATES: \n");
    }
    while (column_shotcoord < 0 || column_shotcoord > 9)
    {
        column_shotcoord = get_int("ENTER COLUMN SHOT COORDINATES: \n");
    }
    if (playerboard[1 - nplayer].water[row_shotcoord][column_shotcoord] == BOAT)
    {
        playerboard[1 - nplayer].water[row_shotcoord][column_shotcoord] = HIT;
        targetboard[nplayer].water[row_shotcoord][column_shotcoord] = HIT;
        printf("YOU HIT A BOAT!\n");
        return true;
    }
    playerboard[1 - nplayer].water[row_shotcoord][column_shotcoord] = WATER;
    targetboard[nplayer].water[row_shotcoord][column_shotcoord] = WATER;
    printf("YOU MISSED!\n");
    return false;
}

//from game of fifteen
void clear(void)
{
    printf("\033[2J");
    printf("\033[%d;%dH", 0, 0);
}