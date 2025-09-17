#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Maze.h"
#include <vector>

#include "Constants.h"

class Game {
public:
    Game();
    void start();
    void update();

    bool move_player(int player_index, int joystick_data, bool drones_active_flag);
    void move_shoot(int player_index);
    void drone_setup(int human_players);
    void drone_action(int player_index);
    void calc_drone_angle_table();

    short reload_time;
    short regen_time;
    short revive_time;
    short revive_lives;
    bool friendly_fire;
    bool team_flag;

    std::vector<Player> players;
    Maze maze;

private:
    void calc_sin_table();

    // Drone methods
    int drone_move(int player);
    void drone_check_directions(int player,int &canNorth,int &canSouth,int &canEast,int &canWest,int useAltCoord,int altYField,int altXField);
    void drone_sub_findMoveToTarget(int player);
    void drone_sub_ninja(int player);
    void drone_generate_joystickdata(int player);
    int drone_aim2target(int player);
    int drone_delta_into_direction(int deltaY,int deltaX);
    int drone_isTargetIsVisibleNorth(int player,int fieldY,int fieldX);
    int drone_isTargetIsVisibleSouth(int player,int fieldY,int fieldX);
    int drone_isTargetIsVisibleEast(int player,int fieldY,int fieldX);
    int drone_isTargetIsVisibleWest(int player,int fieldY,int fieldX);
    void drone_set_position(int player,char viewCompassDirChar);
    void drone_sub_standard(int player);

    int drone_sub_ninja_plan(int player,char viewCompassDirChar);
    int drone_sub_ninja_north(int player,char viewCompassDirChar);
    int drone_sub_ninja_south(int player,char viewCompassDirChar);
    int drone_sub_ninja_east(int player,char viewCompassDirChar);
    int drone_sub_ninja_west(int player,char viewCompassDirChar);

    void drone_move_down(int player);
    void drone_move_upright(int player);
    void drone_move_upleft(int player);
    void drone_move_up(int player);
    void drone_turn_around(int player);


    struct XY_SPEED_TABLE {
        int deltaY;
        int deltaX;
    };
    XY_SPEED_TABLE xy_speed_table[256];
    short drone_angle_table[33];

    // Drone state variables
    int drone_needs2GoSouth;
    int drone_needs2GoWest;
    int drone_can_east;
    int drone_can_north;
    int drone_can_south;
    int drone_needs2GoEast;
    int drone_can_west;
    int drone_needs2GoNorth;

public:
    int active_drones_by_type[3];
    short player_joy_table[PLAYER_MAX_COUNT];


};

#endif // GAME_H
