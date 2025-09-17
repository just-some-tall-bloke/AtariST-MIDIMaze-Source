#ifndef RENDERER_H
#define RENDERER_H

#include <vector>

class Renderer {
public:
    Renderer();
    void render();

    void clear_draw_list();
    void to_draw_list(int type,int sprite_wallcolor,int x,int h_shadowOffset,int x2_size,int h2_color);
    void draw_list();
    void calc_yx_to_xh(int &pinY_outX,int &pinX_outH);
    void draw_maze_calc_viewmatrix(int microY,int microX,int minYOffset,int minXOffset,int maxYOffset,int maxXOffset,int isFlipped,int dir);
    bool draw_mazes_set_wall(int y1p,int x1p,int y2p,int x2p,int color,int leftRightFlag);
    void init_faces_shapes();

private:
    void draw_vline(int x,int h);
    void draw_wall(int x1,int h1,int x2,int h2,int color);
    void draw_shape(int x,int size,int sprite,int shadowOffset,int color);

    void objecttable_clear();
    bool objecttable_set_wall(int x1,int h1,int x2,int h2,int color,int leftRightFlag);
    bool objecttable_check_if_hidden(int xleft,int xright);
    bool objecttable_check_view_fully_covered();
    void objecttable_add(int xleft,int xright);
    int objecttable_search(int x1,int startIndex,bool &foundFlag);
    void objecttable_shift_table(int lowerIndex,int upperIndex);
    bool draw_mazes_clip_wall(int &py1,int &px1,int &py2,int &px2);
    bool draw_mazes_wall_intersection(int y1,int x1,int y2,int x2,int slope,int &py,int &px);
    bool draw_mazes_check_order(int y1,int x1,int y2,int x2,int y3,int x3);
    void init_faces_shapes_bw();
    void image_double_width(unsigned short *imgPtr,long wordCount);


    struct DrawElement {
        int type;
        int sprite_wallcolor;
        int x;
        int h_shadowOffset;
        int x2_size;
        int h2_color;
    };
    std::vector<DrawElement> draw_elem_list;

    struct ViewMatrixDelta {
        int deltaY;
        int deltaX;
    };
    ViewMatrixDelta viewmatrix_delta[9][17];

    struct ObjectTableEntry {
        short xleft;
        short xright;
    };
    std::vector<ObjectTableEntry> table_list;
};

#endif // RENDERER_H
