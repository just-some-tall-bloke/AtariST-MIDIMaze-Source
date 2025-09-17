#include "Renderer.h"
#include "Constants.h"
#include <algorithm>

// Forward declarations
void blit_clear_window_bw();
void blit_clear_window_color();
void switch_screens();
void blit_draw_vline_bw(int y1,int y2,int x,int col);
void blit_draw_vline_color(int y1,int y2,int x,int col);
void blit_fill_box_bw_double(int x1,int y1,int x2,int y2,int col);
void blit_fill_box_color(int x1,int y1,int x2,int y2,int col);
void blit_draw_hline_bw_double(int x1,int x2,int y,int col);
void blit_draw_hline_color(int x1,int x2,int y,int col);
void blit_draw_shape_bw(int x,int y,const unsigned short *imageMask,int widthInWords,int height,const unsigned short *ditherTable);
void blit_draw_shape_color(int x,int y,const unsigned short *imageMask,int widthInWords,int height, void* colFuncPtr);
void rotate2d(int *px,int *py,int angle);
short muls_divs(short a,short b,short c);

extern short screen_rez;
extern short viewscreen_hcenter;
extern short viewscreen_halfwidth;
extern short viewscreen_sky_height;
extern short viewscreen_floor_height;
extern short viewscreen_cell_pixels;
extern unsigned short* shape_ball_ptr;
extern unsigned short* shape_face_ptr;
extern short shape_image_shadowHeight[];
extern short draw_shape_shadowImageOffset[];
extern short draw_shape_bodyImageOffset[];
extern long draw_shape_faceImageOffset[];
extern short draw_shape_bodyHeight[];
extern unsigned short draw_shadow_img[];
extern short color_cnv_back[];
extern short color_cnv_frame[];
extern const unsigned short *bw_fillpattern_table[];
extern void* col_setcolor_jumptable[];

const int BODY_SHAPE_COUNT = 24;
const int FACE_COUNT = 20;
const int BODY_SHADOW_BITMAPSIZE = 376;
const int BODY_SHAPE_BITMAPSIZE = 1586;


Renderer::Renderer() {
}

void Renderer::render() {
    // This is a placeholder. The actual rendering will be initiated from the main game loop.
}

void Renderer::clear_draw_list() {
    draw_elem_list.clear();
}

void Renderer::to_draw_list(int type, int sprite_wallcolor, int x, int h_shadowOffset, int x2_size, int h2_color) {
    draw_elem_list.push_back({type, sprite_wallcolor, x, h_shadowOffset, x2_size, h2_color});
}

void Renderer::draw_list() {
    static short wand_farb_tab[2] = { 1, 6 }; // COLOR_MAGNESIUM_INDEX, COLOR_ALUMINIUM_INDEX

    if(screen_rez) {
        wand_farb_tab[0] = 1; // COLOR_MAGNESIUM_INDEX
        wand_farb_tab[1] = 1; // COLOR_MAGNESIUM_INDEX
    }

    if(screen_rez) {
        blit_clear_window_bw();
    } else {
        blit_clear_window_color();
    }

    for (int i = draw_elem_list.size() - 1; i >= 0; --i) {
        const auto& elem = draw_elem_list[i];
        if (elem.type == 1) { // DRAW_TYPE_WALL
            draw_wall(elem.x, elem.h_shadowOffset, elem.x2_size, elem.h2_color, wand_farb_tab[elem.sprite_wallcolor]);
            draw_vline(elem.x, elem.h_shadowOffset);
            draw_vline(elem.x2_size, elem.h2_color);
        } else if (elem.type == 2) { // DRAW_TYPE_PLAYER
            draw_shape(elem.x, elem.x2_size, elem.sprite_wallcolor, elem.h_shadowOffset, elem.h2_color);
        } else if (elem.type == 3) { // DRAW_TYPE_SHOT
            draw_shape(elem.x, elem.x2_size, 10, elem.h_shadowOffset, elem.h2_color); // BODY_SHAPE_BACK_VIEW
        }
    }
    switch_screens();
}

void Renderer::draw_vline(int x, int h) {
    if(viewscreen_hcenter-viewscreen_halfwidth >= x || viewscreen_hcenter+viewscreen_halfwidth-1 <= x) return;
    if(h > viewscreen_floor_height) h = viewscreen_floor_height;

    if(screen_rez) {
        blit_draw_vline_bw(viewscreen_sky_height-h, viewscreen_sky_height+h, x, 0); // COLOR_BLACK_INDEX
    } else {
        blit_draw_vline_color(viewscreen_sky_height-h, viewscreen_sky_height+h, x, 0); // COLOR_BLACK_INDEX
    }
}

void Renderer::draw_wall(int x1, int h1, int x2, int h2, int color) {
    if(screen_rez) {
        h1 >>= 1;
        h2 >>= 1;
    }

    if(h1 > h2) {
        std::swap(h1, h2);
        std::swap(x1, x2);
    }

    if(x1 == 160) x1--;
    if(x2 == 160) x2--;

    if(h1 > 50) h1 = 50;

    if(screen_rez) {
        blit_fill_box_bw_double(x1, 50-h1, x2, h1+50, color);
    } else {
        blit_fill_box_color(x1, 50-h1, x2, h1+50, color);
    }

    if(h2==h1) return;

    int slope = (x2 - x1) * 16 / (h2-h1);
    int endX = x1 * 16 + (slope>>1) + 8;
    while(++h1 <= h2) {
        if(h1 > 50) break;
        int xe = endX >> 4;
        if(screen_rez) {
            blit_draw_hline_bw_double(x2, xe, 50-h1, color);
            blit_draw_hline_bw_double(x2, xe, h1+50, color);
        } else {
            blit_draw_hline_color(x2, xe, 50-h1, color);
            blit_draw_hline_color(x2, xe, h1+50, color);
        }
        endX += slope;
    }
}

void Renderer::calc_yx_to_xh(int &pinY_outX, int &pinX_outH) {
    int newX = muls_divs(pinX_outH, viewscreen_halfwidth, pinY_outX);
    int newH = viewscreen_cell_pixels * MAZE_CELL_SIZE / pinY_outX;
    pinY_outX = -newX+viewscreen_hcenter;
    pinX_outH = -newH;
}

void Renderer::draw_maze_calc_viewmatrix(int microY,int microX,int minYOffset,int minXOffset,int maxYOffset,int maxXOffset,int isFlipped,int dir) {
    viewmatrix_delta[0][0].deltaY = minYOffset-microY;
    viewmatrix_delta[0][0].deltaX = minXOffset-microX;
    viewmatrix_delta[8][16].deltaY = maxYOffset-microY;
    viewmatrix_delta[8][16].deltaX = maxXOffset-microX;
    if(!isFlipped) {
        viewmatrix_delta[8][0].deltaY = maxYOffset-microY;
        viewmatrix_delta[8][0].deltaX = minXOffset-microX;
        viewmatrix_delta[0][16].deltaY = minYOffset-microY;
        viewmatrix_delta[0][16].deltaX = maxXOffset-microX;
    } else {
        viewmatrix_delta[8][0].deltaY = minYOffset-microY;
        viewmatrix_delta[8][0].deltaX = maxXOffset-microX;
        viewmatrix_delta[0][16].deltaY = maxYOffset-microY;
        viewmatrix_delta[0][16].deltaX = minXOffset-microX;
    }

    rotate2d(&viewmatrix_delta[0][0].deltaY, &viewmatrix_delta[0][0].deltaX, dir);
    rotate2d(&viewmatrix_delta[8][0].deltaY, &viewmatrix_delta[8][0].deltaX, dir);
    rotate2d(&viewmatrix_delta[0][16].deltaY, &viewmatrix_delta[0][16].deltaX, dir);
    rotate2d(&viewmatrix_delta[8][16].deltaY, &viewmatrix_delta[8][16].deltaX, dir);

    for(int i = 8; i; i >>= 1) {
        for(int j = i; j < 16; j += i+i) {
            viewmatrix_delta[0][j].deltaY = (viewmatrix_delta[0][j-i].deltaY+viewmatrix_delta[0][j+i].deltaY)>>1;
            viewmatrix_delta[0][j].deltaX = (viewmatrix_delta[0][j-i].deltaX+viewmatrix_delta[0][j+i].deltaX)>>1;
            viewmatrix_delta[8][j].deltaY = (viewmatrix_delta[8][j-i].deltaY+viewmatrix_delta[8][j+i].deltaY)>>1;
            viewmatrix_delta[8][j].deltaX = (viewmatrix_delta[8][j-i].deltaX+viewmatrix_delta[8][j+i].deltaX)>>1;
        }
    }
    for(int j = 0; j <= 16; j++) {
        for(int j2 = 4; j2; j2 >>= 1) {
            for(int k = j2; k < 8; k += j2+j2) {
                viewmatrix_delta[k][j].deltaY = (viewmatrix_delta[k-j2][j].deltaY+viewmatrix_delta[k+j2][j].deltaY)>>1;
                viewmatrix_delta[k][j].deltaX = (viewmatrix_delta[k-j2][j].deltaX+viewmatrix_delta[k+j2][j].deltaX)>>1;
            }
        }
    }
}

bool Renderer::draw_mazes_set_wall(int y1p,int x1p,int y2p,int x2p,int color,int leftRightFlag) {
    int y1 = viewmatrix_delta[y1p][x1p].deltaY;
    int x1 = viewmatrix_delta[y1p][x1p].deltaX;
    int y2 = viewmatrix_delta[y2p][x2p].deltaY;
    int x2 = viewmatrix_delta[y2p][x2p].deltaX;
    if(draw_mazes_clip_wall(y1, x1, y2, x2)) {
        calc_yx_to_xh(y1, x1);
        calc_yx_to_xh(y2, x2);
        return objecttable_set_wall(y1, x1, y2, x2, color, leftRightFlag);
    }
    return true;
}

void Renderer::objecttable_clear() {
    table_list.clear();
}

bool Renderer::objecttable_set_wall(int x1,int h1,int x2,int h2,int color,int leftRightFlag) {
    int xleft = std::min(x1, x2);
    int xright = std::max(x1, x2);

    if(leftRightFlag) {
        if(objecttable_check_if_hidden(0, xright))
            return true;
    } else {
        if(objecttable_check_if_hidden(xleft, viewscreen_hcenter+viewscreen_halfwidth))
            return true;
    }

    if(!objecttable_check_if_hidden(xleft, xright)) {
        objecttable_add(xleft, xright);
        to_draw_list(1, color, x1, h1, x2, h2); // DRAW_TYPE_WALL
    }
    return false;
}

bool Renderer::objecttable_check_if_hidden(int xleft,int xright) {
    int fullWidth = viewscreen_hcenter+viewscreen_halfwidth-1;

    if(xright < 0) return true;
    if(xleft > fullWidth) return true;

    if(xleft < 0) xleft = 0;
    if(xright > fullWidth) xright = fullWidth;

    for(const auto& entry : table_list) {
        if(entry.xleft <= xleft && entry.xright >= xright) {
            return true;
        }
    }
    return false;
}

bool Renderer::objecttable_check_view_fully_covered() {
    return table_list.size() == 1 && table_list[0].xleft == 0 && viewscreen_hcenter+viewscreen_halfwidth == table_list[0].xright;
}

void Renderer::objecttable_add(int xleft,int xright) {
    bool foundxleftFlag, foundxrightFlag;
    int xleftIndex = objecttable_search(xleft, 0, foundxleftFlag);
    int xrightIndex = objecttable_search(xright, xleftIndex, foundxrightFlag);

    int newxleft = foundxleftFlag ? table_list[xleftIndex].xleft : xleft;
    int newxright;

    if(foundxrightFlag) {
        newxright = table_list[xrightIndex].xright;
        objecttable_shift_table(xleftIndex, xrightIndex-1);
    } else {
        newxright = xright;
        objecttable_shift_table(xleftIndex+1, xrightIndex-1);
    }
    table_list[xleftIndex].xleft = newxleft;
    table_list[xleftIndex].xright = newxright;
}

int Renderer::objecttable_search(int x1,int startIndex,bool &foundFlag) {
    foundFlag = false;
    for(size_t i = startIndex; i < table_list.size(); i++) {
        if(table_list[i].xleft > x1) break;
        if(table_list[i].xright >= x1) {
            foundFlag = true;
            return i;
        }
    }
    return table_list.size();
}

void Renderer::objecttable_shift_table(int lowerIndex,int upperIndex) {
    int width = upperIndex-lowerIndex+1;
    if(width > 0) {
        table_list.erase(table_list.begin() + lowerIndex, table_list.begin() + upperIndex + 1);
    } else if (width < 0) {
        table_list.insert(table_list.begin() + lowerIndex, {});
    }
}

bool Renderer::draw_mazes_clip_wall(int &py1,int &px1,int &py2,int &px2) {
    bool xy1InViewFlag = (px1 >= 0) ? py1 < -px1 : py1 < px1;
    bool xy2InViewFlag = (px2 >= 0) ? py2 < -px2 : py2 < px2;
    if(xy1InViewFlag && xy2InViewFlag)
        return true;

    if(!xy1InViewFlag && !xy2InViewFlag) {
        if(px1 * px2 >= 0)
            return false;

        int y, x;
        if(draw_mazes_wall_intersection(py1, px1, py2, px2, 0, y, x)) {
            if(y >= 0)
                return false;

            if(px1 > px2) {
                std::swap(py1, py2);
                std::swap(px1, px2);
            }
            if(draw_mazes_wall_intersection(py1, px1, py2, px2, 1, y, x)) {
                py1 = y;
                px1 = x;
            }
            if(draw_mazes_wall_intersection(py1, px1, py2, px2, -1, y, x)) {
                py2 = y;
                px2 = x;
            }
            return true;
        }
        return false;
    }

    if(xy2InViewFlag) {
        std::swap(py1, py2);
        std::swap(px1, px2);
    }

    int y, x;
    if(draw_mazes_wall_intersection(py1, px1, py2, px2, 1, y, x) && draw_mazes_check_order(py1, px1, y, x, py2, px2)) {
        py2 = y;
        px2 = x;
    }
    if(draw_mazes_wall_intersection(py1, px1, py2, px2, -1, y, x) && draw_mazes_check_order(py1, px1, y, x, py2, px2)) {
        py2 = y;
        px2 = x;
    }
    return true;
}

bool Renderer::draw_mazes_wall_intersection(int y1,int x1,int y2,int x2,int slope,int &py,int &px) {
    int deltaY = y1 - y2;
    int deltaX = x2 - x1;
    int divisor = y1*deltaX + x1*deltaY;
    if(slope == 1) {
        int diff = deltaX + deltaY;
        if(diff) {
            py = px = divisor/diff;
            return true;
        }
    } else if(slope == -1) {
        int diff = deltaY - deltaX;
        if(diff) {
            py = -(px = divisor/diff);
            return true;
        }
    } else {
        if(deltaX) {
            py = divisor/deltaX;
            return true;
        }
    }
    return false;
}

bool Renderer::draw_mazes_check_order(int y1,int x1,int y2,int x2,int y3,int x3) {
    bool yCoordOkFlag = (y1 <= y3) ? (y1 <= y2 && y2 <= y3) : (y3 <= y2 && y2 <= y1);
    bool xCoordOkFlag = (x1 <= x3) ? (x1 <= x2 && x2 <= x3) : (x3 <= x2 && x2 <= x1);
    return yCoordOkFlag && xCoordOkFlag;
}

void Renderer::init_faces_shapes() {
    int lastBodyOffset = 0;
    int lastFaceOffset = 0;
    int lastShadowOffset = 0;

    for (int shapeIndex = 0; shapeIndex < BODY_SHAPE_COUNT; shapeIndex++) {
        int shapeScale = BODY_SHAPE_COUNT - shapeIndex;
        if (shapeScale > 16) {
            shapeScale = ((shapeScale - 16) << 1) + 16;
        }

        draw_shape_bodyHeight[shapeIndex] = (shapeScale * 40 / 12 + 1) / 2;

        int shapeWidthInWords = (shapeScale - 1) / 8 + 1;

        if ((shape_image_shadowHeight[shapeIndex] = draw_shape_bodyHeight[shapeIndex] / 4) == 0) {
            shape_image_shadowHeight[shapeIndex] = 1;
        }

        int shadowHeightScale = shape_image_shadowHeight[shapeIndex] - 1;
        if (shadowHeightScale == 0) {
            shadowHeightScale = 1;
        }
        int shadowHalfHeight = shape_image_shadowHeight[shapeIndex] / 2;
        for (int sheight = 0; sheight < shape_image_shadowHeight[shapeIndex]; sheight++) {
            int shapeLine = (draw_shape_bodyHeight[shapeIndex] + ((sheight - shadowHalfHeight) * (draw_shape_bodyHeight[shapeIndex] - 1) * 2) / shadowHeightScale - 1) / 2;
            for (int sword = 0; sword < shapeWidthInWords; sword++) {
                draw_shadow_img[sheight * shapeWidthInWords + lastShadowOffset + sword] = (shapeLine >= 0) ? shape_ball_ptr[shapeLine * shapeWidthInWords + lastBodyOffset + sword] : 0;
            }
        }
        lastBodyOffset = draw_shape_bodyImageOffset[shapeIndex] = draw_shape_bodyHeight[shapeIndex] * shapeWidthInWords + lastBodyOffset;
        lastShadowOffset = draw_shape_shadowImageOffset[shapeIndex] = shape_image_shadowHeight[shapeIndex] * shapeWidthInWords + lastShadowOffset;
        draw_shape_faceImageOffset[shapeIndex] = draw_shape_bodyHeight[shapeIndex] * shapeWidthInWords + lastFaceOffset;

        lastFaceOffset += draw_shape_bodyHeight[shapeIndex] * shapeWidthInWords * FACE_COUNT;
    }
    if (screen_rez)
        init_faces_shapes_bw();
}

void Renderer::init_faces_shapes_bw() {
    for (int i = 0; i < BODY_SHAPE_COUNT; i++) {
        draw_shape_bodyImageOffset[i] <<= 1;
        draw_shape_faceImageOffset[i] <<= 1;
        draw_shape_shadowImageOffset[i] <<= 1;
    }
    image_double_width(draw_shadow_img, BODY_SHADOW_BITMAPSIZE);
    image_double_width(shape_ball_ptr, BODY_SHAPE_BITMAPSIZE + BODY_SHAPE_BITMAPSIZE * FACE_COUNT);
    shape_face_ptr = shape_ball_ptr + BODY_SHAPE_BITMAPSIZE * 2;
}

void Renderer::image_double_width(unsigned short *imgPtr, long wordCount) {
    while (--wordCount >= 0) {
        int bitImage = 0;
        for (int bitPos = 0; bitPos < 8; bitPos++) {
            if ((imgPtr[wordCount] >> bitPos) & 1)
                bitImage |= 3 << (bitPos + bitPos);
        }
        imgPtr[wordCount + wordCount + 1] = bitImage;
        bitImage = 0;
        for (int bitPos = 0; bitPos < 8; bitPos++) {
            if ((imgPtr[wordCount] >> (bitPos + 8)) & 1)
                bitImage |= 3 << (bitPos + bitPos);
        }
        imgPtr[wordCount + wordCount] = bitImage;
    }
}

void Renderer::draw_shape(int x, int size, int sprite, int shadowOffset, int color) {
    int maxHeight = viewscreen_sky_height + viewscreen_floor_height;
    if (screen_rez) size >>= 1;
    int shapeIndex = (size <= 16) ? BODY_SHAPE_COUNT - size : 8 - ((size - 15) >> 1);
    int shapeWidthInWords = ((size - 1) >> 3) + 1;
    if (screen_rez) shapeWidthInWords <<= 1;

    int height = shape_image_shadowHeight[shapeIndex];
    if (screen_rez) height <<= 1;
    shadowOffset += height >> 1;
    int shadowImageOffset = draw_shape_shadowImageOffset[shapeIndex];
    if (shadowOffset > maxHeight && shadowOffset - height + 1 <= maxHeight) {
        shadowImageOffset -= (shadowOffset - maxHeight) / (screen_rez ? 2 : 1) * shapeWidthInWords;
        height -= shadowOffset - maxHeight;
        shadowOffset = maxHeight;
    }
    if (screen_rez) height >>= 1;

    if (shadowOffset <= maxHeight && height > 0) {
        const unsigned short* imageMask = shadowImageOffset + draw_shadow_img;
        if (screen_rez)
            blit_draw_shape_bw(x, shadowOffset, imageMask, shapeWidthInWords, height, bw_fillpattern_table[1]); // COLOR_MAGNESIUM_INDEX
        else
            blit_draw_shape_color(x, shadowOffset, imageMask, shapeWidthInWords, height, col_setcolor_jumptable[5]); // COLOR_DKGREEN_INDEX
    }

    height = draw_shape_bodyHeight[shapeIndex];
    int y = (screen_rez ? height : height >> 1) + viewscreen_sky_height;
    shadowImageOffset = draw_shape_bodyImageOffset[shapeIndex];
    const unsigned short* imageMask = shadowImageOffset + shape_ball_ptr;
    if (screen_rez)
        blit_draw_shape_bw(x, y, imageMask, shapeWidthInWords, height, bw_fillpattern_table[color_cnv_back[color]]);
    else
        blit_draw_shape_color(x, y, imageMask, shapeWidthInWords, height, col_setcolor_jumptable[color_cnv_back[color]]);

    shadowImageOffset = draw_shape_bodyHeight[shapeIndex] * shapeWidthInWords * sprite;
    imageMask = shadowImageOffset + draw_shape_faceImageOffset[shapeIndex] + shape_face_ptr;
    if (screen_rez)
        blit_draw_shape_bw(x, y, imageMask, shapeWidthInWords, height, bw_fillpattern_table[color_cnv_frame[color]]);
    else
        blit_draw_shape_color(x, y, imageMask, shapeWidthInWords, height, col_setcolor_jumptable[color_cnv_frame[color]]);
}
