#ifndef CONSTANTS_H
#define CONSTANTS_H

const int PLAYER_MAX_LIVES = 3;
const int PLAYER_RADIUS = 48;
const int PLAYER_WALL_DISTANCE = 65;
const int MAZE_CELL_SIZE = 256;
const int MAZE_FIELD_SHIFT = 7;
const int PLAYER_MOTION_ROTATE = 8;
const int PLAYER_MOTION_SPEED = 32;

const int JOYSTICK_UP = 0x01;
const int JOYSTICK_DOWN = 0x02;
const int JOYSTICK_LEFT = 0x04;
const int JOYSTICK_RIGHT = 0x08;
const int JOYSTICK_BUTTON = 0x10;

const int MAZE_FIELD_EMPTY = -1;
const int MAZE_FIELD_WALL = 1;

#endif // CONSTANTS_H
