#include "Maze.h"

Maze::Maze() :
    data(MAZE_MAX_SIZE * MAZE_MAX_SIZE),
    size(0)
{
}

char Maze::get_data(int y, int x) const {
    return data[y * MAZE_MAX_SIZE + x];
}

void Maze::set_data(int y, int x, char value) {
    data[y * MAZE_MAX_SIZE + x] = value;
}

int Maze::get_size() const {
    return size;
}

void Maze::set_size(int new_size) {
    size = new_size;
}
