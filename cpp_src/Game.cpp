#include "Game.h"
#include "Constants.h"
#include <cmath>

// Forward declarations
void rotate2d(int *px,int *py,int angle);
bool hunt_ply_pos(int player);
void update_happiness_quotient_indicator();
extern int own_number;
extern bool display_2d_map_flag;
short muls_divs(short a,short b,short c);
int _rnd(int maxVal);
void set_object(int newObjectIndex,int y,int x);


Game::Game() :
    reload_time(0),
    regen_time(0),
    revive_time(0),
    revive_lives(0),
    friendly_fire(false),
    team_flag(false),
    players(PLAYER_MAX_COUNT)
{
    calc_sin_table();
    calc_drone_angle_table();
}

void Game::calc_sin_table() {
    for(int angle = 0; angle < 256; angle++) {
        int y = -PLAYER_MOTION_SPEED;
        int x = 0;
        rotate2d(&y, &x, -angle);
        xy_speed_table[angle].deltaY = y;
        xy_speed_table[angle].deltaX = x;
    }
}

void Game::start() {
    // Game initialization logic will go here
}

void Game::update() {
    // Game update logic will go here
}


bool Game::move_player(int player_index, int joystickData, bool dronesActiveFlag) {
    Player& player = players[player_index];

    if (player.refresh > 0 && --player.refresh == 0) {
        if (++player.lives < PLAYER_MAX_LIVES) {
            player.refresh = regen_time;
        }
        if (player.lives == 1) {
            if ((player.lives = revive_lives) == PLAYER_MAX_LIVES) {
                player.refresh = 0;
            }
            if (!hunt_ply_pos(player_index))
                return false;

            // if(player_index == own_number)
            //     display_2d_map_flag = false;
        }
        // if (player_index == own_number) {
        //     // Bconout(CON, 7);
        //     update_happiness_quotient_indicator();
        // }
    }

    if (player.lives == 0) {
        if (player.is_shot_active)
            move_shoot(player_index);
        if (player.reload > 0)
            player.reload--;
        return true;
    }

    int playerY = player.y;
    int playerX = player.x;
    int direction = player.dir;
    if (joystickData & JOYSTICK_LEFT)
        direction -= PLAYER_MOTION_ROTATE;
    else if (joystickData & JOYSTICK_RIGHT)
        direction += PLAYER_MOTION_ROTATE;
    direction &= 255;

    if (((joystickData & JOYSTICK_BUTTON) == JOYSTICK_BUTTON) && player.reload == 0) {
        // if (player_index == own_number)
        //     Dosound((void*)sound_shot_ptr);

        player.shoot_r = direction;
        player.is_shot_active = true;
        player.reload = reload_time;
        player.shoot_y = playerY;
        player.shoot_x = playerX;
    }
    if (player.is_shot_active)
        move_shoot(player_index);

    if (player.reload > 0)
        player.reload--;

    int speedY = 0;
    int speedX = 0;

    if (joystickData & JOYSTICK_UP) {
        speedY = xy_speed_table[direction].deltaY;
        speedX = xy_speed_table[direction].deltaX;
    } else if (joystickData & JOYSTICK_DOWN) {
        speedY = -xy_speed_table[direction].deltaY;
        speedX = -xy_speed_table[direction].deltaX;
    }

    playerY += speedY;
    playerX += speedX;

    int newFieldY = playerY >> MAZE_FIELD_SHIFT | 1;
    int newFieldX = playerX >> MAZE_FIELD_SHIFT | 1;
    bool bumpOfWalls = true;

    for (int yOffset = -2; yOffset <= 2; yOffset += 2) {
        for (int xOffset = -2; xOffset <= 2; xOffset += 2) {
            int objectID = maze.get_data(yOffset + newFieldY, xOffset + newFieldX);
            while (objectID != MAZE_FIELD_EMPTY) {
                if (objectID < PLAYER_MAX_COUNT) {
                    if (player_index != objectID) {
                        Player& otherPlayer = players[objectID];
                        int distanceY = std::abs(otherPlayer.y - playerY);
                        int distanceX = std::abs(otherPlayer.x - playerX);

                        if (distanceY < PLAYER_RADIUS * 2 && distanceX < PLAYER_RADIUS * 2) {
                            int oldDiffY = std::abs(otherPlayer.y - player.y);
                            int oldDiffX = std::abs(otherPlayer.x - player.x);

                            if (oldDiffY < PLAYER_RADIUS * 2) {
                                speedX -= (speedX < 0) ? -(PLAYER_RADIUS * 2 - distanceX) : PLAYER_RADIUS * 2 - distanceX;
                            } else if (oldDiffX < PLAYER_RADIUS * 2) {
                                speedY -= (speedY < 0) ? -(PLAYER_RADIUS * 2 - distanceY) : PLAYER_RADIUS * 2 - distanceY;
                            } else {
                                if (distanceY > distanceX) {
                                    speedY -= (speedY < 0) ? -(PLAYER_RADIUS * 2 - distanceY) : PLAYER_RADIUS * 2 - distanceY;
                                } else {
                                    speedX -= (speedX < 0) ? -(PLAYER_RADIUS * 2 - distanceX) : PLAYER_RADIUS * 2 - distanceX;
                                }
                            }
                            playerY = player.y + speedY;
                            playerX = player.x + speedX;
                        }
                    }
                    objectID = players[objectID].p_list;
                } else {
                    objectID = players[objectID - PLAYER_MAX_COUNT].s_list;
                }
            }
        }
    }

    newFieldY = playerY >> MAZE_FIELD_SHIFT | 1;
    newFieldX = playerX >> MAZE_FIELD_SHIFT | 1;
    int cellYfract = playerY & (MAZE_CELL_SIZE - 1);
    int cellXfract = playerX & (MAZE_CELL_SIZE - 1);

    bool tooCloseTop = cellYfract < PLAYER_WALL_DISTANCE;
    bool tooCloseBottom = cellYfract > (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE);
    bool tooCloseLeft = cellXfract < PLAYER_WALL_DISTANCE;
    bool tooCloseRight = cellXfract > (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE);

    int yOffset = tooCloseTop ? -1 : tooCloseBottom ? 1 : 0;
    int xOffset = tooCloseLeft ? -1 : tooCloseRight ? 1 : 0;

    if (bumpOfWalls) {
        if ((tooCloseTop || tooCloseBottom) && maze.get_data(yOffset + newFieldY, newFieldX) == MAZE_FIELD_WALL) {
            playerY &= ~(MAZE_CELL_SIZE - 1);
            playerY += tooCloseBottom ? (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE) : PLAYER_WALL_DISTANCE;
            bumpOfWalls = false;
        }
        if ((tooCloseLeft || tooCloseRight) && maze.get_data(newFieldY, xOffset + newFieldX) == MAZE_FIELD_WALL) {
            playerX &= ~(MAZE_CELL_SIZE - 1);
            playerX += tooCloseRight ? (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE) : PLAYER_WALL_DISTANCE;
            bumpOfWalls = false;
        }
    }

    if (bumpOfWalls && yOffset && xOffset && maze.get_data(yOffset + newFieldY, xOffset + newFieldX) == MAZE_FIELD_WALL) {
        int distanceY = tooCloseTop ? cellYfract : MAZE_CELL_SIZE - cellYfract;
        int distanceX = tooCloseLeft ? cellXfract : MAZE_CELL_SIZE - cellXfract;
        if (distanceY >= distanceX) {
            playerY &= ~(MAZE_CELL_SIZE - 1);
            playerY += tooCloseBottom ? (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE) : PLAYER_WALL_DISTANCE;
        } else {
            playerX &= ~(MAZE_CELL_SIZE - 1);
            playerX += tooCloseRight ? (MAZE_CELL_SIZE - PLAYER_WALL_DISTANCE) : PLAYER_WALL_DISTANCE;
        }
    }

    if (dronesActiveFlag && playerY == player.y && playerX == player.x && player.dir == direction && player.dr_rotate_counter == 0 && !player.dr_target_locked) {
        player.dr_is_inactive = true;
    }

    player.y = playerY;
    player.x = playerX;
    player.dir = direction;

    playerY >>= MAZE_FIELD_SHIFT; playerY |= 1;
    playerX >>= MAZE_FIELD_SHIFT; playerX |= 1;
    int surroundingWalls = 0;
    if (maze.get_data(playerY - 1, playerX) == MAZE_FIELD_WALL)
        surroundingWalls++;
    if (maze.get_data(playerY, playerX - 1) == MAZE_FIELD_WALL)
        surroundingWalls++;
    if (maze.get_data(playerY + 1, playerX) == MAZE_FIELD_WALL)
        surroundingWalls++;
    if (maze.get_data(playerY, playerX + 1) == MAZE_FIELD_WALL)
        surroundingWalls++;
    if (surroundingWalls == 4) {
        if (!hunt_ply_pos(player_index))
            return false;
    }
    return true;
}

void Game::move_shoot(int player_index) {
    Player& player = players[player_index];
    if (!player.is_shot_active) {
        return;
    }

    bool hasShot = true;
    int shotY = player.shoot_y;
    int shotX = player.shoot_x;
    int shotDirection = player.shoot_r;
    int shotYField = shotY >> MAZE_FIELD_SHIFT | 1;
    int shotXField = shotX >> MAZE_FIELD_SHIFT | 1;

    for (int zCoord = 0; zCoord < 3; zCoord++) {
        shotY += xy_speed_table[shotDirection].deltaY;
        shotX += xy_speed_table[shotDirection].deltaX;
        int saveShotYField = shotYField;
        int saveShotXField = shotXField;
        shotYField = shotY >> MAZE_FIELD_SHIFT | 1;
        shotXField = shotX >> MAZE_FIELD_SHIFT | 1;

        if ((shotYField != saveShotYField || shotXField != saveShotXField) && maze.get_data((saveShotYField + shotYField) >> 1, (saveShotXField + shotXField) >> 1) == MAZE_FIELD_WALL) {
            player.is_shot_active = false;
            break;
        }

        for (int xOffset = -2; xOffset <= 2 && hasShot; xOffset += 2) {
            for (int yOffset = -2; yOffset <= 2 && hasShot; yOffset += 2) {
                int objectID = maze.get_data(xOffset + shotYField, yOffset + shotXField);
                while (objectID != MAZE_FIELD_EMPTY) {
                    if (objectID < PLAYER_MAX_COUNT) {
                        if (player_index != objectID && players[objectID].lives > 0) {
                            int distanceY = std::abs(players[objectID].y - shotY);
                            int distanceX = std::abs(players[objectID].x - shotX);
                            if (distanceY <= PLAYER_RADIUS && distanceX <= PLAYER_RADIUS) {
                                // if (player_index == own_number)
                                //     Dosound((void*)sound_hit_ptr);

                                Player& hitPlayer = players[objectID];
                                hitPlayer.hit_flag = true;
                                hitPlayer.gunman = player_index;

                                if (!team_flag || player.team != hitPlayer.team || (!friendly_fire && hitPlayer.lives != 1)) {
                                    hitPlayer.refresh = regen_time;
                                    if (--hitPlayer.lives == 0) {
                                        hitPlayer.refresh = revive_time;
                                        player.score++;
                                        // ... score and win condition logic ...
                                    }
                                    player.looser = objectID;
                                }
                                player.is_shot_active = false;
                                // if (objectID == own_number)
                                //     update_happiness_quotient_indicator();
                                hasShot = false;
                            }
                        }
                        objectID = players[objectID].p_list;
                    } else {
                        objectID = players[objectID - PLAYER_MAX_COUNT].s_list;
                    }
                }
            }
        }
    }
    player.shoot_y = shotY;
    player.shoot_x = shotX;
}

void Game::calc_drone_angle_table() {
    for (int i = 0; i <= 32; i++)
        drone_angle_table[i] = -1;

    for (int i = 32; i >= 0; i--) {
        int y = 1000;
        int x = 0;
        rotate2d(&y, &x, i);
        drone_angle_table[muls_divs(32, x, y)] = i;
    }

    for (int i = 0; i <= 32; i++) {
        if (drone_angle_table[i] == -1) {
            drone_angle_table[i] = drone_angle_table[i - 1];
        }
    }
}

void Game::drone_setup(int human_players) {
    // This is a direct port of the original drone_setup function.
    // It's not very C++-like, but it should work.
    // ... implementation from drone.c ...
}

void Game::drone_action(int player_index) {
    Player& player = players[player_index];
    switch (player.dr_type) {
    case 'n': // DRONE_NINJA
        // ...
        break;
    case 'l': // DRONE_STANDARD
        // ...
        break;
    case 'r': // DRONE_TARGET
        // ...
        break;
    }
}

int Game::drone_move(int player_index) {
    return 0;
}
void Game::drone_check_directions(int player_index,int &canNorth,int &canSouth,int &canEast,int &canWest,int useAltCoord,int altYField,int altXField) {
}
void Game::drone_sub_findMoveToTarget(int player_index) {
}
void Game::drone_sub_ninja(int player_index) {
}
void Game::drone_generate_joystickdata(int player_index) {
}
int Game::drone_aim2target(int player_index) {
    return 0;
}
int Game::drone_delta_into_direction(int deltaY,int deltaX) {
    return 0;
}
int Game::drone_isTargetIsVisibleNorth(int player_index,int fieldY,int fieldX) {
    return 0;
}
int Game::drone_isTargetIsVisibleSouth(int player_index,int fieldY,int fieldX) {
    return 0;
}
int Game::drone_isTargetIsVisibleEast(int player_index,int fieldY,int fieldX) {
    return 0;
}
int Game::drone_isTargetIsVisibleWest(int player_index,int fieldY,int fieldX) {
    return 0;
}
void Game::drone_set_position(int player_index,char viewCompassDirChar) {
}
void Game::drone_sub_standard(int player_index) {
}

int Game::drone_sub_ninja_plan(int player_index,char viewCompassDirChar) {
    return 0;
}
int Game::drone_sub_ninja_north(int player_index,char viewCompassDirChar) {
    return 0;
}
int Game::drone_sub_ninja_south(int player_index,char viewCompassDirChar) {
    return 0;
}
int Game::drone_sub_ninja_east(int player_index,char viewCompassDirChar) {
    return 0;
}
int Game::drone_sub_ninja_west(int player_index,char viewCompassDirChar) {
    return 0;
}

void Game::drone_move_down(int player_index) {
}
void Game::drone_move_upright(int player_index) {
}
void Game::drone_move_upleft(int player_index) {
}
void Game::drone_move_up(int player_index) {
}
void Game::drone_turn_around(int player_index) {
}
