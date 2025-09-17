#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

const int PLAYER_MAX_COUNT = 16;

class Player {
public:
    int y;
    int x;
    int dir;
    int lives;
    int refresh;
    bool hit_flag;
    int reload;
    int score;
    int gunman;
    int looser;
    int team;

    // Drone-specific members
    char dr_type;
    int dr_rotate_counter;
    int dr_up_rotation_counter;
    int dr_joystick;
    bool dr_is_inactive;
    std::vector<int> dr_dir;
    struct {
        int y;
        int x;
    } dr_field[6];
    int dr_field_index;
    int dr_field_reset_timer;
    bool dr_target_locked;
    int dr_fire_direction;
    std::vector<int> dr_human_enemies;
    int dr_current_target;
    int dr_permanent_target;

    // Linked list for objects in the same maze field
    int p_list;

    // Shot data
    int shoot_y;
    int shoot_x;
    int shoot_r;
    bool is_shot_active;
    int s_list;

    Player();
};

#endif // PLAYER_H
