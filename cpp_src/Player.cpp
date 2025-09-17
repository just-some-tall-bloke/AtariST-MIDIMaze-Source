#include "Player.h"

Player::Player() :
    y(0),
    x(0),
    dir(0),
    lives(0),
    refresh(0),
    hit_flag(false),
    reload(0),
    score(0),
    gunman(-1),
    looser(-1),
    team(0),
    dr_type(0),
    dr_rotate_counter(0),
    dr_up_rotation_counter(0),
    dr_joystick(0),
    dr_is_inactive(false),
    dr_dir(6),
    dr_field_index(0),
    dr_field_reset_timer(0),
    dr_target_locked(false),
    dr_fire_direction(0),
    dr_human_enemies(PLAYER_MAX_COUNT + 2),
    dr_current_target(-1),
    dr_permanent_target(-1),
    p_list(-1),
    shoot_y(0),
    shoot_x(0),
    shoot_r(0),
    is_shot_active(false),
    s_list(-1)
{
    for (int i = 0; i < 6; ++i) {
        dr_field[i].y = 0;
        dr_field[i].x = 0;
    }
}
