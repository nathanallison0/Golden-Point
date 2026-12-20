#include <engine.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <SDL3Start.h>
#include <constants.h>
#include <debugging.h>
#include <linkedList.h>
#include <textures.h>
#include <images.h>
#include <sprites.h>
#include <map.h>
#include <raycasts.h>
#include <mobj.h>
#include <sounds.h>
#include <behavior.h>
#include <shot.h>
#include <spritesRaw.h>
#include <DebugTerminal.h>
#include <pathfind.h>
#include <BasicFont.h>
#include <portable.h>
#include <network.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

// Web integration
#if __EMSCRIPTEN__
#include <emscripten.h>
#else
#include <SDL3_mixer/SDL_mixer.h>
#endif

#define APPLY_BLUR FALSE
Uint8 aa_level = 1;

#define WALL_TEXTURES TRUE
#define FLOOR_TEXTURES TRUE
#define SPRITES TRUE
#define SLOW_LIGHTING FALSE

typedef struct {
    float x, y;
    bool left, right;
} mouse_s;

// User Input Variables
int shift_pressed = FALSE;
mouse_s mouse = {0, 0, 0, 0};
mouse_s prev_mouse;
char horizontal_input;
char vertical_input;
char rotation_input = 0;
char paused = FALSE;

#define click(side) (mouse.side && !prev_mouse.side)

// View modes
enum {
    VIEW_GRID,
    VIEW_FPS,
    VIEW_TERMINAL
};
typedef Uint8 view_mode;

view_mode view;
view_mode prev_view;
char fps_free_mouse = FALSE;
Uint8 hide_mouse = FALSE;

void focus_mouse(void) {
    SDL_SetWindowRelativeMouseMode(window, true);
}

void unfocus_mouse(void) {
    if (!hide_mouse) {
        SDL_SetWindowRelativeMouseMode(window, false);
    }
}

bool mouse_focused(void) {
    return SDL_GetWindowRelativeMouseMode(window);
}

void enter_fps_view(void) {
    view = VIEW_FPS;
    focus_mouse();
    fps_free_mouse = FALSE;
}

void enter_grid_view(void) {
    view = VIEW_GRID;
    unfocus_mouse();
}

void toggle_terminal_view(void) {
    if (view == VIEW_TERMINAL) {
        if (prev_view == VIEW_FPS) {
            enter_fps_view();
        } else {
            enter_grid_view();
        }
    } else {
        prev_view = view;
        view = VIEW_TERMINAL;
        unfocus_mouse();
    }
}

#if __EMSCRIPTEN__
Uint8 show_fps = FALSE;
#else
Uint8 show_fps = TRUE;
#endif

Uint32 frames = 0;
Uint8 cap_fps = TRUE;
float delta_time;
// Grid visual
rgb grid_bg = {255, 0, 255};
rgb grid_fill_nonsolid = {235, 235, 235};
rgb grid_fill_solid = {100, 110, 100};
int grid_line_width = 1;
rgb grid_line_fill = C_BLACK;
int dgp_radius = 5;
#define GRID_DOOR_THICKNESS 4
Uint8 show_grid_lines = FALSE;
// Grid Visual Camera
float grid_cam_x;
float grid_cam_y;
float grid_cam_zoom;
float grid_cam_zoom_incr = 0.025f;
float grid_cam_zoom_min = 0.1f;
float grid_cam_zoom_max = 1.25f;
float grid_cam_center_x;
float grid_cam_center_y;
Uint8 show_mouse_coords = FALSE;
float grid_mouse_x, grid_mouse_y;

// Player
mobj *player;
Uint8 idle = TRUE;
#define PLAYER_START_X (GRID_SPACING * 4)
#define PLAYER_START_Y (GRID_SPACING * 4)
#define PLAYER_START_Z 40
float player_z_elev;
#define PLAYER_Z_BOB_DISP -1.2f
#define PLAYER_Z_BOB_SPEED_FACTOR 2
#define PLAYER_START_ANGLE 0
#define PLAYER_RADIUS 10
float player_x_velocity;
float player_y_velocity;
int player_max_velocity = 200;
float fov = PI / 3;
int player_movement_accel = 800;
int player_movement_decel = 800;
float player_rotation_speed = 4 * (PI / 9);
#if __EMSCRIPTEN__
float player_sensitivity = 0.15f;
#else
float player_sensitivity = 0.0675f;
#endif
#define PLAYER_START_HEALTH 100
int player_health;
#define SOUND_TRAVEL_DIST (GRID_SPACING * 10)

// Player interactions
#define KEY_OPEN_DOOR E
#define OPEN_DOOR_DIST (GRID_SPACING * 2.5f)
#define DOOR_SPEED 100

// Networking
mobj *networked_mobj;
NET_Addr network_dest_addr = 0;

// Player grid visual
int grid_player_pointer_dist = 10;
rgb grid_player_fill = {255, 50, 50};
Uint8 grid_follow_player = TRUE;

// Grid mobjs
int grid_mobj_radius = 7;

// First person rendering
float fp_scale = 1 / 0.009417f;
#define FP_RENDER_DISTANCE 2000
#define FP_BRIGHTNESS 0.9f
float sky_off = 0;

Uint8 show_crosshair = FALSE;
Uint8 tester = TRUE;
float fp_brightness_appl;
Uint8 fp_show_walls = TRUE;
int pixel_fov_circumference;
float radians_per_pixel;
Uint8 fp_show_weapon = TRUE;
Uint8 fp_show_demo = FALSE;

rgb terminal_bg = {0, 0, 0};
rgba terminal_font_color = {84, 255, 84, 255};
int terminal_font_size = WINDOW_HEIGHT / (BF_CHAR_HEIGHT * 30);
#define TERMINAL_PROMPT " > "

float weapon_cycle_progress = 0;
#if __EMSCRIPTEN__
#define WEAPON_GRAPHIC_CYCLE_DISP_FACTOR 1
#else
#define WEAPON_GRAPHIC_CYCLE_DISP_FACTOR 3
#endif

#define WEAPON_GRAPHIC_CYCLE_LENGTH 1.5f
#define WEAPON_GRAPHIC_CYCLE_X_DISP (WEAPON_GRAPHIC_CYCLE_DISP_FACTOR * 10)
#define WEAPON_GRAPHIC_CYCLE_Y_DISP (WEAPON_GRAPHIC_CYCLE_DISP_FACTOR * 4)
#define WEAPON_GRAPHIC_CYCLE_SPEED_FACTOR 0.0035f

#define HEALTH_BAR_SCALE 4
#define HEALTH_BAR_WIDTH (PLAYER_START_HEALTH * HEALTH_BAR_SCALE)
#define HEALTH_BAR_X ((WINDOW_WIDTH - HEALTH_BAR_WIDTH) / 2)
#define HEALTH_BAR_HEIGHT (5 * HEALTH_BAR_SCALE)
#define HEALTH_BAR_Y (WINDOW_HEIGHT - HEALTH_BAR_HEIGHT - (HEALTH_BAR_HEIGHT / 2))
#define HEALTH_BAR_BG C_RED
#define HEALTH_BAR_FG C_GREEN

Uint8 do_enemies = TRUE;
float enemy_range = 15 * GRID_SPACING;
#define WIN_MSG "you won! r to reset"
Uint8 win_msg_len;
int win_msg_x;
#define WIN_MSG_Y ((WINDOW_HEIGHT - (BF_CHAR_HEIGHT * WIN_MSG_SCALE)) / 2)
#define WIN_MSG_SCALE 4
Uint8 num_enemies;
Uint8 defeated_enemies = 0;
#define WIN_MSG_COLOR A_WHITE

#if __EMSCRIPTEN__
#define WEAPON_SCALE 1
#define WEAPON_POS_OFFSET_X 1.5f
#define WEAPON_POS_OFFSET_Y 3
#else
#define WEAPON_SCALE 3
#define WEAPON_POS_OFFSET_X 2
#define WEAPON_POS_OFFSET_Y 2.5f
#endif

rgb grid_mobj_color = C_BLUE;

__linked_list_all__(
    sprite_proj,
        float dist;
        float z;
        float angle;
        int sprite_num,
    (float dist, float z, float angle, int sprite_num),
        item->dist = dist;
        item->z = z;
        item->angle = angle;
        item->sprite_num = sprite_num
)

// Grid Graphics
#define grid_adj_x(x) ((x - grid_cam_x) * grid_cam_zoom)
#define grid_adj_y(y) ((y - grid_cam_y) * grid_cam_zoom)
void g_draw_rect(float x, float y, float length, float width, Uint8 r, Uint8 g, Uint8 b) {
    draw_rect_f(
        (x - grid_cam_x) * grid_cam_zoom,
        (y - grid_cam_y) * grid_cam_zoom,
        length * grid_cam_zoom,
        width * grid_cam_zoom,
        r, g, b
    );
}

void g_draw_rect_rgb(float x, float y, float length, float width, rgb color) {
    g_draw_rect(x, y, length, width, color.r, color.g, color.b);
}

void g_draw_point(float x, float y, float radius, Uint8 r, Uint8 g, Uint8 b) {
    draw_point_f(
        (x - grid_cam_x) * grid_cam_zoom,
        (y - grid_cam_y) * grid_cam_zoom,
        radius,
        r, g, b
    );
}

void g_draw_point_rgb(float x, float y, float radius, rgb color) {
    g_draw_point(x, y, radius, color.r, color.g, color.b);
}

void g_draw_scale_point(float x, float y, float radius, Uint8 r, Uint8 g, Uint8 b) {
    g_draw_point(x, y, radius * grid_cam_zoom, r, g, b);
}

void g_draw_scale_point_rgb(float x, float y, float radius, rgb color) {
    g_draw_scale_point(x, y, radius, color.r, color.g, color.b);
}

void g_draw_text_rgb(char *text, int x, int y, int font_size, int wrap_length, rgba color) {
    BF_DrawText(
        text,
        grid_adj_x(x), grid_adj_y(y), 
        font_size, wrap_length, color,
        FALSE
    );
}

float point_dist(float x1, float y1, float x2, float y2) {
    return sqrtf(powf(x1 - x2, 2) + powf(y1 - y2, 2));
}

float fp_dist(float x, float y, float angle_to) {
    float offset = fmodf((player->angle - angle_to) + (PI * 2), PI * 2);
    if (offset > PI) {
        offset -= PI * 2;
    }
    offset = fabsf(offset);

    if (PI_4 < offset && offset < PI - PI_4) {
        offset -= PI_2;
    }

    return point_dist(x, y, player->x, player->y) * cosf(offset);
}

float angle_to_screen_x(float angle_to) {
    float relative_angle = angle_to - (player->angle - (fov / 2));
    fix_angle_360(relative_angle);
    return (WINDOW_WIDTH / fov) * relative_angle;
}

float player_height_y_offset(float height) {
    return -((height / 2) - ((player_z_elev / GRID_SPACING) * height));
}

float project(float distance) {
    return WINDOW_HEIGHT * (fp_scale / distance);
}

#define get_horiz_texture(x, y) horiz_textures   [(int) (y) / GRID_SPACING][(int) (x) / GRID_SPACING]
#define get_vert_texture(x, y)  vertical_textures[(int) (y) / GRID_SPACING][(int) (x) / GRID_SPACING]

#define SHADE_DIST 1024
Uint8 shading_table[SHADE_DIST][256];
void precompute_shading_table(void) {
    for (int i = 0; i < SHADE_DIST; i++) {
        float dist = ((float) i / SHADE_DIST) * FP_RENDER_DISTANCE;
        for (int c = 0; c < 256; c++) {
            float shaded = (c - ((float) c / FP_RENDER_DISTANCE) * dist) * FP_BRIGHTNESS;
            if (shaded < 0) {
                shaded = 0;
            } else if (shaded > 255) {
                shaded = 255;
            }
            shading_table[i][c] = (Uint8) shaded;
        }
    }
}

Uint8 shade(Uint8 color, float distance) {
    int index = (distance / FP_RENDER_DISTANCE) * SHADE_DIST;
    return shading_table[index][color];
}

rgb shade_rgb(rgb color, float distance) {
    return (rgb) {
        shade(color.r, distance),
        shade(color.g, distance),
        shade(color.b, distance)
    };
}

rgba shade_rgba(rgba color, float distance) {
    return (rgba) {
        shade(color.r, distance),
        shade(color.g, distance),
        shade(color.b, distance),
        color.a
    };
}

float get_angle_to(float x1, float y1, float x2, float y2) {
    return atan2f(y2 - y1, x2 - x1);
}

float get_angle_from_player(float x, float y) {
    return get_angle_to(player->x, player->y, x, y);
}

float get_angle_to_player(float x, float y) {
    return get_angle_to(x, y, player->x, player->y);
}

void reset_enemies(void) {
    defeated_enemies = 0;
    player_health = PLAYER_START_HEALTH;

    // Destroy all smart enemies
    mobj *next;
    for (mobj *o = get_mobj_head(); o; o = next) {
        next = o->next;
        if (o->type == MOBJ_SMART_ENEMY) {
            smart_enemy_destroy(o);
        }
    }
    
    // Replace all
    for (int i = 0; i < num_enemies; i++) {
        smart_enemy_init();
    }
}

void create_assign_player(void) {
    player = mobj_create(MOBJ_NOTYPE, PLAYER_START_X, PLAYER_START_Y, PLAYER_START_Z, PLAYER_START_ANGLE, PLAYER_RADIUS, 0, MF_SHOOTABLE);
}

void reset(void) {
    // Reset player
    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    player->z = PLAYER_START_Z;
    player_x_velocity = 0;
    player_y_velocity = 0;
    player->angle = PLAYER_START_ANGLE;
    weapon_cycle_progress = 0;
    idle = TRUE;

    reset_enemies();

    // Reset enemies
    /* defeated_enemies = 0;
    for (mobj *o = get_mobj_head(); o; o = o->next) {
        if (o->type == MOBJ_ENEMY) {
            __def_extra_var(enemy, o);
            extra->health = ENEMY_HEALTH;
            o->sprite_index = ENEMY_START_SPRITE;
            o->angle = extra->neutral_angle;
        }
    } */
}

void add_sprite_proj_a(float x, float y, float z, float angle_to, Uint16 sprite_num) {
    float distance = fp_dist(x, y, angle_to);
    if (distance > FP_RENDER_DISTANCE) {
        return;
    }

    // Store, sorted farthest to closest, for rendering
    sprite_proj *new_proj = sprite_proj_create(distance, z, angle_to, sprite_num);
    
    if (sprite_proj_head) {
        if (sprite_proj_head->dist < distance) {
            new_proj->next = sprite_proj_head;
            sprite_proj_head = new_proj;
        } else {
            // Find fist farther space
            sprite_proj *greater = sprite_proj_head;
            for (;greater->next && greater->next->dist > distance; greater = greater->next);

            // Insert this sprite after the lesser sprite
            sprite_proj *lesser = greater->next;
            greater->next = new_proj;
            new_proj->next = lesser;
        }
    } else {
        sprite_proj_head = new_proj;
    }
}

void add_sprite_proj(float x, float y, float z, Uint16 sprite_num) {
    add_sprite_proj_a(x, y, z, get_angle_from_player(x, y), sprite_num);
}

void add_sprite_proj_mobj(mobj *o) {
    if (sprites[o->sprite_index].is_rot) {
        float angle_to = get_angle_from_player(o->x, o->y);

        float relative_angle = o->angle - angle_to + PI - (ROT_SPRITE_INCR / 2);
        fix_angle_360(relative_angle);

        add_sprite_proj_a(o->x, o->y, o->z, angle_to, o->sprite_index + (NUM_ROT_SPRITE_FRAMES - (Uint8) (relative_angle / ROT_SPRITE_INCR) - 1));
    } else {
        add_sprite_proj(o->x, o->y, o->z, o->sprite_index);
    }
}

void calc_grid_cam_center(void) {
    grid_cam_center_x = grid_cam_x + ((WINDOW_WIDTH / 2) / grid_cam_zoom);
    grid_cam_center_y = grid_cam_y + ((WINDOW_HEIGHT / 2) / grid_cam_zoom);
}

// Resets
void reset_grid_cam(void) {
    grid_cam_x = 0;
    grid_cam_y = 0;
    grid_cam_zoom = 1;
}

// Zoom grid
void zoom_grid_cam(float zoom) {
    grid_cam_zoom += zoom;
    if (grid_cam_zoom < grid_cam_zoom_min) {
        grid_cam_zoom = grid_cam_zoom_min;
    } else if (grid_cam_zoom > grid_cam_zoom_max) {
        grid_cam_zoom = grid_cam_zoom_max;
    }
}

void zoom_grid_cam_center(float zoom) {
    calc_grid_cam_center();
    float old_grid_cam_center_x = grid_cam_center_x;
    float old_grid_cam_center_y = grid_cam_center_y;
    zoom_grid_cam(zoom);
    grid_cam_x = old_grid_cam_center_x - ((WINDOW_WIDTH / 2) / grid_cam_zoom);
    grid_cam_y = old_grid_cam_center_y - ((WINDOW_HEIGHT / 2) / grid_cam_zoom);
}

// Player control
void rotate_player(float angle) {
    player->angle += angle;
    while (player->angle < -PI) {
        player->angle += PI * 2;
    }
    while (player->angle >= PI) {
        player->angle -= (PI * 2);
    }
}

void push_player_forward(float force) {
    if (force != 0) {
        player_x_velocity += cosf(player->angle) * force;
        player_y_velocity += sinf(player->angle) * force;
    }
}

void push_player_right(float force) {
    if (force != 0) {
        player->angle += PI_2;
        push_player_forward(force);
        player->angle -= PI_2;
    }
}

const bool *state;
SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    printf("Start\n");

    if (!initialize_window(SDL_INIT_VIDEO | SDL_INIT_AUDIO, "Raycasting", WINDOW_WIDTH, WINDOW_HEIGHT)) {
        return SDL_APP_FAILURE;
    }
    set_window_resizable(true);

    srand(time(NULL));
    init_debugging();
    init_sound();

    if (!NET_Init()) {
        return SDL_APP_FAILURE;
    }

    // Initialize keyboard state
    state = SDL_GetKeyboardState(NULL);

    pixel_fov_circumference = (WINDOW_WIDTH / fov) * (PI * 2);
    radians_per_pixel = fov / WINDOW_WIDTH;
    set_sky_scale((float) SKY_IMAGE.width / pixel_fov_circumference, (float) SKY_IMAGE.height / (WINDOW_HEIGHT / 2));

    win_msg_len = strlen(WIN_MSG);
    win_msg_x = (WINDOW_WIDTH - (win_msg_len * (float) (BF_CHAR_WIDTH * WIN_MSG_SCALE))) / 2;

    precompute_shading_table();

    fp_brightness_appl = FP_BRIGHTNESS;

    reset_grid_cam();
    calc_grid_cam_center();
    enter_fps_view();
    
    create_assign_player();

    networked_mobj = mobj_create(MOBJ_NOTYPE, GS * 3, GS * 3, 0, 0, 10, sprite_guyForGame, MF_SHOOTABLE);

    // num_enemies = 5;
    // reset_enemies();
    
    //mobj_create(MOBJ_NOTYPE, 16 * GS, 12 * GS, 0, 0, 0, sprite_plant, 0);

    return SDL_APP_CONTINUE;
}

#define key(x) SDL_SCANCODE_##x
bool prev_state[SDL_SCANCODE_COUNT];
#define key_pressed(k) state[key(k)]
#define key_just_pressed(k) (state[key(k)] && !prev_state[key(k)])
char key = 0;
bool had_mouse_motion = false;
bool registered_frame_click = false;
bool one_frame_click = false;

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event->button.button == SDL_BUTTON_LEFT) {
                if (registered_frame_click) {
                    one_frame_click = true;
                } else {
                    mouse.left = false;
                }
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                mouse.left = true;
                registered_frame_click = true;
            }
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            if (view == VIEW_GRID) {
                zoom_grid_cam_center(-event->wheel.y * grid_cam_zoom_incr);
            }
            break;
        case SDL_EVENT_MOUSE_MOTION:
            had_mouse_motion = true;
            mouse.x = event->motion.x;
            mouse.y = event->motion.y;

            grid_mouse_x = grid_cam_x + (event->motion.x / grid_cam_zoom);
            grid_mouse_y = grid_cam_y + (event->motion.y / grid_cam_zoom);

            if (prev_mouse.x != -1 && prev_mouse.y != -1 && mouse.left) {
                grid_cam_x -= (mouse.x - prev_mouse.x) / grid_cam_zoom;
                grid_cam_y -= (mouse.y - prev_mouse.y) / grid_cam_zoom;
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            key = event->key.key;
            break;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult process_input(void) {
    vertical_input = 0;
    horizontal_input = 0;
    rotation_input = 0;

    // Reset mouse pos to center if we are in mouse control cam mode
    if (!had_mouse_motion && !fps_free_mouse) {
        mouse.x = WINDOW_WIDTH / 2;
    }

    shift_pressed = key_pressed(LSHIFT) || key_pressed(RSHIFT);

    if (state[SDL_SCANCODE_ESCAPE]) {
        return SDL_APP_SUCCESS;
    }
    if (key_just_pressed(0)) paused = !paused;

    if (key_just_pressed(SLASH)) {
        toggle_terminal_view();
    }

    if (view == VIEW_FPS || view == VIEW_GRID) {
        if (key_just_pressed(2)) enter_grid_view();
        if (key_just_pressed(1)) enter_fps_view();

        if (key_pressed(RIGHT)) rotation_input++;
        if (key_pressed(LEFT)) rotation_input--;

        if (key_just_pressed(R)) {
            reset();
        }

        if (key_just_pressed(U) && view == VIEW_FPS) {
            fps_free_mouse = !fps_free_mouse;
            if (fps_free_mouse) {
                unfocus_mouse();
            } else {
                focus_mouse();
            }
        }

        if (state[SDL_SCANCODE_W]) vertical_input++;
        if (state[SDL_SCANCODE_S]) vertical_input--;
        if (state[SDL_SCANCODE_A]) horizontal_input--;
        if (state[SDL_SCANCODE_D]) horizontal_input++;

        if (state[SDL_SCANCODE_UP]) player->z++;
        if (state[SDL_SCANCODE_DOWN]) player->z--;

        if (view == VIEW_GRID && key_just_pressed(M)) {
            grid_follow_player = !grid_follow_player;
        }

        if (player->z < 0) {
            player->z = 0;
        } else if (player->z > GRID_SPACING) {
            player->z = GRID_SPACING;
        }

        if (key_just_pressed(EQUALS)) {
            aa_level++;
        }
        if (key_just_pressed(MINUS) && aa_level > 1) {
            aa_level--;
        }

        if (key_just_pressed(MINUS) && view == VIEW_GRID) {
            zoom_grid_cam_center(-0.05);
        }
        if (key_just_pressed(EQUALS) && view == VIEW_GRID) {
            zoom_grid_cam_center(0.05);
        }
        
        // Shots
        if (
            (view == VIEW_FPS && (click(left) || key_just_pressed(SPACE))) ||
            (view == VIEW_GRID && key_just_pressed(SPACE))
        ) {
            // Shoot
            shot_create(
                player->x + (cosf(player->angle + PI_2) * SHOT_START_DISP),
                player->y + (sinf(player->angle + PI_2) * SHOT_START_DISP),
                player_z_elev - SHOT_START_DISP,
                player->angle,
                player
            );

            // Sfx
            sound_play_static(sound_laser, 0.25f);

            // Attract enemies
            if (do_enemies) {
                for (mobj *o = get_mobj_head(); o; o = o->next) {
                    if (o->type == MOBJ_SMART_ENEMY) {
                        // Only check sound travel if they are within the distance radius
                        // and are not already attacking
                        float sound_dist;
                        if (
                            ((smart_enemy_extra *) o->extra)->state != SES_ATTACK &&
                            point_dist(player->x, player->y, o->x, o->y) < SOUND_TRAVEL_DIST &&
                            pathfind_dist(player->x, player->y, o->x, o->y, &sound_dist) &&
                            sound_dist <= SOUND_TRAVEL_DIST
                        ) {
                            smart_enemy_check_coords(o, player->x, player->y);
                        }
                    }
                }
            }
        }

        // Door opening and closing
        if (key_just_pressed(KEY_OPEN_DOOR)) {
            raycast_info cast;
            raycast(player->x, player->y, player->angle, &cast, NULL, NULL);
            if (cast.door_hit.door && point_dist(player->x, player->y, cast.door_hit.x, cast.door_hit.y) <= OPEN_DOOR_DIST) {
                door *door = cast.door_hit.door;
                // If moving, reverse direction
                if (door->flags & DOORF_MOVING) {
                    door->flags ^= DOORF_OPENING;
                } else {
                    // If not moving, switch to other open/closed
                    door->flags |= DOORF_MOVING;
                    if (door->progress == 0) {
                        door->flags |= DOORF_OPENING;
                    } else {
                        door->flags &= ~DOORF_OPENING;
                    }

                    // Play sound
                    sound_play_pos_static(
                        sound_door, 0.6f,
                        // Emit from side where door exits wall
                        door->x * GRID_SPACING,
                        (door->y * GRID_SPACING) + (GRID_SPACING / 2),
                        GRID_SPACING / 2
                    );
                }
            }
        }

    } else if (view == VIEW_TERMINAL && key != 0) {
        // If the shift key is pressed, look for a shifted character corresponding
        // with the key pressed and use if found
        // (only characters used in the font are included in BF_CHAR_KEYS)
        if (shift_pressed) {
            char new_key = BF_GetUpperCharKey(key);
            if (new_key != -1) {
                terminal_add_char(new_key);
            }
        } else if (key == ' ' || BF_GetCharIndex(key) != -1) {
            // If the key is space or in the character set, add it to the input string
            terminal_add_char(key);
        } else if (key_pressed(BACKSPACE)) {
            // If backspace is pressed, delete
            terminal_pop_char();
        }

        // If return key pressed and there is text, interpret input text as command
        if (key_pressed(RETURN)) {
            terminal_interpret_command();
        }
    }

    memcpy(prev_state, state, sizeof(prev_state));
    key = 0;
    had_mouse_motion = false;
    registered_frame_click = false;

    return SDL_APP_CONTINUE;
}

int last_frame_time = 0;

void update(void) {
    int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - last_frame_time);

    // Only delay if we are too fast to update this frame
    if (cap_fps && time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME) {
        SDL_Delay(time_to_wait);
    }
    // Get a delta time factor converted to seconds to be used to update my objects
    delta_time = (SDL_GetTicks() - last_frame_time) / 1000.0f;

    last_frame_time = SDL_GetTicks();

    if (paused) {
        return;
    }


    // Perform mobj behavior and animation
    mobj *m_next;
    for (mobj *o = get_mobj_head(); o; o = m_next) {
        m_next = o->next;
        mobj_behave(o);
    }

    for (mobj *o = get_mobj_head(); o; o = m_next) {
        m_next = o->next;
        if (o->animation) {
            anim_advance(o);
        }
    }

    // Update doors
    for (int i = 0; i < NUM_DOORS; i++) {
        door *d = get_door(i);
        if (d->flags & DOORF_MOVING) {
            d->progress += (d->flags & DOORF_OPENING ? DOOR_SPEED : -DOOR_SPEED) * delta_time;
            
            // Bounds check
            if (d->flags & DOORF_OPENING && d->progress >= GRID_SPACING) {
                d->progress = GRID_SPACING;
                d->flags &= ~DOORF_MOVING;
            } else if (d->flags | ~DOORF_MOVING && d->progress <= 0) {
                d->progress = 0;
                d->flags &= ~DOORF_MOVING;
            }
        }
    }

    push_player_forward(player_movement_accel * vertical_input * delta_time);
    push_player_right(player_movement_accel * horizontal_input * delta_time);

    if (view == VIEW_FPS) {
        if (!fps_free_mouse) {
            rotate_player((mouse.x - (WINDOW_WIDTH / 2)) * player_sensitivity * delta_time);
            // Reset mouse to center of screen
            SDL_WarpMouseInWindow(window, WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2);
        }
    }
    if (view != VIEW_TERMINAL) {
        rotate_player(rotation_input * player_rotation_speed * delta_time);
    }

    // Calculate velocity angle
    float player_velocity_angle = atanf(player_y_velocity / player_x_velocity);
    float player_velocity = sqrtf(powf(player_x_velocity, 2) + powf(player_y_velocity, 2));
    if (player_x_velocity < 0) player_velocity_angle += M_PI;

    // Cap player velocity within range of maximum
    if (player_x_velocity != 0 || player_y_velocity != 0) {
        // If we are idle, turn enemy behavior on
        if (idle) {
            idle = FALSE;
        }

        if (player_x_velocity == 0) {
            if (player_y_velocity > player_max_velocity)
                player_y_velocity = player_max_velocity;
            else if (player_y_velocity < -player_max_velocity)
                player_y_velocity = -player_max_velocity;

        } else if (player_y_velocity == 0) {
            if (player_x_velocity > player_max_velocity)
                player_x_velocity = player_max_velocity;
            else if (player_x_velocity < -player_max_velocity)
                player_x_velocity = -player_max_velocity;

        } else {
            if (sqrt( powf(player_x_velocity, 2) + powf(player_y_velocity, 2) ) > player_max_velocity) {
                player_x_velocity = cosf(player_velocity_angle) * player_max_velocity;
                player_y_velocity = sinf(player_velocity_angle) * player_max_velocity;
            }
        }
    }

    // Decrease player speed if not moving
    if (!horizontal_input && !vertical_input) {
        if (player_x_velocity != 0) {
            int vel_is_pos = player_x_velocity > 0;
            player_x_velocity -= cosf(player_velocity_angle) * player_movement_decel * delta_time;
            if (vel_is_pos && player_x_velocity < 0)
                player_x_velocity = 0;
            else if (!vel_is_pos && player_x_velocity > 0)
                player_x_velocity = 0;
        }
        if (player_y_velocity != 0) {
            int vel_is_pos = player_y_velocity > 0;
            player_y_velocity -= sinf(player_velocity_angle) * player_movement_decel * delta_time;
            if (vel_is_pos && player_y_velocity < 0)
                player_y_velocity = 0;
            else if (!vel_is_pos && player_y_velocity > 0)
                player_y_velocity = 0;
        }
    }

    // Wall collisions
    int northeast_collision = get_map_coords(player->x + player->radius, player->y - player->radius);
    int southeast_collision = get_map_coords(player->x + player->radius, player->y + player->radius);
    int southwest_collision = get_map_coords(player->x - player->radius, player->y + player->radius);
    int northwest_collision = get_map_coords(player->x - player->radius, player->y - player->radius);

    #define push_left() player->x = ((((int) player->x + player->radius) / GRID_SPACING) * GRID_SPACING) - player->radius/*; printf("prev_player_x - player->x = %f\n", prev_player_x - player->x); player_y_velocity -= (prev_player_x - player->x) / tanf(player_velocity_angle)*/
    #define push_down() player->y = (((((int) player->y - player->radius) / GRID_SPACING) + 1) * GRID_SPACING) + player->radius
    #define push_right() player->x = (((((int) player->x - player->radius) / GRID_SPACING) + 1) * GRID_SPACING) + player->radius
    #define push_up() player->y = ((((int) player->y + player->radius) / GRID_SPACING) * GRID_SPACING) - player->radius

    #define push_left_wall() push_left(); player_x_velocity = 0
    #define push_down_wall() push_down(); player_y_velocity = 0
    #define push_right_wall() push_right(); player_x_velocity = 0
    #define push_up_wall() push_up(); player_y_velocity = 0

    if (northeast_collision) {
        if (southeast_collision || northwest_collision) {
            if (southeast_collision && player_x_velocity >= 0) {
                push_left_wall();
            }
            if (northwest_collision) {
                push_down_wall();
            }
        } else {
            int overlapX = GRID_SPACING - (((int) player->x + player->radius) % GRID_SPACING);
            int overlapY = ((int) player->y - player->radius) % GRID_SPACING;
            if (overlapX > overlapY && player_x_velocity >= 0) {
                push_left_wall();
            } else {
                push_down_wall();
            }
        }
    } else if (southwest_collision) {
        if (northwest_collision || southeast_collision) {
            if (northwest_collision) {
                push_right_wall();
            }
            if (southeast_collision && player_y_velocity >= 0) {
                push_up_wall();
            }
        } else {
            int overlapX = GRID_SPACING - (((int) player->x - player->radius) % GRID_SPACING);
            int overlapY = ((int) player->y + player->radius) % GRID_SPACING;
            if (overlapX < overlapY) {
                push_right_wall();
            } else if (player_y_velocity >= 0) {
                push_up_wall();
            }
        }
    } else if (northwest_collision) {
        if (northeast_collision || southwest_collision) {
            if (northeast_collision) {
                push_down_wall();
            }
            if (southwest_collision) {
                push_right_wall();
            }
        } else {
            int overlapX = GRID_SPACING - (((int) player->x - player->radius) % GRID_SPACING);
            int overlapY = GRID_SPACING - (((int) player->y - player->radius) % GRID_SPACING);
            if (overlapX < overlapY) {
                push_right_wall();
            } else {
                push_down_wall();
            }
        }
    }
    if (southeast_collision) {
        if (southwest_collision || northeast_collision) {
            if (southwest_collision && player_y_velocity >= 0) {
                push_up_wall();
            }
            if (northeast_collision && player_x_velocity >= 0) {
                push_left_wall();
            }
        } else { 
            int overlapX = ((int) player->x + player->radius) % GRID_SPACING;
            int overlapY = ((int) player->y + player->radius) % GRID_SPACING;
            if (overlapX < overlapY && player_x_velocity >= 0) {
                push_left_wall();
            } else if (player_y_velocity >= 0) {
                push_up_wall();
            }
        }
    }

    // Move player by velocity
    player->x += player_x_velocity * delta_time;
    player->y += player_y_velocity * delta_time;

    // Send player position over network
    if (network_dest_addr != 0) {
        float data[2] = {player->x, player->y};
        if (!NET_SendDataTo(data, sizeof(data), network_dest_addr)) {
            perror("Failed to send current position over network");
        }
    }

    // Move shots
    shot *next;
    for (shot *s = get_shot_head(); s; s = next) {
        next = s->next;
        shot_advance(s);
    }

    if (grid_follow_player) {
        grid_cam_x = player->x - ((WINDOW_WIDTH / 2) / grid_cam_zoom);
        grid_cam_y = player->y - ((WINDOW_HEIGHT / 2) / grid_cam_zoom);
    }

    sound_clear_finished();

    // Update positional sounds
    #if !__EMSCRIPTEN__
    if (frames % 5 == 0) {
        update_sounds_pos_pan();
    }
    #endif

    // Update movement for weapon graphic
    weapon_cycle_progress += player_velocity * WEAPON_GRAPHIC_CYCLE_SPEED_FACTOR * delta_time;
    if (weapon_cycle_progress >= WEAPON_GRAPHIC_CYCLE_LENGTH) {
        weapon_cycle_progress -= WEAPON_GRAPHIC_CYCLE_LENGTH;
    }

    prev_mouse = mouse;

    if (one_frame_click) {
        mouse.left = false;
        one_frame_click = false;
    }

    frames++;
}

void render(void) {
    clear_renderer();

    if (view == VIEW_FPS && fp_show_walls) { // Raycasting
        float ray_dists[WINDOW_WIDTH];
        float *floor_side_dists = NULL;
        int floor_side_dists_len = 0;

        // Update weapon with walk movement cycle
        float weapon_graphic_frames_radians = weapon_cycle_progress * ((float) (PI * 4) / WEAPON_GRAPHIC_CYCLE_LENGTH);
        int weapon_graphic_x = roundf(cosf(weapon_graphic_frames_radians + (float) PI_2) * WEAPON_GRAPHIC_CYCLE_X_DISP);
        int weapon_graphic_y = roundf(sinf(weapon_graphic_frames_radians * 2) * WEAPON_GRAPHIC_CYCLE_Y_DISP);

        // Update player height bob
        player_z_elev = player->z + (sinf(weapon_graphic_frames_radians * PLAYER_Z_BOB_SPEED_FACTOR) * PLAYER_Z_BOB_DISP);
        if (player_z_elev < 0) {
            player_z_elev = 0;
        } else if (player_z_elev > GRID_SPACING) {
            player_z_elev = GRID_SPACING;
        }

        // Offset by half a radian pixel so that raycast goes up the center of the pixel col
        float relative_ray_angle = (-fov + radians_per_pixel) / 2;
        int sky_start = -1;

        //Uint64 millis = SDL_GetTicks();

        // Raycast, draw walls, draw floors
        for (int ray_i = 0; ray_i < WINDOW_WIDTH; ray_i++) {
            // Calculate ray angle
            relative_ray_angle += radians_per_pixel;
            float ray_angle = player->angle + relative_ray_angle;
            fix_angle_180(ray_angle);

            if (sky_start == -1) {
                sky_start = (ray_angle + sky_off) * (pixel_fov_circumference / (PI * 2));
            }

            #if FLOOR_TEXTURES
            float rel_cos = cosf(relative_ray_angle);
            float angle_cos = cosf(ray_angle);
            float angle_sin = sinf(ray_angle);
            #endif

            int wall_texture_index, wall_texture_x;
            raycast_info cast;
            xy hit = raycast(player->x, player->y, ray_angle, &cast, &wall_texture_index, &wall_texture_x);

            float aa_worlspace_incr = WORLDSPACE / (aa_level + 1);

            if (view == VIEW_FPS && fp_show_walls) {
                // Get hit distance
                ray_dists[ray_i] = fp_dist(hit.x, hit.y, ray_angle);

                if (view == VIEW_FPS && fp_show_walls) {
                    float wall_height = project(ray_dists[ray_i]);
                    float offset_y = player_height_y_offset(wall_height);

                    // Draw texture column offset based on player height
                    char is_wall_visible = ray_dists[ray_i] <= FP_RENDER_DISTANCE;
                    float start_wall = ((WINDOW_HEIGHT - wall_height) / 2.0f) + offset_y;

                    if (is_wall_visible) {
                        #if WALL_TEXTURES
                        float texture_row_height = wall_height / TEXTURE_WIDTH;
                        
                        float row_y = start_wall;
                        for (int texture_y = 0; texture_y < TEXTURE_WIDTH; texture_y++) {
                            rgb original_color = textures[wall_texture_index][texture_y][wall_texture_x];
                            draw_col_frgb(ray_i, row_y, texture_row_height, shade_rgb(original_color, ray_dists[ray_i]));

                            row_y += texture_row_height;
                        }
                        #else
                        draw_col_rgb(ray_i, start_wall, wall_height, shade_rgb(C_WHITE, ray_dists[ray_i]));
                        #endif
                    }
                    
                    // Draw ceiling and floor
                    // Iterate enough to draw the entire ceiling or floor side, whichever is taller
                    #if FLOOR_TEXTURES
                    int end_ceiling = roundf(start_wall);
                    int end_floor = roundf(WINDOW_HEIGHT - (start_wall + wall_height));
                    int end_draw = end_floor > end_ceiling ? end_floor : end_ceiling;

                    float ceil_dist_factor = (GRID_SPACING - player_z_elev) / player_z_elev;
                    float pixel_y_worldspace = WORLDSPACE / 2;
                    for (int pixel_y = 0; pixel_y < end_draw; pixel_y++) {
                        // Optimization possible:
                        // Calculate for floor or height distance depending on which will be calculated the most
                        // number of times so that conversion isn't necessary when only the side that needs conversion
                        // is being calculated.
                        Uint16 r_sum_floor = 0;
                        Uint16 g_sum_floor = 0;
                        Uint16 b_sum_floor = 0;
                        Uint16 r_sum_ceil = 0;
                        Uint16 g_sum_ceil = 0;
                        Uint16 b_sum_ceil = 0;
                        char calc_dist = pixel_y == (floor_side_dists_len / aa_level);

                        // Perform anti-aliasing: get average of colors found in seperate places in the same pixel
                        for (int i = 0; i < aa_level; i++) {
                            float floor_side_dist;
                            if (tester) {
                                if (calc_dist) {
                                    // If we have not calculated this distance yet, do so and store
                                    floor_side_dists = realloc(floor_side_dists, ++floor_side_dists_len * sizeof(float));
                                    floor_side_dists[pixel_y + i] = (player_z_elev / ((GRID_SPACING / 2) - (pixel_y_worldspace + (i * aa_worlspace_incr)))) * fp_scale;
                                }
                                floor_side_dist = floor_side_dists[pixel_y + i];
                            } else {
                                floor_side_dist = (player_z_elev / ((GRID_SPACING / 2) - (pixel_y_worldspace + (i * aa_worlspace_incr)))) * fp_scale;
                            }

                            if (pixel_y < end_floor) {
                                float straight_dist = floor_side_dist / rel_cos;
                                
                                float point_x = (angle_cos * straight_dist) + player->x;
                                float point_y = (angle_sin * straight_dist) + player->y;

                                Uint8 texture_num = get_floor_texture((int) point_x / GRID_SPACING, (int) point_y / GRID_SPACING);
                                
                                // If we are drawing the sky texture
                                if (texture_num == 0) {
                                    int sky_x = sky_start + ray_i;
                                    if (sky_x >= pixel_fov_circumference) {
                                        sky_x -= pixel_fov_circumference;
                                    }

                                    rgba color = get_graphics(SKY_IMAGE, (int) (sky_x * get_sky_scale_x()), (int) (pixel_y * get_sky_scale_y()));
                                    //set_pixel_rgba(ray_i, WINDOW_HEIGHT - pixel_y - 1, color);
                                    r_sum_floor += color.r;
                                    g_sum_floor += color.g;
                                    b_sum_floor += color.b;
                                
                                // If we are drawing a floor texture
                                } else {
                                    int texture_x = fmodf(point_x, GRID_SPACING) * ((float) TEXTURE_WIDTH / GRID_SPACING);
                                    int texture_y = fmodf(point_y, GRID_SPACING) * ((float) TEXTURE_WIDTH / GRID_SPACING);

                                    // Offset texture num by one because texture zero is the sky texture num
                                    rgb color = shade_rgb(textures[texture_num - 1][texture_y][texture_x], floor_side_dist);
                                    
                                    //set_pixel_rgb(ray_i, WINDOW_HEIGHT - pixel_y - 1, color);
                                    r_sum_floor += color.r;
                                    g_sum_floor += color.g;
                                    b_sum_floor += color.b;
                                }
                            }

                            if (pixel_y < end_ceiling) {
                                float ceil_side_dist = floor_side_dist * ceil_dist_factor;
                                float straight_dist = ceil_side_dist / rel_cos;

                                float point_x = (angle_cos * straight_dist) + player->x;
                                float point_y = (angle_sin * straight_dist) + player->y;

                                Uint8 texture_num = get_ceil_texture((int) point_x / GRID_SPACING, (int) point_y / GRID_SPACING);
                                
                                // If we are drawing the sky texture
                                if (texture_num == 0) {
                                    int sky_x = sky_start + ray_i;
                                    if (sky_x >= pixel_fov_circumference) {
                                        sky_x -= pixel_fov_circumference;
                                    }

                                    rgba color = get_graphics(SKY_IMAGE, (int) (sky_x * get_sky_scale_x()), (int) (pixel_y * get_sky_scale_y()));
                                    r_sum_ceil += color.r;
                                    g_sum_ceil += color.g;
                                    b_sum_ceil += color.b;
                                
                                // If we are drawing a ceiling texture
                                } else {
                                    int texture_x = fmodf(point_x, GRID_SPACING) * ((float) TEXTURE_WIDTH / GRID_SPACING);
                                    int texture_y = fmodf(point_y, GRID_SPACING) * ((float) TEXTURE_WIDTH / GRID_SPACING);

                                    // Offset texture num by one because texture zero is the sky texture num
                                    rgb color = shade_rgb(textures[texture_num - 1][texture_y][texture_x], ceil_side_dist);
                                    r_sum_ceil += color.r;
                                    g_sum_ceil += color.g;
                                    b_sum_ceil += color.b;
                                }
                            }
                        }

                        // Take average of colors
                        if (pixel_y < end_floor) {
                            set_pixel_rgb(
                                ray_i, WINDOW_HEIGHT - pixel_y - 1, 
                                (rgb) {
                                    r_sum_floor / aa_level,
                                    g_sum_floor / aa_level,
                                    b_sum_floor / aa_level
                                }
                            );
                        }
                        if (pixel_y < end_ceiling) {
                            set_pixel_rgb(
                                ray_i, pixel_y,
                                (rgb) {
                                    r_sum_ceil / aa_level,
                                    g_sum_ceil / aa_level,
                                    b_sum_ceil / aa_level
                                }
                            );
                        }
                        #endif

                        pixel_y_worldspace += WORLDSPACE;
                    }
                    //#endif
                }
            }
        }

        //printf("%llu\n", SDL_GetTicks() - millis);

        if (floor_side_dists_len != 0) {
            free(floor_side_dists);
            floor_side_dists_len = 0;
        }

        // Get positional data of other from network
        float other_pos[2] = {0, 0};
        size_t data_len;
        NET_Addr addr_from = 0;

        // Only take most recent data
        while (NET_ReceiveDataFrom(other_pos, sizeof(other_pos), &data_len, &addr_from));
        networked_mobj->x = other_pos[0];
        networked_mobj->y = other_pos[1];

        #if SPRITES
        if (view == VIEW_FPS) {
            // Store positions and distances of sprites on screen sorted by distance
            for (mobj *o = get_mobj_head(); o; o = o->next) {
                add_sprite_proj_mobj(o);
            }

            // Give sprites to shots
            for (shot *s = get_shot_head(); s; s = s->next) {
                float x = s->x1;
                float y = s->y1;
                for (int i = 0; i < SHOT_SPRITE_COUNT; i++) {
                    add_sprite_proj(x, y, s->z, sprite_shot);
                    x += s->x_spr_incr;
                    y += s->y_spr_incr;
                }
            }

            // Render sprites
            for (sprite_proj *proj = sprite_proj_head; proj; proj = proj->next) {
                // Calculate screen x pos
                float center_x = angle_to_screen_x(proj->angle);

                sprite *spr = sprites + proj->sprite_num;

                float proj_height = project(proj->dist);
                float sprite_height = proj_height * spr->world_height_percent;
                float sprite_width = (proj_height / spr->height) * spr->world_height_percent * spr->width;

                // Don't draw if the sprite is completely offscreen
                if (center_x > WINDOW_WIDTH + (sprite_width / 2) && center_x < pixel_fov_circumference - (sprite_width / 2)) {
                    continue;
                }

                // Calculate bounds and increments for rendering
                float start_x = center_x - (sprite_width / 2);
                if (start_x > pixel_fov_circumference - sprite_width) {
                    start_x -= pixel_fov_circumference;
                }

                // Limit x to inside of screen
                int end_x = min(roundf(start_x + sprite_width), WINDOW_WIDTH);
                float skipped_x = 0;
                if (start_x < 0) {
                    skipped_x = -start_x;
                    start_x = 0;
                }

                float start_y_f =
                    ((WINDOW_HEIGHT + proj_height) / 2) - // Y coord of the floor at the distance
                    ((proj->z / GRID_SPACING) * proj_height) -  // Height pos of object
                    (spr->origin_y_offset_percent * sprite_height) - // Sprite origin offset
                    sprite_height +  // Height of sprite graphics (drawing downward from top of screen)
                    player_height_y_offset(proj_height); // Offset perspective from player height
                
                int start_y = roundf(start_y_f);
                int end_y = roundf(start_y_f + sprite_height);

                // Increments for source spr read position
                float image_y_incr = (float) spr->height / (end_y - start_y);
                float image_x_incr = spr->width / sprite_width;

                // Limit to inside of the screen
                float skipped_y = 0;
                if (start_y < 0) {
                    skipped_y = -start_y_f;
                    start_y = 0;
                }
                end_y = min(end_y, WINDOW_HEIGHT);

                // Render by column
                float image_x = skipped_x * image_x_incr;
                float start_image_y = skipped_y * image_y_incr;
                for (int render_x = roundf(start_x); render_x < end_x; render_x++) {
                    // Hide behind walls
                    if (proj->dist < ray_dists[render_x]) {
                        float image_y = start_image_y;
                        for (int render_y = start_y; render_y < end_y; render_y++) {
                            rgba c = spr->pixels[(spr->width * (int) image_y) + (int) image_x];
                            set_pixel_rgba(render_x, render_y, shade_rgba(c, proj->dist));
                            image_y += image_y_incr;
                        }
                    }
                    image_x += image_x_incr;
                }
            }

            sprite_proj_destroy_all();
        }
        #endif
        
        if (fp_show_weapon) {
            // Weapon graphic
            draw_image_scale(
                image_weapon2ForGame,
                (WINDOW_WIDTH - ((79 * WEAPON_SCALE) * WEAPON_POS_OFFSET_X)) + weapon_graphic_x,
                (WINDOW_HEIGHT - ((142 * WEAPON_SCALE) / WEAPON_POS_OFFSET_Y)) - weapon_graphic_y,
                WEAPON_SCALE
            );
        }

        if (fp_show_demo) {
            // Health bar
            draw_rect_rgb(HEALTH_BAR_X, HEALTH_BAR_Y, HEALTH_BAR_WIDTH, HEALTH_BAR_HEIGHT, HEALTH_BAR_BG);
            draw_rect_rgb(HEALTH_BAR_X, HEALTH_BAR_Y, player_health * HEALTH_BAR_SCALE, HEALTH_BAR_HEIGHT, HEALTH_BAR_FG);

            // Win message
            if (num_enemies == defeated_enemies) {
                BF_DrawText(WIN_MSG, win_msg_x, WIN_MSG_Y, WIN_MSG_SCALE, -1, WIN_MSG_COLOR, 0);
            }

            #define LENGTH 20
            #define WIDTH 3

            // Crosshair
            if (show_crosshair) {
                draw_rect_rgb((WINDOW_WIDTH / 2) - (WIDTH / 2), (WINDOW_HEIGHT / 2) - (LENGTH / 2), WIDTH, LENGTH, C_WHITE);
                draw_rect_rgb((WINDOW_WIDTH / 2) - (LENGTH / 2), (WINDOW_HEIGHT / 2) - (WIDTH / 2), LENGTH, WIDTH, C_WHITE);
            }
        }
    }

    if (view == VIEW_GRID) { // Grid rendering
        // Grid box fill
        for (int row = 0; row < GRID_HEIGHT; row++) {
            for (int col = 0; col < GRID_WIDTH; col++) {
                Uint8 space = get_map(col, row);
                switch (space) {
                    case TILE_NONSOLID:
                    case TILE_SOLID:
                        g_draw_rect_rgb(
                            col * GRID_SPACING, row * GRID_SPACING, GRID_SPACING, GRID_SPACING,
                            space == TILE_NONSOLID ? grid_fill_nonsolid : grid_fill_solid
                        );
                        break;
                    case TILE_HORIZ_DOOR:
                        //g_draw_rect_rgb(col * GRID_SPACING, row * GRID_SPACING, GRID_SPACING, GID)
                        break;
                }
                switch (space) {
                    case TILE_NONSOLID:
                    case TILE_HORIZ_DOOR:
                        g_draw_rect_rgb(col * GRID_SPACING, row * GRID_SPACING, GRID_SPACING, GRID_SPACING, grid_fill_nonsolid);
                        if (space == TILE_HORIZ_DOOR) {
                            door *door = get_door_tile(col, row);
                            float progress;
                            if (door) {
                                progress = door->progress;
                            } else {
                                progress = GRID_SPACING;
                            }

                            g_draw_rect_rgb(
                                col * GRID_SPACING, (row * GRID_SPACING) + (GRID_SPACING / 2) - (GRID_DOOR_THICKNESS / 2),
                                progress, GRID_DOOR_THICKNESS, grid_fill_solid
                            );
                        }
                        break;
                    case TILE_SOLID:
                        g_draw_rect_rgb(col * GRID_SPACING, row * GRID_SPACING, GRID_SPACING, GRID_SPACING, grid_fill_solid);
                        break;
                }
            }
        }

        if (show_grid_lines) { // Grid lines
            // Vertical
            for (int i = 0; i < GRID_WIDTH + 1; i++) {
                g_draw_rect_rgb(
                    (i * GRID_SPACING) - (grid_line_width / 2.0f), 
                    0,
                    grid_line_width,
                    GRID_HEIGHT * GRID_SPACING,
                    grid_line_fill
                );
            }
            // Horizontal
            for (int i = 0; i < GRID_WIDTH + 1; i++) {
                g_draw_rect_rgb(
                    0,
                    (i * GRID_SPACING) - (grid_line_width / 2.0f),
                    GRID_WIDTH * GRID_SPACING,
                    grid_line_width,
                    grid_line_fill
                );
            }
        }

        // Map objects
        for (mobj *temp = get_mobj_head(); temp; temp = temp->next) {
            g_draw_scale_point_rgb(temp->x, temp->y, temp->radius, grid_mobj_color);
            g_draw_scale_point_rgb(
                temp->x + (cosf(temp->angle) * temp->radius),
                temp->y + (sinf(temp->angle) * temp->radius),
                (temp->radius / 3) + 1,
                grid_mobj_color
            );
        }

        // Shots
        for (shot *s = get_shot_head(); s; s = s->next) {
            g_draw_scale_point_rgb(s->x1, s->y1, 2.5f, C_ORANGE);
            g_draw_scale_point_rgb(s->x2, s->y2, 3, C_ORANGE);
        }

        // Fill debug grid points
        for (struct fill_dgp *p_i = get_fill_dgp_head(); p_i; p_i = p_i->next) {
            g_draw_point_rgb(p_i->x, p_i->y, dgp_radius, get_dg_color_rgb(p_i->color_index));
        }

        // Player direction pointer
        g_draw_scale_point_rgb(
            player->x + cosf(player->angle) * grid_player_pointer_dist,
            player->y + sinf(player->angle) * grid_player_pointer_dist,
            player->radius / 2.0f,
            grid_player_fill
        );
        // Player
        g_draw_scale_point_rgb(player->x, player->y, player->radius, grid_player_fill);

        // Temporary debug grid points
        for (size_t i = 0; i < get_num_temp_dgps(); i++) {
            g_draw_point_rgb(
                get_temp_dgp(i)->x,
                get_temp_dgp(i)->y, 
                dgp_radius,
                get_dg_color_rgb(get_temp_dgp(i)->color_index)
            );
        }

        if (show_mouse_coords) {
            // Test raycast_to
            raycast_info v;
            float angle = get_angle_from_player(grid_mouse_x, grid_mouse_y);
            ray_hit result = raycast_to_x(player->x, player->y, grid_mouse_x, angle, &v);

            if (result == RAY_NOHIT) {
                draw_point_frgb(mouse.x, mouse.y, 5, C_ORANGE);
            } else if (result == RAY_HORIZHIT) {
                g_draw_point_rgb(v.c_hx, v.c_hy * GRID_SPACING, 5, C_RED);
            } else {
                g_draw_point_rgb(v.c_vx * GRID_SPACING, v.c_vy, 5, C_PURPLE);
            }

            // On-screen mouse coords
            char *coords_text;
            portable_asprintf(
                &coords_text,
                "(%d,%d) %s",
                (int) grid_mouse_x / GRID_SPACING,
                (int) grid_mouse_y / GRID_SPACING,
                get_map_coords(grid_mouse_x, grid_mouse_y) ? "empty" : "wall"
            );
            BF_DrawText(coords_text, mouse.x, mouse.y, 3, -1, A_RED, FALSE);
            free(coords_text);

            // Test pathfinding
            int num_points;
            float *points = pathfind(
                (int) grid_mouse_x / GRID_SPACING, (int) grid_mouse_y / GRID_SPACING,
                (int) player->x / GRID_SPACING, (int) player->y / GRID_SPACING,
                &num_points
            );

            if (points) {
                for (int i = num_points - 1; i >= 0; i--) {
                    g_draw_point_rgb(points[i * 2], points[(i * 2) + 1], 5, C_RED);
                }

                free(points);
            }
        }

    } else if (view == VIEW_TERMINAL) { // Terminal view
        // Output from previous command
        BF_DrawText((char *) DT_GetConsole(), 0, 0, terminal_font_size, WINDOW_WIDTH, terminal_font_color, FALSE);
    
        // Prompt string
        BF_FillText(TERMINAL_PROMPT, terminal_font_size, WINDOW_WIDTH, terminal_font_color, FALSE);

        // Input text
        BF_FillText(get_terminal_input_text(), terminal_font_size, WINDOW_WIDTH, terminal_font_color, TRUE);
    }

    // FPS readout
    if (show_fps && view != VIEW_TERMINAL) {
        #define FPS_READOUT_SIZE 5
        char *fps_text;
        portable_asprintf(&fps_text, "fps %f", 1 / delta_time);
        BF_DrawText(fps_text, 0, 0, FPS_READOUT_SIZE, -1, A_WHITE, FALSE);
        free(fps_text);
    }

    // Clear dg things
    clear_temp_dgps();

    #if APPLY_BLUR
    for (int row = 0; row < WINDOW_HEIGHT; row += 2) {
        for (int col = 0; col < WINDOW_WIDTH; col += 2) {
            rgba avg = {
                (pixel_array[row][col].r + pixel_array[row + 1][col].r + pixel_array[row][col + 1].r + pixel_array[row + 1][col + 1].r) / 4.0f,
                (pixel_array[row][col].g + pixel_array[row + 1][col].g + pixel_array[row][col + 1].g + pixel_array[row + 1][col + 1].g) / 4.0f,
                (pixel_array[row][col].b + pixel_array[row + 1][col].b + pixel_array[row][col + 1].b + pixel_array[row + 1][col + 1].b) / 4.0f,
                255
            };
            pixel_array[row][col] = avg;
            pixel_array[row + 1][col] = avg;
            pixel_array[row][col + 1] = avg;
            pixel_array[row + 1][col + 1] = avg;
        }
    }
    #endif

    present_window();
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    if (process_input() == SDL_APP_SUCCESS) {
        return SDL_APP_SUCCESS;
    }
    update();
    render();
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    NET_Close();
    debugging_end();
    destroy_window();
    
    mobj_destroy_all();
    shot_destroy_all();
}

// Web integration setup
#if __EMSCRIPTEN__
void main_loop(void) {
    process_input();
    update();
    render();
}

int main() {
    if (!initialize_window(SDL_INIT_VIDEO, "Raycasting on the web")) {
        return 1;
    }

    setup();
    init_debugging();

    emscripten_set_main_loop(main_loop, 0, 1);

    debugging_end();
    destroy_window();
    destroy_array_window();
    free_memory();

    return 0;
}
#endif