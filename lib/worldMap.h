#ifndef WORLD_MAP_H
#define WORLD_MAP_H
#define mapWidth 8
#define mapHeight 8
#define mapStartX 1
#define mapStartY 1

static const int worldMap[mapHeight][mapWidth] =
{
    {1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,1},
    {1,0,1,0,0,0,0,1},
    {1,0,1,0,0,0,0,1},
    {1,0,1,1,1,0,1,1},
    {1,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1}
};

#endif