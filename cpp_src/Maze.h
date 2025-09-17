#ifndef MAZE_H
#define MAZE_H

#include <vector>

const int MAZE_MAX_SIZE = 64;

class Maze {
public:
    Maze();
    char get_data(int y, int x) const;
    void set_data(int y, int x, char value);
    int get_size() const;
    void set_size(int size);

private:
    std::vector<char> data;
    int size;
};

#endif // MAZE_H
