/*
  madbomber.c

  by Bill Kendrick
  bill@newbreedsoftware.com
  https://www.newbreedsoftware.com/

  October 25, 1999 - December 28, 2026
*/


#define VERSION "0.3.0"


/* FIXME: Unclear how to port Mix_VolumeChunk() to SDL3 -bjk 2026.12.28 */
// #define VOLUME_SUPPORT
#define NOSOUND_CONTROLS


/* #includes: */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <math.h>


#define WIDTH 640
#define HEIGHT 480

/* #ifdef WIN32 */
/* #include <windows.h> */
/* #endif */

#ifndef NOSOUND
#include <SDL3_mixer/SDL_mixer.h>
#endif


/* Image enumerations: */

enum
{
  IMG_LOADING,
  IMG_BAR,
  IMG_TITLE_TITLE,
  IMG_TITLE_ONE_PLAYER,
  IMG_TITLE_ONE_PLAYER_OFF,
  IMG_TITLE_TWO_PLAYERS,
  IMG_TITLE_TWO_PLAYERS_OFF,
  IMG_TITLE_TWO_PLAYER_VS,
  IMG_TITLE_TWO_PLAYER_VS_OFF,
  IMG_TITLE_OPTIONS,
  IMG_TITLE_OPTIONS_OFF,
  IMG_TITLE_HIGHSCORE,
  IMG_TITLE_HIGHSCORE_OFF,
  IMG_TITLE_EXIT,
  IMG_TITLE_EXIT_OFF,
  IMG_OPTIONS_OPTIONS,
  IMG_OPTIONS_DETAIL,
  IMG_OPTIONS_NORMAL,
  IMG_OPTIONS_NORMAL_OFF,
  IMG_OPTIONS_ZEN,
  IMG_OPTIONS_ZEN_OFF,
  IMG_OPTIONS_PLAYER_ONE,
  IMG_OPTIONS_PLAYER_TWO,
  IMG_OPTIONS_DIFFICULTY,
  IMG_OPTIONS_HARD,
  IMG_OPTIONS_HARD_OFF,
  IMG_OPTIONS_EFFECTS,
  IMG_OPTIONS_MUSIC,
  IMG_OPTIONS_VOLUME,
  IMG_OPTIONS_0PERCENT,
  IMG_OPTIONS_0PERCENT_OFF,
  IMG_OPTIONS_25PERCENT,
  IMG_OPTIONS_25PERCENT_OFF,
  IMG_OPTIONS_50PERCENT,
  IMG_OPTIONS_50PERCENT_OFF,
  IMG_OPTIONS_75PERCENT,
  IMG_OPTIONS_75PERCENT_OFF,
  IMG_OPTIONS_100PERCENT,
  IMG_OPTIONS_100PERCENT_OFF,
  IMG_OPTIONS_OK,
  IMG_OPTIONS_OK_OFF,
  IMG_BACKGROUND,
  IMG_BUCKET1,
  IMG_BUCKET2,
  IMG_BUCKET3,
  IMG_BUCKET1RED,
  IMG_BUCKET2RED,
  IMG_BUCKET3RED,
  IMG_SMALL_BUCKET1,
  IMG_SMALL_BUCKET2,
  IMG_SMALL_BUCKET3,
  IMG_SMALL_BUCKET1RED,
  IMG_SMALL_BUCKET2RED,
  IMG_SMALL_BUCKET3RED,
  IMG_BOMB0,
  IMG_BOMB1,
  IMG_BOMB2,
  IMG_BOMB3,
  IMG_EXPLOSION1,
  IMG_EXPLOSION2,
  IMG_BOMBER_SAD,
  IMG_BOMBER_HAPPY,
  IMG_BOMBER_AMAZED,
  IMG_DROP_UP,
  IMG_DROP_RIGHT_UP,
  IMG_DROP_RIGHT,
  IMG_DROP_RIGHT_DOWN,
  IMG_DROP_DOWN,
  IMG_DROP_LEFT_DOWN,
  IMG_DROP_LEFT,
  IMG_DROP_LEFT_UP,
  IMG_0,
  IMG_1,
  IMG_2,
  IMG_3,
  IMG_4,
  IMG_5,
  IMG_6,
  IMG_7,
  IMG_8,
  IMG_9,
  IMG_0RED,
  IMG_1RED,
  IMG_2RED,
  IMG_3RED,
  IMG_4RED,
  IMG_5RED,
  IMG_6RED,
  IMG_7RED,
  IMG_8RED,
  IMG_9RED,
  IMG_HIGHSCORE,
  IMG_PAUSED,
  IMG_GAME_OVER,
  IMG_PRESS_FIRE,
  IMG_PRESS_ESCAPE,
  IMG_SPRAY_CYAN,
  IMG_SPRAY_BLACK,
  IMG_SPRAY_BLUE,
  IMG_HIGHSCORE_HIGHSCORE,
  IMG_HIGHSCORE_LETTERS,
  NUM_IMAGES
};


/* Image filenames: */

const char *image_names[NUM_IMAGES] = {
  DATA_PREFIX "images/loading.png",
  DATA_PREFIX "images/bar.png",
  DATA_PREFIX "images/title/title.png",
  DATA_PREFIX "images/title/one-player.png",
  DATA_PREFIX "images/title/one-player-off.png",
  DATA_PREFIX "images/title/two-players.png",
  DATA_PREFIX "images/title/two-players-off.png",
  DATA_PREFIX "images/title/two-player-vs.png",
  DATA_PREFIX "images/title/two-player-vs-off.png",
  DATA_PREFIX "images/title/options.png",
  DATA_PREFIX "images/title/options-off.png",
  DATA_PREFIX "images/title/highscore.png",
  DATA_PREFIX "images/title/highscore-off.png",
  DATA_PREFIX "images/title/exit.png",
  DATA_PREFIX "images/title/exit-off.png",
  DATA_PREFIX "images/options/options.png",
  DATA_PREFIX "images/options/detail.png",
  DATA_PREFIX "images/options/normal.png",
  DATA_PREFIX "images/options/normal-off.png",
  DATA_PREFIX "images/options/zen.png",
  DATA_PREFIX "images/options/zen-off.png",
  DATA_PREFIX "images/options/player-one.png",
  DATA_PREFIX "images/options/player-two.png",
  DATA_PREFIX "images/options/difficulty.png",
  DATA_PREFIX "images/options/hard.png",
  DATA_PREFIX "images/options/hard-off.png",
  DATA_PREFIX "images/options/effects.png",
  DATA_PREFIX "images/options/music.png",
  DATA_PREFIX "images/options/volume.png",
  DATA_PREFIX "images/options/0percent.png",
  DATA_PREFIX "images/options/0percent-off.png",
  DATA_PREFIX "images/options/25percent.png",
  DATA_PREFIX "images/options/25percent-off.png",
  DATA_PREFIX "images/options/50percent.png",
  DATA_PREFIX "images/options/50percent-off.png",
  DATA_PREFIX "images/options/75percent.png",
  DATA_PREFIX "images/options/75percent-off.png",
  DATA_PREFIX "images/options/100percent.png",
  DATA_PREFIX "images/options/100percent-off.png",
  DATA_PREFIX "images/options/ok.png",
  DATA_PREFIX "images/options/ok-off.png",
  DATA_PREFIX "images/game/background.png",
  DATA_PREFIX "images/game/bucket/bucket1.png",
  DATA_PREFIX "images/game/bucket/bucket2.png",
  DATA_PREFIX "images/game/bucket/bucket3.png",
  DATA_PREFIX "images/game/bucket/bucket1red.png",
  DATA_PREFIX "images/game/bucket/bucket2red.png",
  DATA_PREFIX "images/game/bucket/bucket3red.png",
  DATA_PREFIX "images/game/bucket/small-bucket1.png",
  DATA_PREFIX "images/game/bucket/small-bucket2.png",
  DATA_PREFIX "images/game/bucket/small-bucket2.png",
  DATA_PREFIX "images/game/bucket/small-bucket1red.png",
  DATA_PREFIX "images/game/bucket/small-bucket2red.png",
  DATA_PREFIX "images/game/bucket/small-bucket2red.png",
  DATA_PREFIX "images/game/bomb/bomb0.png",
  DATA_PREFIX "images/game/bomb/bomb1.png",
  DATA_PREFIX "images/game/bomb/bomb2.png",
  DATA_PREFIX "images/game/bomb/bomb3.png",
  DATA_PREFIX "images/game/bomb/explosion1.png",
  DATA_PREFIX "images/game/bomb/explosion2.png",
  DATA_PREFIX "images/game/bomber/bomber-sad.png",
  DATA_PREFIX "images/game/bomber/bomber-happy.png",
  DATA_PREFIX "images/game/bomber/bomber-amazed.png",
  DATA_PREFIX "images/game/drop/drop-up.png",
  DATA_PREFIX "images/game/drop/drop-right-up.png",
  DATA_PREFIX "images/game/drop/drop-right.png",
  DATA_PREFIX "images/game/drop/drop-right-down.png",
  DATA_PREFIX "images/game/drop/drop-down.png",
  DATA_PREFIX "images/game/drop/drop-left-down.png",
  DATA_PREFIX "images/game/drop/drop-left.png",
  DATA_PREFIX "images/game/drop/drop-left-up.png",
  DATA_PREFIX "images/game/numbers/0.png",
  DATA_PREFIX "images/game/numbers/1.png",
  DATA_PREFIX "images/game/numbers/2.png",
  DATA_PREFIX "images/game/numbers/3.png",
  DATA_PREFIX "images/game/numbers/4.png",
  DATA_PREFIX "images/game/numbers/5.png",
  DATA_PREFIX "images/game/numbers/6.png",
  DATA_PREFIX "images/game/numbers/7.png",
  DATA_PREFIX "images/game/numbers/8.png",
  DATA_PREFIX "images/game/numbers/9.png",
  DATA_PREFIX "images/game/numbers/0red.png",
  DATA_PREFIX "images/game/numbers/1red.png",
  DATA_PREFIX "images/game/numbers/2red.png",
  DATA_PREFIX "images/game/numbers/3red.png",
  DATA_PREFIX "images/game/numbers/4red.png",
  DATA_PREFIX "images/game/numbers/5red.png",
  DATA_PREFIX "images/game/numbers/6red.png",
  DATA_PREFIX "images/game/numbers/7red.png",
  DATA_PREFIX "images/game/numbers/8red.png",
  DATA_PREFIX "images/game/numbers/9red.png",
  DATA_PREFIX "images/game/highscore.png",
  DATA_PREFIX "images/game/paused.png",
  DATA_PREFIX "images/game/game-over.png",
  DATA_PREFIX "images/game/press-fire.png",
  DATA_PREFIX "images/game/press-escape.png",
  DATA_PREFIX "images/spray-cyan.png",
  DATA_PREFIX "images/spray-black.png",
  DATA_PREFIX "images/spray-blue.png",
  DATA_PREFIX "images/highscore/highscore.png",
  DATA_PREFIX "images/highscore/letters.png"
};


/* Sound enumerations: */

enum
{
  SND_SELECT,
  SND_CONFIRM,
  SND_FUSE,
  SND_EXPLOSION,
  SND_BIGEXPLOSION,
  SND_SPLASH1,
  SND_SPLASH2,
  SND_SPLASH3,
  SND_SPLASH4,
  SND_SPLASH5,
  SND_SPLASH6,
  SND_SPLASH7,
  SND_SPLASH8,
  SND_ONEUP,
  SND_LEVEL8,
  SND_HIGHSCORE,
  SND_SPRAY,
  SND_CAN_SHAKE,
  NUM_SOUNDS
};


/* Sound filenames: */

const char *sound_names[NUM_SOUNDS] = {
  DATA_PREFIX "sounds/select.wav",
  DATA_PREFIX "sounds/confirm.wav",
  DATA_PREFIX "sounds/fuse.ogg",
  DATA_PREFIX "sounds/explosion.wav",
  DATA_PREFIX "sounds/bigexplosion.wav",
  DATA_PREFIX "sounds/splash1.wav",
  DATA_PREFIX "sounds/splash2.wav",
  DATA_PREFIX "sounds/splash3.wav",
  DATA_PREFIX "sounds/splash4.wav",
  DATA_PREFIX "sounds/splash5.wav",
  DATA_PREFIX "sounds/splash6.wav",
  DATA_PREFIX "sounds/splash7.wav",
  DATA_PREFIX "sounds/splash8.wav",
  DATA_PREFIX "sounds/oneup.ogg",
  DATA_PREFIX "sounds/level8.wav",
  DATA_PREFIX "sounds/highscore.ogg",
  DATA_PREFIX "sounds/spray.wav",
  DATA_PREFIX "sounds/can-shake.ogg"
};


/* Music filenames: */

#define MUS_TITLE DATA_PREFIX "music/bizjung.it"
#define MUS_HIGHSCORE DATA_PREFIX "music/waterfal.mod"

#define NUM_GAME_MUSICS 3

const char *game_music_names[NUM_GAME_MUSICS] = {
  DATA_PREFIX "music/fdn-arab.s3m",
  DATA_PREFIX "music/gluppobe.mod",
  DATA_PREFIX "music/astraltr.mod"
};


/* Title Options: */

enum
{
  TITLE_OPTION_ONE_PLAYER,
  TITLE_OPTION_TWO_PLAYERS,
  TITLE_OPTION_TWO_PLAYER_VS,
  TITLE_OPTION_OPTIONS,
  TITLE_OPTION_HIGHSCORE,
  TITLE_OPTION_EXIT,
  NUM_TITLE_OPTIONS
};


/* Title option images: */

const int title_option_images[NUM_TITLE_OPTIONS] = {
  IMG_TITLE_ONE_PLAYER,
  IMG_TITLE_TWO_PLAYERS,
  IMG_TITLE_TWO_PLAYER_VS,
  IMG_TITLE_OPTIONS,
  IMG_TITLE_HIGHSCORE,
  IMG_TITLE_EXIT
};


/* Option screen option enumerations: */

enum
{
  OPTIONS_OPTION_DETAIL,
  OPTIONS_OPTION_PLAYER_ONE,
  OPTIONS_OPTION_PLAYER_TWO,
  OPTIONS_OPTION_EFFECTS,
  OPTIONS_OPTION_MUSIC,
  OPTIONS_OPTION_OK,
  NUM_OPTIONS_OPTIONS
};


#ifdef NOSOUND
#define NOSOUND_CONTROLS
#endif


/* Flying number layouts: */

int flying_number_layouts[8][7] = {
  {0,
   0, 1,
   0,
   0, 1,
   0},

  {1,
   0, 1,
   1,
   1, 0,
   1},

  {1,
   0, 1,
   1,
   0, 1,
   1},

  {0,
   1, 1,
   1,
   0, 1,
   0},

  {1,
   1, 0,
   1,
   0, 1,
   1},

  {1,
   1, 0,
   1,
   1, 1,
   1},

  {1,
   0, 1,
   0,
   0, 1,
   0},

  {1,
   1, 1,
   1,
   1, 1,
   1}
};


/* Graffiti letters: */

int graffiti[36][5][2][2] = {
  {
   /* 0 */
   {{2, 0}, {0, 4}},
   {{0, 4}, {2, 8}},
   {{2, 8}, {4, 4}},
   {{4, 4}, {2, 0}},
   {{4, 0}, {0, 8}}
   },
  {
   /* 1 */
   {{0, 1}, {2, 0}},
   {{2, 0}, {2, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* 2 */
   {{1, 1}, {2, 0}},
   {{2, 0}, {3, 0}},
   {{3, 0}, {4, 3}},
   {{4, 3}, {0, 8}},
   {{0, 8}, {4, 8}}
   },
  {
   /* 3 */
   {{0, 0}, {4, 2}},
   {{4, 2}, {1, 4}},
   {{1, 4}, {4, 6}},
   {{4, 6}, {0, 8}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* 4 */
   {{1, 0}, {0, 4}},
   {{0, 4}, {4, 4}},
   {{4, 0}, {2, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* 5 */
   {{4, 0}, {0, 0}},
   {{0, 0}, {0, 5}},
   {{0, 5}, {3, 4}},
   {{3, 4}, {4, 6}},
   {{4, 6}, {0, 8}}
   },
  {
   /* 6 */
   {{4, 0}, {0, 6}},
   {{0, 6}, {2, 8}},
   {{2, 8}, {4, 6}},
   {{4, 6}, {2, 4}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* 7 */
   {{0, 1}, {4, 0}},
   {{4, 0}, {1, 8}},
   {{1, 4}, {4, 3}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* 8 */
   {{0, 1}, {4, 0}},
   {{4, 0}, {0, 5}},
   {{0, 5}, {2, 8}},
   {{2, 8}, {4, 5}},
   {{4, 5}, {0, 1}}
   },
  {
   /* 9 */
   {{4, 0}, {1, 1}},
   {{1, 1}, {0, 4}},
   {{0, 4}, {2, 3}},
   {{2, 3}, {4, 0}},
   {{4, 0}, {3, 8}}
   },
  {
   /* A */
   {{0, 8}, {2, 0}},
   {{2, 0}, {4, 8}},
   {{0, 7}, {4, 4}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* B */
   {{0, 8}, {0, 0}},
   {{0, 0}, {4, 2}},
   {{4, 2}, {0, 4}},
   {{0, 4}, {4, 6}},
   {{4, 6}, {0, 8}}
   },
  {
   /* C */
   {{4, 0}, {0, 4}},
   {{0, 4}, {4, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* D */
   {{0, 0}, {0, 8}},
   {{0, 8}, {4, 4}},
   {{4, 4}, {0, 0}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* E */
   {{4, 0}, {0, 2}},
   {{0, 2}, {3, 4}},
   {{3, 4}, {0, 6}},
   {{0, 6}, {4, 8}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* F */
   {{4, 0}, {0, 1}},
   {{0, 1}, {1, 8}},
   {{0, 4}, {4, 3}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* G */
   {{4, 0}, {0, 4}},
   {{0, 4}, {4, 8}},
   {{4, 8}, {4, 4}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* H */
   {{1, 0}, {0, 8}},
   {{4, 0}, {4, 8}},
   {{0, 4}, {5, 3}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* I */
   {{3, 0}, {2, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* J */
   {{4, 0}, {4, 6}},
   {{4, 6}, {2, 8}},
   {{2, 8}, {0, 5}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* K */
   {{0, 0}, {0, 8}},
   {{3, 0}, {0, 4}},
   {{0, 4}, {4, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* L */
   {{0, 0}, {0, 8}},
   {{0, 8}, {4, 7}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* M */
   {{0, 8}, {1, 0}},
   {{1, 0}, {2, 4}},
   {{2, 4}, {4, 0}},
   {{4, 0}, {4, 8}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* N */
   {{0, 8}, {0, 0}},
   {{0, 0}, {4, 8}},
   {{4, 8}, {4, 1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* O */
   {{2, 0}, {0, 4}},
   {{0, 4}, {2, 8}},
   {{2, 8}, {4, 4}},
   {{4, 4}, {2, 0}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* P */
   {{0, 8}, {0, 0}},
   {{0, 0}, {4, 2}},
   {{4, 2}, {0, 4}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* Q */
   {{2, 0}, {0, 4}},
   {{0, 4}, {2, 8}},
   {{2, 8}, {4, 4}},
   {{4, 4}, {2, 0}},
   {{2, 4}, {4, 8}}
   },
  {
   /* R */
   {{0, 8}, {0, 0}},
   {{0, 0}, {4, 2}},
   {{4, 2}, {0, 4}},
   {{0, 4}, {4, 8}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* S */
   {{4, 0}, {0, 3}},
   {{0, 2}, {4, 5}},
   {{4, 5}, {0, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* T */
   {{0, 0}, {4, 0}},
   {{2, 0}, {1, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* U */
   {{0, 0}, {0, 8}},
   {{0, 8}, {4, 7}},
   {{4, 7}, {4, 0}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* V */
   {{0, 0}, {2, 8}},
   {{2, 8}, {4, 0}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* W */
   {{0, 0}, {1, 8}},
   {{1, 8}, {2, 5}},
   {{2, 5}, {3, 8}},
   {{3, 8}, {4, 0}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* X */
   {{0, 0}, {4, 8}},
   {{4, 0}, {0, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* Y */
   {{0, 0}, {2, 4}},
   {{4, 0}, {0, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   },
  {
   /* Z */
   {{0, 0}, {4, 0}},
   {{4, 0}, {0, 8}},
   {{0, 8}, {4, 8}},
   {{-1, -1}, {-1, -1}},
   {{-1, -1}, {-1, -1}}
   }
};


/* Bomb per level: */

int bombs_per_level[8] = {
  10,
  20,
  30,
  40,
  50,
  75,
  100,
  150
};


/* Bombs: */

#define MAX_BOMBS 128

typedef struct bomb_type
{
  int alive, x, y;
} bomb_type;


/* Drops: */

#define MAX_DROPS 256

typedef struct drop_type
{
  int alive, timer, x, y, xm, ym;
} drop_type;


/* Spray drips: */

#define MAX_SPRAYDRIPS 16

typedef struct spraydrip_type
{
  int alive, timer, img, x, y;
} spraydrip_type;


/* Globals: */

int use_sound, use_fullscreen, zen, effects_volume, music_volume,
  num_rects, highscore, bomber_x, player, frame, vs_mode, spray_count,
  quick_spray;

int level[2], past_level_8[2], half_level[2],
  old_x[2], one_up_score[2], have_highscore[2];
int bomber_go, bomber_happy, bombs_left, no_active_bombs,
  bomber_xm, bomber_xm_time,
  left_down, right_down, bomber_left_down, bomber_right_down,
  bomber_left_left_down, bomber_right_right_down,
  img, explode_the_bombs, game_over, drop_bomb, num_players;

int x[2], width[2], num_buckets[2], score[2];

char highscorer[13];
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Surface *screen, *zen_background;
SDL_Texture *screenTexture;
SDL_Surface *images[NUM_IMAGES];
SDL_Rect option_box;
SDL_Rect rects[(MAX_BOMBS + MAX_DROPS + 4) * 2 + 128];
bomb_type bombs[MAX_BOMBS];
drop_type drops[MAX_DROPS];
spraydrip_type spraydrips[MAX_SPRAYDRIPS];

#ifndef NOSOUND
MIX_Mixer *mixer;
MIX_Audio *sounds[NUM_SOUNDS];
MIX_Audio *title_music;
MIX_Audio *highscore_music;
MIX_Audio *game_musics[NUM_GAME_MUSICS];
MIX_Track *track_music;
MIX_Track *track_sfx;
MIX_Track *track_sfx2;
MIX_Track *track_fuse;
SDL_PropertiesID mix_opts_forever = 0;
#endif


/* Local function prototypes: */

int game(int mode);
int title(void);
void setup(void);
void mb_shutdown(void);
int widest(int w1, int w2);
void addrect(SDL_Rect rect);
void addbomb(int x);
void addsplash(int x, int y);
void adddrop(int x, int y, int xm);
void playsound(int snd, int chan, int override_okay);
void drawscore(int score, int player);
int pausescreen(void);
void explodebombs(void);
void erase(SDL_Rect dest);
FILE *open_option_file(char *mode);
int optionscreen(void);
void show_option_img(int horiz, int y, int img);
void show_option_meter(int horiz, int value, int selected);
void draw_flying_numbers(int number, int scale, int r, int g, int b);
void erase_flying_numbers(int scale);
int highscorescreen(void);
int spraytext(char *str, int y, int img, int scale);
void sprayline(int x1, int y1, int x2, int y2, int img);
void spraydot(int x, int y, int img);
void handle_spraydrips(void);
void add_spraydrip(int x, int y, int img);
int sign_highscore(int player);
void seticon(void);
void my_blit(SDL_Surface * src_img, SDL_Rect * src_rect,
             SDL_Surface * dest_img, SDL_Rect * dest_rect);
void my_fillrect(SDL_Surface * surf, SDL_Rect * dest, Uint32 color);
#ifndef NOSOUND
MIX_Track *chanToTrack(int chan);
void my_Mix_SetPanning(int t, int l, int r);
int my_Mix_Playing(int chan);
#endif


/* --- MAIN --- */

#ifdef WIN32
main(int argc, char *argv[])
#else
int main(int argc, char *argv[])
#endif
{
  FILE *fi;
  int mode, quit, i;
  char temp[512];


  /* (Use sound, by default): */

  use_sound = 1;
  use_fullscreen = 0;


  /* Check for arguments: */

  if (argc == 2)
  {
    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-?") == 0)
    {
      /* Display help stuff: */

      printf("\n"
             "-------------------------------------"
             "------------------------------\n"
             "Mad Bomber version " VERSION "\n"
             "Copyright (C) 1999-2026 by Bill Kendrick, "
             "https://newbreedsoftware.com/madbomber\n"
             "-------------------------------------"
             "------------------------------\n"
             "\n"
             "This program is free software; you can redistribute it\n"
             "and/or modify it under the terms of the GNU General Public\n"
             "License as published by the Free Software Foundation;\n"
             "either version 2 of the License, or (at your option) any\n"
             "later version.\n"
             "\n"
             "This program is distributed in the hope that it will be\n"
             "useful and entertaning, but WITHOUT ANY WARRANTY; without\n"
             "even the implied warranty of MERCHANTABILITY or FITNESS\n"
             "FOR A PARTICULAR PURPOSE.  See the GNU General Public\n"
             "License for more details.\n"
             "\n"
             "You should have received a copy of the GNU General Public\n"
             "License along with this program; if not, write to the Free\n"
             "Software Foundation, Inc., 59 Temple Place, Suite 330,\n"
             "Boston, MA  02111-1307  USA\n" "\n");

      printf("Usage: %s [OPTION]\n\n", argv[0]);

      printf("Game options\n"
#ifndef NOSOUND
             "  --disable-sound    Disable sound\n"
#endif
             "  --fullscreen       (Try to) run in fullscreen\n"
             "\n"
             "Help options\n"
             "  -?, --help         Show this help message\n"
             "  --usage            Display brief usage message\n"
             "\n"
             "Title screen controls\n"
             "  Up/Down            Choose option\n"
             "  Space/Return       Activate option\n"
             "  Mouse-click        Activate option under mouse pointer\n"
             "  Escape             Quit program\n"
             "\n"
             "Option screen controls\n"
             "  Up/Down Arrows     Choose option\n"
             "  Space/Return       Activate option\n"
             "  Mouse-click        Activate option under mouse pointer\n"
             "  Escape             Return to title screen\n"
             "\n"
             "Game controls\n"
             "  Left/Right Arrows  Move buckets\n"
             "  Mouse-motion       Move buckets\n"
             "  Space/Return       Fire\n"
             "  Mouse-click        Fire\n"
             "  1/2/3/4            (in Vs. mode) Move Mad Bomber\n"
             "                     (1 = left, fast\n"
             "                      2 = left, slow\n"
             "                      3 = right, slow\n"
             "                      4 = right, fast)\n"
             "  Tab/P              Pause\n"
             "  Escape             Quit game (return to title screen)\n"
             "\n");

      exit(0);
    }
    else if (strcmp(argv[1], "--usage") == 0)
    {
      /* Display usage: */

      printf("Usage: %s [-?] [--help] [--usage] [--disable-sound] "
             "[--fullscreen]\n", argv[0]);

      exit(0);
    }
    else if (strcmp(argv[1], "--disable-sound") == 0)
    {
      /* Turn off sound: */

      use_sound = 0;
    }
    else if (strcmp(argv[1], "--fullscreen") == 0)
    {
      /* Turn on fullscreen mode: */

      use_fullscreen = 1;
    }
    else
    {
      /* Display usage (as an error!): */

      fprintf(stderr,
              "Usage: %s [-?] [--help] [--usage] [--disable-sound] "
              "[--fullscreen]\n", argv[0]);

      exit(1);
    }
  }
  else if (argc > 2)
  {
    /* Display usage (as an error!): */

    fprintf(stderr, "Usage: %s [-?] [--help] [--usage] [--disable-sound] "
            "[--fullscreen]\n", argv[0]);

    exit(1);
  }


  /* Set defaults: */

  highscore = 500;
  strcpy(highscorer, "LARRY KAPLAN");
  zen = 0;
  width[0] = 2;
  width[1] = 2;
  effects_volume = 7;
  music_volume = 5;


  /* Load options: */

  fi = open_option_file("r");

  if (fi != NULL)
  {
    do
    {
      fgets(temp, sizeof(temp), fi);

      if (!feof(fi))
      {
        temp[strlen(temp) - 1] = '\0';


        /* Parse each line: */

        if (strstr(temp, "highscore=") == temp)
        {
          highscore = atoi(temp + 10);

          if (highscore == 0)
            highscore = 500;
        }
        else if (strstr(temp, "highscorer=") == temp)
        {
          if (strlen(temp) > 11 + sizeof(highscorer))
            temp[11 + sizeof(highscorer)] = '\0';

          strcpy(highscorer, temp + 11);
        }
        else if (strstr(temp, "details=") == temp)
        {
          if (strcmp(temp + 8, "zen") == 0)
            zen = 1;
        }
        else if (strstr(temp, "diff1=") == temp)
        {
          if (strcmp(temp + 6, "hard") == 0)
            width[0] = 1;
        }
        else if (strstr(temp, "diff2=") == temp)
        {
          if (strcmp(temp + 6, "hard") == 0)
            width[1] = 1;
        }
        else if (strstr(temp, "effects=") == temp)
        {
          effects_volume = atoi(temp + 8);

          if (effects_volume < 0)
            effects_volume = 0;
          else if (effects_volume > 8)
            effects_volume = 8;
        }
        else if (strstr(temp, "music=") == temp)
        {
          music_volume = atoi(temp + 6);

          if (music_volume < 0)
            music_volume = 0;
          else if (music_volume > 8)
            music_volume = 8;
        }
      }
    }
    while (!feof(fi));

    fclose(fi);
  }


  /* Setup: */

  setup();
  quit = 0;


  /* Set volumes: */

#ifdef VOLUME_SUPPORT
#ifndef NOSOUND
  if (use_sound)
  {
    MIX_SetTrackGain(track_sfx, (float) effects_volume / 8.0);
    MIX_SetTrackGain(track_sfx2, (float) effects_volume / 8.0);
    MIX_SetTrackGain(track_fuse, (float) effects_volume / 8.0);
    MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
  }
#endif
#endif


  /* MAIN INTERFACE LOOP! */

  do
  {
    /* Display title screen: */

    mode = title();


    /* Decide what to based on title screen command: */

    if (mode == TITLE_OPTION_ONE_PLAYER ||
        mode == TITLE_OPTION_TWO_PLAYERS ||
        mode == TITLE_OPTION_TWO_PLAYER_VS)
    {
#ifndef NOSOUND
      if (use_sound == 1)
      {
        /* Stop music: */

        MIX_StopTrack(track_music, 0);
      }
#endif

      quit = game(mode);
    }
    else if (mode == TITLE_OPTION_OPTIONS)
    {
      quit = optionscreen();
    }
    else if (mode == TITLE_OPTION_EXIT)
    {
      quit = 1;
    }
    else if (mode == TITLE_OPTION_HIGHSCORE)
    {
      quit = highscorescreen();
    }
  }
  while (quit == 0);


  /* Save options: */

  fi = open_option_file("w");
  if (fi != NULL)
  {
    /* Comment at the top (I wish _everyone_ did this!) */

    fprintf(fi, "# Mad Bomber options file\n\n");


    /* High score: */

    fprintf(fi, "# Highscore:\n\n");
    fprintf(fi, "highscore=%d\n\n", highscore);
    fprintf(fi, "highscorer=%s\n\n\n", highscorer);


    /* Background details: */

    fprintf(fi,
            "# Set \"details\" to \"zen\" for plain background,\n"
            "# or \"normal\" for photorealistic background.\n\n"
            "# (Default: normal)\n\n");

    if (zen == 1)
      fprintf(fi, "details=zen\n\n\n");
    else
      fprintf(fi, "details=normal\n\n\n");


    /* Difficulty levels: */

    fprintf(fi,
            "# Set \"diff#\" to \"hard\" for thin buckets, or\n"
            "# \"normal\" for wide buckets.\n"
            "# Where \"#\" is \"1\" or \"2\", for player one or two.\n\n"
            "# (Default: normal)\n\n");

    for (i = 0; i < 2; i++)
    {
      fprintf(fi, "diff%d=", i + 1);

      if (width[i] == 1)
        fprintf(fi, "hard\n");
      else
        fprintf(fi, "normal\n");
    }

    fprintf(fi, "\n");


    /* Volume levels: */

    fprintf(fi,
            "# Set \"effects\" and \"music\" to a value between 0 and 8.\n"
            "# Where \"0\" is silent and \"8\" is maximum volume (loud).\n"
            "# Where \"effects\" sets sound effects volume, and\n"
            "# where \"music\" sets music volume.\n\n"
            "# (Default: 7 and 5, respectively)\n\n");

    fprintf(fi, "effects=%d\n", effects_volume);
    fprintf(fi, "music=%d\n\n", music_volume);


    /* The end! */

    fprintf(fi, "# (File automatically created.)\n");

    fclose(fi);
  }


  /* Shut down and quit: */

  mb_shutdown();

  return (0);
}


/* Game loop: */

int game(int mode)
{
  SDL_Event event;
  SDL_Keycode keycode;
  int done, quit, i, fire, old_bomber_x;
#ifndef NOSOUND
  int posn;
#endif
  int flying_numbers_scale;
  SDL_Rect dest;
  Uint32 last_time;


  if (mode == TITLE_OPTION_TWO_PLAYER_VS)
    vs_mode = 1;
  else
    vs_mode = 0;


  /* Draw background screen: */

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = HEIGHT;
  erase(dest);


  /* Init. game variables: */

  for (i = 0; i < 2; i++)
  {
    score[i] = 0;
    one_up_score[i] = 1000;
    level[i] = 1;
    half_level[i] = 0;
    past_level_8[i] = 0;
    x[i] = 32;
    old_x[i] = 32;
    have_highscore[i] = 0;
  }

  if (mode == TITLE_OPTION_TWO_PLAYERS)
    num_players = 2;
  else
    num_players = 1;

  num_buckets[0] = 3;
  if (num_players == 2)
    num_buckets[1] = 3;
  else
    num_buckets[1] = 0;

  player = 0;

  bomber_x = WIDTH - 64;
  old_bomber_x = WIDTH - 64;
  bomber_go = 0;
  bomber_happy = 1;
  bombs_left = 0;
  bomber_xm = 0;
  bomber_xm_time = 0;
  explode_the_bombs = 0;

  for (i = 0; i < MAX_BOMBS; i++)
    bombs[i].alive = 0;

  for (i = 0; i < MAX_DROPS; i++)
    drops[i].alive = 0;


  drawscore(score[player], player);


  /* Main game loop! */

  frame = 0;
  keycode = SDLK_UNKNOWN;
  left_down = 0;
  right_down = 0;
  bomber_left_left_down = 0;
  bomber_left_down = 0;
  bomber_right_down = 0;
  bomber_right_right_down = 0;
  drop_bomb = 0;
  done = 0;
  quit = 0;
  game_over = 0;
  flying_numbers_scale = 1;


  do
  {
    num_rects = 0;
    last_time = SDL_GetTicks();
    frame++;


    /* Get events: */

    fire = 0;

    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        /* A keypress! */

        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_ESCAPE)
        {
          /* Escape: Quit the game and return to main menu: */

          done = 1;
        }
        else if (keycode == SDLK_LEFT)
          left_down = 1;
        else if (keycode == SDLK_RIGHT)
          right_down = 1;
        else if (keycode == SDLK_1)
          bomber_left_left_down = 1;
        else if (keycode == SDLK_2)
          bomber_left_down = 1;
        else if (keycode == SDLK_3)
          bomber_right_down = 1;
        else if (keycode == SDLK_4)
          bomber_right_right_down = 1;
        else if (keycode == SDLK_SPACE || keycode == SDLK_RETURN)
          fire = 1;
        else if (keycode == SDLK_TAB || keycode == SDLK_P)
        {
          /* Tab or P pauses: */

          if (game_over == 0)
          {
            done = pausescreen();

            if (done == 2)
              quit = 1;

            left_down = 0;
            right_down = 0;
          }
        }
      }
      else if (event.type == SDL_EVENT_KEY_UP)
      {
        /* A key-release (for movement keys): */

        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_LEFT)
          left_down = 0;
        else if (keycode == SDLK_RIGHT)
          right_down = 0;
        else if (keycode == SDLK_1)
          bomber_left_left_down = 0;
        else if (keycode == SDLK_2)
          bomber_left_down = 0;
        else if (keycode == SDLK_3)
          bomber_right_down = 0;
        else if (keycode == SDLK_4)
          bomber_right_right_down = 0;
      }
      else if (event.type == SDL_EVENT_MOUSE_MOTION)
      {
        /* Mouse movement - move the bucket: */

        x[player] = event.motion.x - (16 * width[player]);
        if (x[player] < 32)
          x[player] = 32;
        else if (x[player] > 608 - (width[player] * 32))
          x[player] = 608 - (width[player] * 32);
      }
      else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
      {
        /* Mouse click - fire! */

        fire = 1;
      }
      else if (event.type == SDL_EVENT_QUIT)
      {
        /* Window close - quit the program completely: */

        quit = 1;
      }
    }


    /* Fire button activates the bomber: */

    if (fire == 1)
    {
      if (num_buckets[0] != 0 || num_buckets[1] != 0)
      {
        if (bomber_go == 0 && no_active_bombs == 1)
        {
          /* Decide how many we're to drop this turn: */

          bombs_left = bombs_per_level[level[player] - 1];
          drop_bomb = 0;


          /* (On a half-level?) */

          if (half_level[player])
            bombs_left = bombs_left / 2;

          half_level[player] = 0;


          /* Turn on the mad bomber! */

          bomber_go = 1;
          frame = 0;
          bomber_happy = 0;


          /* Erase the "Press Fire" message: */

          dest.x = (WIDTH - (images[IMG_PRESS_FIRE]->w)) / 2;
          dest.y = HEIGHT - (images[IMG_PRESS_FIRE]->h);
          dest.w = images[IMG_PRESS_FIRE]->w;
          dest.h = images[IMG_PRESS_FIRE]->h;

          erase(dest);
          addrect(dest);
        }
      }
    }


    /* Move bucket(s): */

    if (left_down == 1 && right_down == 0)
    {
      x[player] = x[player] - 24;
      if (x[player] < 32)
        x[player] = 32;
    }
    else if (right_down == 1 && left_down == 0)
    {
      x[player] = x[player] + 24;
      if (x[player] > 608 - (width[player] * 32))
        x[player] = 608 - (width[player] * 32);
    }


    /* Move the bomber: */

    if (mode != TITLE_OPTION_TWO_PLAYER_VS)
    {
      if (bomber_go == 1 && bombs_left > 0)
      {
        bomber_x = bomber_x + bomber_xm;

        if (bomber_x < 32)
        {
          bomber_x = 32;
          bomber_xm_time = 0;
        }
        else if (bomber_x > 576)
        {
          bomber_x = 576;
          bomber_xm_time = 0;
        }

        bomber_xm_time--;
        if (bomber_xm_time <= 0)
        {
          do
          {
            bomber_xm = ((rand() % 8) - 4) * (level[player] * 2);
          }
          while (bomber_xm == 0);

          bomber_xm_time = (rand() % (level[player] * 10)) + 5;
        }
      }
    }
    else
    {
      if (bomber_left_left_down == 1)
        bomber_x = bomber_x - 32;
      else if (bomber_left_down == 1)
        bomber_x = bomber_x - 16;

      if (bomber_x < 32)
        bomber_x = 32;

      if (bomber_right_right_down == 1)
        bomber_x = bomber_x + 32;
      else if (bomber_right_down == 1)
        bomber_x = bomber_x + 16;

      if (bomber_x > 576)
        bomber_x = 576;
    }


    /* Drop bombs: */

    if (bomber_go == 1 && bombs_left > 0)
    {
      if ((frame % (10 - level[player])) == 0)
      {
        if ((level[player] % 2) == 1)
          drop_bomb = 1 - drop_bomb;
        else
          drop_bomb = 1;

        if (drop_bomb == 1)
        {
          addbomb(bomber_x);
          bombs_left--;
        }
      }
    }


    /* Go to next level? */

    no_active_bombs = 1;
    for (i = 0; i < MAX_BOMBS; i++)
    {
      if (bombs[i].alive)
        no_active_bombs = 0;
    }

    if (bomber_go == 1 && bombs_left == 0 && no_active_bombs == 1)
    {
      bomber_go = 0;
      level[player]++;

      if (level[player] > 8)
      {
        level[player] = 8;
        if (past_level_8[player] == 0)
        {
          past_level_8[player] = 1;
          playsound(SND_LEVEL8, 3, 1);
        }
      }
      else
      {
        flying_numbers_scale = 1;
      }
    }


    /* Erase bombs: */

    for (i = 0; i < MAX_BOMBS; i++)
    {
      if (bombs[i].alive == 1)
      {
        dest.x = bombs[i].x;
        dest.y = bombs[i].y;
        dest.w = 32;
        dest.h = 32;

        erase(dest);
        addrect(dest);
      }
    }


    /* Erase drops: */

    for (i = 0; i < MAX_DROPS; i++)
    {
      if (drops[i].alive == 1)
      {
        dest.x = drops[i].x;
        dest.y = drops[i].y;
        dest.w = 8;
        dest.h = 8;

        erase(dest);
        addrect(dest);
      }
    }


    /* Erase bucket(s): */

    if (x[player] != old_x[player])
    {
      dest.x = old_x[player];
      dest.y = 352;
      dest.w = 64;
      dest.h = 96;

      erase(dest);
      addrect(dest);

      old_x[player] = x[player];
    }


    /* Erase the mad bomber: */

    if (bomber_x != old_bomber_x)
    {
      dest.x = old_bomber_x;
      dest.y = 67;
      dest.w = 32;
      dest.h = 64;

      erase(dest);
      addrect(dest);

      old_bomber_x = bomber_x;
    }


    /* Erase and resize flying numbers: */

    if (flying_numbers_scale != 0 && game_over == 0)
    {
      erase_flying_numbers(flying_numbers_scale);

      if (half_level[player] == 0)
        flying_numbers_scale++;
      else
        flying_numbers_scale--;

      if (flying_numbers_scale > 20)
        flying_numbers_scale = 0;
    }


    /* Move bombs: */

    for (i = 0; i < MAX_BOMBS; i++)
    {
      if (bombs[i].alive)
      {
        /* Move bomb downwards: */

        bombs[i].y = bombs[i].y + (level[player] + 1) * 2;


        /* Blow bombs up when they hit bottom! */

        if (bombs[i].y >= 416)
        {
          explode_the_bombs = 1;
        }


        /* Catch bombs: */

        if (bombs[i].y >= 336 &&
            bombs[i].y <= 336 + (num_buckets[player] * 32) &&
            bombs[i].x >= x[player] - 32 &&
            bombs[i].x <= x[player] + (32 * width[player]))
        {
          /* Get rid of the bomb: */

          bombs[i].alive = 0;


          /* Make a splash: */

          addsplash(bombs[i].x + 16, (((bombs[i].y - 336) / 32) * 32) + 352);
          playsound(SND_SPLASH1 + level[player] - 1, 1, 1);

#ifndef NOSOUND
          posn = (bombs[i].x * 255) / screen->w;
          my_Mix_SetPanning(1, 255 - posn, posn);
#endif


          /* Add some score and update the score display: */

          score[player] = score[player] + level[player];
          drawscore(score[player], player);


          /* Did they get a high score? */

          if (score[player] >= highscore
              && mode != TITLE_OPTION_TWO_PLAYER_VS)
          {
            highscore = score[player];


            /* Did they just get the high score? */

            if (have_highscore[player] == 0)
            {
              have_highscore[player] = 1;
              playsound(SND_HIGHSCORE, 3, 1);
            }
          }
          else
          {
            have_highscore[player] = 0;
          }


          /* Add a one-up if we hit the 1000 mark! */

          if (score[player] >= one_up_score[player])
          {
            /* Add another bucket! */

            if (num_buckets[player] < 3)
              num_buckets[player]++;


            /* Play a sound: */

            playsound(SND_ONEUP, 3, 1);


            /* Set the next higher one-up threshold: */

            one_up_score[player] = one_up_score[player] + 1000;
          }
        }
      }
    }


    /* Move drops: */

    for (i = 0; i < MAX_DROPS; i++)
    {
      if (drops[i].alive)
      {
        /* Move drops: */

        drops[i].x = drops[i].x + drops[i].xm;
        drops[i].y = drops[i].y + drops[i].ym;


        /* Be influenced by gravity: */

        drops[i].ym++;


        /* Count-down: */

        drops[i].timer--;


        /* Kill drop */

        if (drops[i].y >= 440 || drops[i].timer <= 0 ||
            drops[i].x < 32 || drops[i].x >= 600)
          drops[i].alive = 0;
      }
    }


    /* Draw bucket(s): */

    for (i = 0; i < num_buckets[player]; i++)
    {
      dest.x = x[player];
      dest.y = 352 + i * 32;
      dest.w = 32 * width[player];
      dest.h = 32;

      my_blit(images[IMG_BUCKET1 + (((frame / 3) + i) % 3) +
                     (player * 3) + 12 - (width[player] * 6)],
              NULL, screen, &dest);
      addrect(dest);
    }


    /* Draw the mad bomber: */

    dest.x = bomber_x;
    dest.y = 67;
    dest.w = 32;
    dest.h = 64;

    if (score[player] < 10000 || vs_mode == 1)
      my_blit(images[IMG_BOMBER_SAD + bomber_happy], NULL, screen, &dest);
    else
      my_blit(images[IMG_BOMBER_AMAZED], NULL, screen, &dest);
    addrect(dest);


    /* Draw a bomb in the bomber's hand: */

    if (bomber_happy == 0 && bomber_go == 0)
    {
      dest.x = bomber_x;
      dest.y = 99;
      dest.w = 32;
      dest.h = 32;

      my_blit(images[IMG_BOMB0], NULL, screen, &dest);
    }


    /* Draw bombs: */

    for (i = 0; i < MAX_BOMBS; i++)
    {
      if (bombs[i].alive == 1)
      {
        dest.x = bombs[i].x;
        dest.y = bombs[i].y;
        dest.w = 32;
        dest.h = 32;

        if (((frame + i) % 2) == 0)
          my_blit(images[IMG_BOMB0], NULL, screen, &dest);
        else
          my_blit(images[IMG_BOMB1 + (rand() % 3)], NULL, screen, &dest);

        addrect(dest);
      }
    }


    /* Draw drops: */

    for (i = 0; i < MAX_DROPS; i++)
    {
      if (drops[i].alive == 1)
      {
        dest.x = drops[i].x;
        dest.y = drops[i].y;
        dest.w = 8;
        dest.h = 8;

        if (drops[i].xm > 1)
        {
          if (drops[i].ym >= 0)
            img = IMG_DROP_RIGHT_DOWN;
          else
            img = IMG_DROP_RIGHT_UP;
        }
        else if (drops[i].xm < -1)
        {
          if (drops[i].ym >= 0)
            img = IMG_DROP_LEFT_DOWN;
          else
            img = IMG_DROP_LEFT_UP;
        }
        else
        {
          if (drops[i].ym < 0)
            img = IMG_DROP_UP;
          else
            img = IMG_DROP_DOWN;
        }

        my_blit(images[img], NULL, screen, &dest);
        addrect(dest);
      }
    }


    /* If everyone's died, make the bomber happy and show score(s): */

    if (num_buckets[0] == 0 && num_buckets[1] == 0)
    {
      /* Display "GAME OVER" text: */

      if (game_over == 0)
      {
        game_over = 1;
        bomber_happy = 1;

        dest.x = (WIDTH - (images[IMG_GAME_OVER]->w)) / 2;
        dest.y = (HEIGHT - (images[IMG_GAME_OVER]->h)) / 2;
        dest.w = images[IMG_GAME_OVER]->w;
        dest.h = images[IMG_GAME_OVER]->h;

        my_blit(images[IMG_GAME_OVER], NULL, screen, &dest);
        addrect(dest);
      }


      /* Toggle between player one's and two's scores: */

      if (num_players == 2 && (frame % 40) == 0)
      {
        player = 1 - player;
        drawscore(score[player], player);
      }


      /* Flash "Press ESCAPE" message: */

      if ((frame % 30) == 0)
      {
        dest.x = (WIDTH - (images[IMG_PRESS_ESCAPE]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_PRESS_ESCAPE]->h);
        dest.w = images[IMG_PRESS_ESCAPE]->w;
        dest.h = images[IMG_PRESS_ESCAPE]->h;

        my_blit(images[IMG_PRESS_ESCAPE], NULL, screen, &dest);
        addrect(dest);
      }
      else if ((frame % 15) == 0)
      {
        dest.x = (WIDTH - (images[IMG_PRESS_ESCAPE]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_PRESS_ESCAPE]->h);
        dest.w = images[IMG_PRESS_ESCAPE]->w;
        dest.h = images[IMG_PRESS_ESCAPE]->h;

        erase(dest);
        addrect(dest);
      }
    }


    /* Draw flying numbers: */

    if (flying_numbers_scale != 0 && game_over == 0)
    {
      draw_flying_numbers(level[player] - 1, flying_numbers_scale,
                          (rand() % 128) + 128,
                          (rand() % 128) + 128, (rand() % 128) + 128);
    }


    /* Flash "Press Fire" message: */

    if (bomber_go == 0 && (num_buckets[0] != 0 || num_buckets[1] != 0) &&
        no_active_bombs == 1)
    {
      if ((frame % 30) == 0)
      {
        dest.x = (WIDTH - (images[IMG_PRESS_FIRE]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_PRESS_FIRE]->h);
        dest.w = images[IMG_PRESS_FIRE]->w;
        dest.h = images[IMG_PRESS_FIRE]->h;

        my_blit(images[IMG_PRESS_FIRE], NULL, screen, &dest);
        addrect(dest);
      }
      else if ((frame % 15) == 0)
      {
        dest.x = (WIDTH - (images[IMG_PRESS_FIRE]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_PRESS_FIRE]->h);
        dest.w = images[IMG_PRESS_FIRE]->w;
        dest.h = images[IMG_PRESS_FIRE]->h;

        erase(dest);
        addrect(dest);
      }
    }


    /* Did the bombs hit the ground? Deal with it! */

    if (explode_the_bombs == 1)
    {
      /* Update the screen: */

      SDL_RenderPresent(renderer);      /* FIXME -bjk 2026.12.27 */
//        SDL_UpdateRects(screen, num_rects, rects);
      num_rects = 0;

      explode_the_bombs = 0;


      /* Draw happy bomber: */

      dest.x = bomber_x;
      dest.y = 67;
      dest.w = 32;
      dest.h = 64;

      if (score[player] < 10000 || vs_mode == 1)
        my_blit(images[IMG_BOMBER_HAPPY], NULL, screen, &dest);
      else
        my_blit(images[IMG_BOMBER_AMAZED], NULL, screen, &dest);


      /* Explode the bombs! */

      explodebombs();


      /* Turn off all bombs: */

      for (i = 0; i < MAX_BOMBS; i++)
        bombs[i].alive = 0;


      /* Turn off the mad bomber: */

      bomber_go = 0;


      /* Jump back a level: */

      if (level[player] > 1)
      {
        level[player]--;
        half_level[player] = 1;
        flying_numbers_scale = 20;
      }


      /* Remove a bucket: */

      num_buckets[player]--;


      /* Switch to the other player: */

      if (num_players == 2)
      {
        /* If the other player is still alive... */

        if (num_buckets[1 - player])
        {
          /* Erase the last player's bucket bucket: */

          dest.x = x[player];
          dest.y = 352;
          dest.w = 64;
          dest.h = 96;

          erase(dest);
          addrect(dest);


          /* Switch to the new player: */

          player = 1 - player;


          /* Draw the new player's score: */

          drawscore(score[player], player);
        }
      }
    }


    /* Update the screen: */

    SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
    SDL_RenderPresent(renderer);


#ifndef NOSOUND
    /* Play hissing noise: */

    if (use_sound == 1)
    {
      if (no_active_bombs == 0)
      {
        if ((frame % 5) == 0 || my_Mix_Playing(2) == 0)
        {
          playsound(SND_FUSE, 2, 1);
        }
      }
      else
      {
        if (my_Mix_Playing(2) != 0)
        {
          MIX_StopTrack(track_fuse, 0);
        }
      }
    }


    /* Keep playing music: */

    if (use_sound == 1)
    {
      if (!MIX_TrackPlaying(track_music))
      {
        MIX_SetTrackAudio(track_music, game_musics[rand() % NUM_GAME_MUSICS]);
#ifdef VOLUME_SUPPORT
        MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
        MIX_PlayTrack(track_music, 0);
      }
    }
#endif

    /* Pause: */

    if (SDL_GetTicks() < last_time + 33)
      SDL_Delay(last_time + 45 - SDL_GetTicks());
  }
  while (done == 0 && quit == 0);


#ifndef NOSOUND

  if (use_sound == 1)
  {
    /* Stop sound effects: */
    MIX_StopTrack(track_sfx, 0);
    MIX_StopTrack(track_sfx2, 0);
    MIX_StopTrack(track_fuse, 0);

    /* Stop music: */
    MIX_StopTrack(track_music, 0);
  }
#endif


  /* Did anyone get the high score? */

  if (have_highscore[0])
    quit = sign_highscore(0);
  else if (num_players == 2 && have_highscore[1])
    quit = sign_highscore(1);


#ifndef NOSOUND
  if (use_sound == 1)
  {
    /* Stop sound effects: */
    MIX_StopTrack(track_sfx, 0);
    MIX_StopTrack(track_sfx2, 0);
    MIX_StopTrack(track_fuse, 0);

    /* Stop music: */
    MIX_StopTrack(track_music, 0);
  }
#endif

  return (quit);
}


/* Title loop: */

int title(void)
{
  SDL_Rect dest;
  SDL_Event event;
  SDL_Keycode keycode;
  int i, y, option, old_option;
  int bx, by;
  int title_option_y[NUM_TITLE_OPTIONS];


  /* Draw title screen: */

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = images[IMG_TITLE_TITLE]->h;

  my_blit(images[IMG_TITLE_TITLE], NULL, screen, &dest);

  dest.x = 0;
  dest.y = images[IMG_TITLE_TITLE]->h;
  dest.w = WIDTH;
  dest.h = (HEIGHT - (images[IMG_TITLE_TITLE]->h));

  my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0x00, 0x00, 0x00));


  /* Draw controls: */

  y = option_box.y + 2;

  for (i = 0; i < NUM_TITLE_OPTIONS; i++)
  {
    dest.x = (WIDTH - (images[title_option_images[i]]->w)) / 2;
    dest.y = y;
    dest.w = images[title_option_images[i]]->w;
    dest.h = images[title_option_images[i]]->h;

    my_blit(images[title_option_images[i] + 1], NULL, screen, &dest);

    title_option_y[i] = y;

    y = y + (images[title_option_images[i]]->h);
  }




  /* Title screen loop: */

  option = 0;
  old_option = -1;
  keycode = SDLK_UNKNOWN;

  do
  {
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_UP && option > 0)
          option--;
        else if (keycode == SDLK_DOWN && option < NUM_TITLE_OPTIONS - 1)
          option++;
        else if (keycode == SDLK_ESCAPE)
          option = TITLE_OPTION_EXIT;
      }
      else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
      {
        bx = event.button.x;
        by = event.button.y;

        if (bx >= option_box.x && bx <= option_box.x + option_box.w)
        {
          for (i = 0; i < NUM_TITLE_OPTIONS; i++)
          {
            if (by >= title_option_y[i] &&
                (by <=
                 (title_option_y[i] + images[title_option_images[i]]->h)))
            {
              option = i;
              keycode = SDLK_RETURN;
            }
          }
        }
      }
      else if (event.type == SDL_EVENT_QUIT)
      {
        option = TITLE_OPTION_EXIT;
        keycode = SDLK_ESCAPE;
      }
    }


    /* Update the control box: */

    if (old_option != option)
    {
      if (old_option != -1)
      {
        /* Unhighlight the old option: */

        dest.x = (WIDTH - (images[title_option_images[old_option]]->w)) / 2;
        dest.y = title_option_y[old_option];
        dest.w = images[title_option_images[old_option]]->w;
        dest.h = images[title_option_images[old_option]]->h;

        my_blit(images[title_option_images[old_option] + 1],
                NULL, screen, &dest);
      }


      /* Highlight the new option: */

      dest.x = (WIDTH - (images[title_option_images[option]]->w)) / 2;
      dest.y = title_option_y[option];
      dest.w = images[title_option_images[option]]->w;
      dest.h = images[title_option_images[option]]->h;



      my_blit(images[title_option_images[option]], NULL, screen, &dest);



      if (old_option != -1)
      {
        /* Play selection sound: */

        playsound(SND_SELECT, 0, 1);
      }


      /* Keep track of old option: */

      old_option = option;
    }


    /* Keep playing music: */

#ifndef NOSOUND
    if (use_sound == 1)
    {
      if (!MIX_TrackPlaying(track_music))
      {
        MIX_SetTrackAudio(track_music, title_music);
#ifdef VOLUME_SUPPORT
        MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
        MIX_PlayTrack(track_music, mix_opts_forever);
      }
    }
#endif

    SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
    SDL_RenderPresent(renderer);

    /* Pause: */

    SDL_Delay(50);
  }
  while (keycode != SDLK_RETURN && keycode != SDLK_SPACE
         && keycode != SDLK_ESCAPE);


  /* Confirm sound! */

  playsound(SND_CONFIRM, 0, 1);


  return (option);
}


/* Initialize SDL, load graphics and sound: */

void setup(void)
{
  int i;
  SDL_Rect dest;
  SDL_Surface *image;
  char caption[256];


  /* Init SDL Video: */

  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    fprintf(stderr,
            "\nError: I could not initialize video!\n"
            "The Simple DirectMedia error that occured was:\n"
            "%s\n\n", SDL_GetError());
    exit(1);
  }


  /* Init SDL Audio: */

  if (use_sound)
  {
    if (!SDL_Init(SDL_INIT_AUDIO))
    {
      fprintf(stderr,
              "\nWarning: I could not initialize audio!\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", SDL_GetError());
      use_sound = 0;
    }
  }


  /* Open sound: */

#ifndef NOSOUND
  if (use_sound)
  {
    if (!MIX_Init())
    {
      fprintf(stderr,
              "\nWarning: MIX_Init() failed.\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", SDL_GetError());
      use_sound = 0;
    }
    else
    {
      mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
      if (mixer == NULL)
      {
        fprintf(stderr,
                "\nWarning: MIX_CreateMixerDevice() failed.\n"
                "The Simple DirectMedia error that occured was:\n"
                "%s\n\n", SDL_GetError());
        use_sound = 0;
      }
    }
  }

  if (use_sound)
  {
    mix_opts_forever = SDL_CreateProperties();
    if (!mix_opts_forever)
    {
      fprintf(stderr,
              "\nWarning: I could not create a properties.\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n", SDL_GetError());
      use_sound = 0;
    }
    else
    {
      SDL_SetNumberProperty(mix_opts_forever, MIX_PROP_PLAY_LOOPS_NUMBER,
                            -1 /* forever */ );
    }
  }

  if (use_sound)
  {
    track_sfx = MIX_CreateTrack(mixer);
    track_sfx2 = MIX_CreateTrack(mixer);
    track_fuse = MIX_CreateTrack(mixer);
    track_music = MIX_CreateTrack(mixer);
    if (track_sfx == NULL || track_sfx2 == NULL || track_fuse == NULL
        || track_music == NULL)
    {
      fprintf(stderr,
              "\nError: I could not create a track for sounds.\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n", SDL_GetError());
      use_sound = 0;
    }
  }
#endif


  /* Open display: */
  snprintf(caption, sizeof(caption), "Mad Bomber %s", VERSION);

  if (use_fullscreen == 1)
  {
    window = SDL_CreateWindow(caption, WIDTH, HEIGHT, SDL_WINDOW_FULLSCREEN);
    if (window == NULL)
    {
      fprintf(stderr,
              "\nWarning: I could not set up fullscreen video for "
              "%dx%d mode.\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", WIDTH, HEIGHT, SDL_GetError());
      use_fullscreen = 0;
    }
  }

  if (use_fullscreen == 0)
  {
    window = SDL_CreateWindow(caption, WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE);

    if (window == NULL)
    {
      fprintf(stderr,
              "\nError: I could not set up video for %dx%d mode.\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", WIDTH, HEIGHT, SDL_GetError());
      exit(1);
    }
  }

  renderer = SDL_CreateRenderer(window, NULL);

  SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  screen = SDL_CreateSurface(WIDTH, HEIGHT, SDL_PIXELFORMAT_ARGB8888);


  screenTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                    SDL_TEXTUREACCESS_STREAMING, WIDTH,
                                    HEIGHT);

  SDL_SetTextureScaleMode(screenTexture, SDL_SCALEMODE_NEAREST);

  seticon();


  /* Load graphics: */

  for (i = 0; i < NUM_IMAGES; i++)
  {
    /* Load image file: */

    image = IMG_Load(image_names[i]);

    if (image == NULL)
    {
      fprintf(stderr,
              "\nError: I couldn't load a graphics file:\n"
              "%s\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", image_names[i], SDL_GetError());
      exit(1);
    }


    /* Set transparency: */

    images[i] = SDL_ConvertSurface(image, SDL_GetWindowPixelFormat(window));
    if (images[i] == NULL)
    {
      fprintf(stderr,
              "\nError: I couldn't convert a file to the display format:\n"
              "%s\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", image_names[i], SDL_GetError());
      exit(1);
    }

    /* FIXME: Drop color keys and just use image alpha -bjk 2026.12.27 */
    if (!SDL_SetSurfaceColorKey(images[i], true,
                                SDL_MapSurfaceRGB(images[i],
                                                  0xFF, 0xFF, 0xFF)))
    {
      fprintf(stderr,
              "\nError: I could not set the color key for the file:\n"
              "%s\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", image_names[i], SDL_GetError());
      exit(1);
    }

    SDL_DestroySurface(image);


    /* Show "loading" and percentage bar: */

    if (i == IMG_LOADING)
    {
      dest.x = (WIDTH - (images[IMG_LOADING]->w)) / 2;
      dest.y = (HEIGHT - (images[IMG_LOADING]->h)) / 2;
      dest.w = images[IMG_LOADING]->w;
      dest.h = images[IMG_LOADING]->h;

      my_blit(images[IMG_LOADING], NULL, screen, &dest);
    }
    else if (i >= IMG_BAR)
    {
      dest.x = (((WIDTH - (images[IMG_BAR]->w)) * i) /
                (NUM_IMAGES + NUM_SOUNDS));
      dest.y = (((HEIGHT - (images[IMG_LOADING]->h)) / 2) +
                (images[IMG_LOADING]->h));
      dest.w = images[IMG_BAR]->w;
      dest.h = images[IMG_BAR]->h;

      my_blit(images[IMG_BAR], NULL, screen, &dest);
    }
    SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
    SDL_RenderPresent(renderer);
  }


  /* Create zen background: */

  image = SDL_CreateSurface(WIDTH, HEIGHT, SDL_PIXELFORMAT_ARGB8888);

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = HEIGHT;

  my_fillrect(image, &dest, SDL_MapSurfaceRGB(image, 0x00, 0x00, 0x00));

  dest.x = 31;
  dest.y = 39;
  dest.w = 577;
  dest.h = 88;

  my_fillrect(image, &dest, SDL_MapSurfaceRGB(image, 165, 165, 165));

  dest.x = 31;
  dest.y = 127;
  dest.w = 577;
  dest.h = 313;

  my_fillrect(image, &dest, SDL_MapSurfaceRGB(image, 74, 115, 24));

  zen_background =
    SDL_ConvertSurface(image, SDL_GetWindowPixelFormat(window));


  /* Determine widest title screen option image: */

  option_box.w = (widest(images[IMG_TITLE_ONE_PLAYER]->w,
                         widest(images[IMG_TITLE_TWO_PLAYERS]->w,
                                widest(images[IMG_TITLE_TWO_PLAYER_VS]->w,
                                       widest(images[IMG_TITLE_OPTIONS]->w,
                                              widest(images
                                                     [IMG_TITLE_HIGHSCORE]->w,
                                                     images
                                                     [IMG_TITLE_EXIT]->w)))))
                  + 4);

  option_box.h = ((images[IMG_TITLE_ONE_PLAYER]->h) +
                  (images[IMG_TITLE_TWO_PLAYERS]->h) +
                  (images[IMG_TITLE_TWO_PLAYER_VS]->h) +
                  (images[IMG_TITLE_OPTIONS]->h) +
                  (images[IMG_TITLE_HIGHSCORE]->h) +
                  (images[IMG_TITLE_EXIT]->h));

  option_box.x = (WIDTH - option_box.w) / 2;
  option_box.y = (WIDTH - option_box.h) / 2;


#ifndef NOSOUND
  /* Load sounds: */

  if (use_sound == 1)
  {
    for (i = 0; i < NUM_SOUNDS; i++)
    {
      sounds[i] = MIX_LoadAudio(mixer, sound_names[i], true);
      if (sounds[i] == NULL)
      {
        fprintf(stderr,
                "\nError: I could not load the sound file:\n"
                "%s\n"
                "The Simple DirectMedia error that occured was:\n"
                "%s\n\n", sound_names[i], SDL_GetError());
        exit(1);
      }


      /* Draw percentage bar: */

      dest.x = (((WIDTH - (images[IMG_BAR]->w)) * (i + NUM_IMAGES)) /
                (NUM_IMAGES + NUM_SOUNDS));
      dest.y = (((HEIGHT - (images[IMG_LOADING]->h)) / 2) +
                (images[IMG_LOADING]->h));
      dest.w = images[IMG_BAR]->w;
      dest.h = images[IMG_BAR]->h;

      my_blit(images[IMG_BAR], NULL, screen, &dest);
      SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
      SDL_RenderPresent(renderer);
    }
  }


  /* Load music: */

  if (use_sound == 1)
  {
    title_music = MIX_LoadAudio(mixer, MUS_TITLE, true);
    if (title_music == NULL)
    {
      fprintf(stderr,
              "\nError: I could not load the music file:\n"
              "%s\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", MUS_TITLE, SDL_GetError());
      exit(1);
    }


    highscore_music = MIX_LoadAudio(mixer, MUS_HIGHSCORE, true);
    if (highscore_music == NULL)
    {
      fprintf(stderr,
              "\nError: I could not load the music file:\n"
              "%s\n"
              "The Simple DirectMedia error that occured was:\n"
              "%s\n\n", MUS_TITLE, SDL_GetError());
      exit(1);
    }


    for (i = 0; i < NUM_GAME_MUSICS; i++)
    {
      game_musics[i] = MIX_LoadAudio(mixer, game_music_names[i], true);
      if (game_musics[i] == NULL)
      {
        fprintf(stderr,
                "\nError: I could not load the music file:\n"
                "%s\n"
                "The Simple DirectMedia error that occured was:\n"
                "%s\n\n", game_music_names[i], SDL_GetError());
        exit(1);
      }
    }
  }
#endif


  /* Seed random generator: */

  srand(SDL_GetTicks());


  spray_count = 0;
}


/* Clean up and prepare to quit: */

void mb_shutdown(void)
{
  int i;

  /* Not really necessary, but.. I'm nice: */

  for (i = 0; i < NUM_IMAGES; i++)
  {
    SDL_DestroySurface(images[i]);
  }


#ifndef NOSOUND
  if (use_sound == 1)
  {
    /* Close sound: */

    MIX_DestroyMixer(mixer);
    MIX_Quit();
  }
#endif

  SDL_Quit();
}


/* Of two widths, which is widest? */

int widest(int w1, int w2)
{
  if (w1 > w2)
    return (w1);
  else
    return (w2);
}


/* Add another rectangle: */

void addrect(SDL_Rect rect)
{
  rects[num_rects].x = rect.x;
  rects[num_rects].y = rect.y;
  rects[num_rects].w = rect.w;
  rects[num_rects].h = rect.h;

  num_rects++;
}


/* Add a bomb: */

void addbomb(int x)
{
  int i, found;


  /* Find a free slot: */

  found = -1;
  for (i = 0; i < MAX_BOMBS && found == -1; i++)
  {
    if (bombs[i].alive == 0)
      found = i;
  }


  /* Add a bomb: */

  if (found != -1)
  {
    bombs[found].alive = 1;
    bombs[found].x = x;
    bombs[found].y = 96;
  }
}


/* Make a splash (add a bunch of drops): */

void addsplash(int x, int y)
{
  int i, offset;

  for (i = 0; i < 8; i++)
  {
    offset = (rand() % 32) - 16;

    adddrop(x + offset, y, offset / 6);
  }
}


/* Add one drop: */

void adddrop(int x, int y, int xm)
{
  int i, found;


  /* Find a free slot: */

  found = -1;
  for (i = 0; i < MAX_DROPS && found == -1; i++)
  {
    if (drops[i].alive == 0)
      found = i;
  }


  /* Add a drop: */

  if (found != -1)
  {
    drops[found].alive = 1;
    drops[found].x = x;
    drops[found].y = y;
    drops[found].xm = xm;
    drops[found].ym = -((rand() % 6) + 2);
    drops[found].timer = (rand() % 15) + 30;
  }
}


/* Play a sound file: */

void playsound(int snd, int chan, int override_okay)
{
#ifndef NOSOUND
  if (use_sound == 1)
  {
    MIX_Track *t;

    t = chanToTrack(chan);

    if (override_okay || !MIX_TrackPlaying(t))
    {
      MIX_SetTrackAudio(t, sounds[snd]);
      MIX_PlayTrack(t, 0);
    }
  }
#endif
}


/* Draw score: */

void drawscore(int score, int player)
{
  SDL_Rect dest;
  int i;
  char str[10];


  /* Erase where the score was: */

  dest.x = 416;
  dest.y = 2;
  dest.w = 192;
  dest.h = 32;

  erase(dest);
  addrect(dest);


  /* Draw the score: */

  sprintf(str, "%6d", score);

  for (i = 0; i < 6; i++)
  {
    dest.x = 416 + (i * 32);
    dest.y = 2;
    dest.w = 32;
    dest.h = 32;

    if (str[i] != ' ')
    {
      my_blit(images[IMG_0 + (str[i] - '0') + (player * 10)],
              NULL, screen, &dest);
    }
  }


  /* Draw (or erase) high score message: */

  dest.x = 416 - (images[IMG_HIGHSCORE]->w);
  dest.y = 2;
  dest.w = (images[IMG_HIGHSCORE]->w);
  dest.h = (images[IMG_HIGHSCORE]->h);

  if (score >= highscore)
    my_blit(images[IMG_HIGHSCORE], NULL, screen, &dest);
  else
    erase(dest);

  addrect(dest);
}


/* Pause screen: */

int pausescreen(void)
{
  SDL_Event event;
  SDL_Keycode keycode;
  SDL_Rect dest;
  int done, quit;


  /* Stop sound effects: */

#ifndef NOSOUND
  if (use_sound == 1)
  {
    MIX_StopTrack(track_sfx, 0);
    MIX_StopTrack(track_sfx2, 0);
  }
#endif


  /* Draw "PAUSED" message: */

  dest.x = (WIDTH - (images[IMG_PAUSED]->w)) / 2;
  dest.y = (HEIGHT - (images[IMG_PAUSED]->h)) / 2;
  dest.w = images[IMG_PAUSED]->w;
  dest.h = images[IMG_PAUSED]->h;

  my_blit(images[IMG_PAUSED], NULL, screen, &dest);
  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


  /* Pause loop: */

  done = 0;
  quit = 0;

  do
  {
    /* TAB or "P" key unpause: */

    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_TAB || keycode == SDLK_P)
          done = 1;
        else if (keycode == SDLK_ESCAPE)
        {
          done = 1;
          quit = 1;
        }
      }
      else if (event.type == SDL_EVENT_QUIT)
      {
        done = 1;
        quit = 2;
      }
    }

    SDL_Delay(50);


#ifndef NOSOUND
    if (use_sound == 1)
    {
      if (!MIX_TrackPlaying(track_music))
      {
        MIX_SetTrackAudio(track_music, game_musics[rand() % NUM_GAME_MUSICS]);
#ifdef VOLUME_SUPPORT
        MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
        MIX_PlayTrack(track_music, 0);
      }
    }
#endif
  }
  while (done == 0);


  /* Erase "PAUSED" message: */

  dest.x = (WIDTH - (images[IMG_PAUSED]->w)) / 2;
  dest.y = (HEIGHT - (images[IMG_PAUSED]->h)) / 2;
  dest.w = images[IMG_PAUSED]->w;
  dest.h = images[IMG_PAUSED]->h;

  erase(dest);
  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


  /* Return whether or not we ended pause because we're quitting: */

  return (quit);
}


/* Option screen: */

int optionscreen(void)
{
  SDL_Event event;
  SDL_Keycode keycode;
  SDL_Rect dest;
  int done, quit, which_option, old_which_option;
  int bx, by;


  /* Erase screen: */

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = HEIGHT;

  my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0x00, 0x00, 0x00));


  /* Draw "OPTIONS" title: */

  dest.x = (WIDTH - (images[IMG_OPTIONS_OPTIONS]->w)) / 2;
  dest.y = 0;
  dest.w = images[IMG_OPTIONS_OPTIONS]->w;
  dest.h = images[IMG_OPTIONS_OPTIONS]->h;
  my_blit(images[IMG_OPTIONS_OPTIONS], NULL, screen, &dest);


  /* Draw "Detail": */

  dest.x = 0;
  dest.y = 84;
  dest.w = images[IMG_OPTIONS_DETAIL]->w;
  dest.h = images[IMG_OPTIONS_DETAIL]->h;
  my_blit(images[IMG_OPTIONS_DETAIL], NULL, screen, &dest);

  show_option_img(1, 84, IMG_OPTIONS_NORMAL + zen * 2);


  /* Draw "Player One" and "Player Two": */

  show_option_img(0, 198 - (images[IMG_OPTIONS_PLAYER_ONE]->h),
                  IMG_OPTIONS_PLAYER_ONE);
  show_option_img(1, 198 - (images[IMG_OPTIONS_PLAYER_TWO]->h),
                  IMG_OPTIONS_PLAYER_TWO);


  /* Draw "Difficulty": */

  dest.x = 0;
  dest.y = 198;
  dest.w = images[IMG_OPTIONS_DIFFICULTY]->w;
  dest.h = images[IMG_OPTIONS_DIFFICULTY]->h;
  my_blit(images[IMG_OPTIONS_DIFFICULTY], NULL, screen, &dest);


  /* Draw players' difficulty settings: */

  if (width[0] == 1)
    show_option_img(0, 198, IMG_OPTIONS_HARD_OFF);
  else
    show_option_img(0, 198, IMG_OPTIONS_NORMAL_OFF);

  if (width[1] == 1)
    show_option_img(1, 198, IMG_OPTIONS_HARD_OFF);
  else
    show_option_img(1, 198, IMG_OPTIONS_NORMAL_OFF);


#ifndef NOSOUND_CONTROLS
  if (use_sound)
  {
    /* Draw "Effects" and "Music": */

    show_option_img(0, 312 - (images[IMG_OPTIONS_EFFECTS]->h),
                    IMG_OPTIONS_EFFECTS);
    show_option_img(1, 312 - (images[IMG_OPTIONS_MUSIC]->h),
                    IMG_OPTIONS_MUSIC);


    /* Draw "Volume": */

    dest.x = 0;
    dest.y = 312;
    dest.w = images[IMG_OPTIONS_VOLUME]->w;
    dest.h = images[IMG_OPTIONS_VOLUME]->h;
    my_blit(images[IMG_OPTIONS_VOLUME], NULL, screen, &dest);


    /* Draw volume settings: */

    show_option_meter(0, effects_volume, 0);
    show_option_meter(1, music_volume, 0);
  }
#endif


  /* Draw OK button: */

  dest.x = (WIDTH - (images[IMG_OPTIONS_OK]->w)) / 2;
  dest.y = HEIGHT - (images[IMG_OPTIONS_OK]->h);
  dest.w = images[IMG_OPTIONS_OK]->w;
  dest.h = images[IMG_OPTIONS_OK]->h;

  my_blit(images[IMG_OPTIONS_OK_OFF], NULL, screen, &dest);


  /* Pause loop: */

  done = 0;
  quit = 0;
  which_option = OPTIONS_OPTION_DETAIL;
  old_which_option = OPTIONS_OPTION_DETAIL;

  do
  {
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_ESCAPE)
        {
          which_option = OPTIONS_OPTION_OK;
          done = 1;
        }
        else if (keycode == SDLK_UP)
        {
          if (which_option > 0)
            which_option--;


          /* Don't select sound options if we have no sound! */

#ifdef NOSOUND_CONTROLS
          if (which_option >= OPTIONS_OPTION_EFFECTS &&
              which_option != OPTIONS_OPTION_OK)
            which_option = OPTIONS_OPTION_EFFECTS - 1;
#endif

          if (use_sound == 0)
          {
            if (which_option >= OPTIONS_OPTION_EFFECTS &&
                which_option != OPTIONS_OPTION_OK)
              which_option = OPTIONS_OPTION_EFFECTS - 1;
          }
        }
        else if (keycode == SDLK_DOWN)
        {
          if (which_option < NUM_OPTIONS_OPTIONS - 1)
            which_option++;


          /* Don't select sound options if we have no sound! */

#ifdef NOSOUND_CONTROLS
          if (which_option >= OPTIONS_OPTION_EFFECTS &&
              which_option != OPTIONS_OPTION_OK)
            which_option = OPTIONS_OPTION_OK;
#endif

          if (use_sound == 0)
          {
            if (which_option >= OPTIONS_OPTION_EFFECTS &&
                which_option != OPTIONS_OPTION_OK)
              which_option = OPTIONS_OPTION_OK;
          }
        }
        else if (keycode == SDLK_LEFT || keycode == SDLK_RIGHT ||
                 keycode == SDLK_SPACE || keycode == SDLK_RETURN)
        {
          /* Any of the keys control toggles: */

          if (which_option == OPTIONS_OPTION_DETAIL)
            zen = 1 - zen;
          else if (which_option == OPTIONS_OPTION_PLAYER_ONE)
            width[0] = 3 - width[0];
          else if (which_option == OPTIONS_OPTION_PLAYER_TWO)
            width[1] = 3 - width[1];


          if (which_option == OPTIONS_OPTION_OK)
            done = 1;

#ifndef NOSOUND_CONTROLS
          if (use_sound)
          {
            if (keycode == SDLK_LEFT)
            {
              /* Left reduces volumes: */

              if (which_option == OPTIONS_OPTION_EFFECTS)
              {
                effects_volume--;
                if (effects_volume < 0)
                  effects_volume = 0;
              }
              else if (which_option == OPTIONS_OPTION_MUSIC)
              {
                music_volume--;
                if (music_volume < 0)
                  music_volume = 0;
              }
            }
            else if (keycode == SDLK_RIGHT)
            {
              /* Right increases volumes: */

              if (which_option == OPTIONS_OPTION_EFFECTS)
              {
                effects_volume++;
                if (effects_volume > 8)
                  effects_volume = 8;
              }
              else if (which_option == OPTIONS_OPTION_MUSIC)
              {
                music_volume++;
                if (music_volume > 8)
                  music_volume = 8;
              }
            }


            /* Adjust sound: */

            if (which_option == OPTIONS_OPTION_EFFECTS)
            {
              MIX_SetTrackGain(track_sfx, (float) effects_volume / 8.0);
              MIX_SetTrackGain(track_sfx2, (float) effects_volume / 8.0);
              MIX_SetTrackGain(track_fuse, (float) effects_volume / 8.0);
            }
            else if (which_option == OPTIONS_OPTION_MUSIC)
            {
              MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
            }
          }
#endif

          old_which_option = -1;
        }
      }
      else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
      {
        bx = event.button.x;
        by = event.button.y;

        /* Click - figure out where! */
        if (by >= 84 &&
            by <= 84 + (images[IMG_OPTIONS_NORMAL]->h) &&
            bx >= WIDTH - (images[IMG_OPTIONS_NORMAL]->w))
        {
          /* Detail: */

          zen = 1 - zen;

          which_option = OPTIONS_OPTION_DETAIL;
          if (old_which_option == which_option)
            old_which_option = -1;
        }
        else if (by >= 198 && by <= (198 + (images[IMG_OPTIONS_NORMAL]->h)))
        {
          /* Difficulty: */

          if (bx >= 220 && bx <= (220 + (images[IMG_OPTIONS_NORMAL]->w)))
          {
            /* Player one: */

            width[0] = 3 - width[0];

            which_option = OPTIONS_OPTION_PLAYER_ONE;
            if (old_which_option == which_option)
              old_which_option = -1;
          }
          else if (bx >= (WIDTH - (images[IMG_OPTIONS_NORMAL]->w)))
          {
            /* Player two: */

            width[1] = 3 - width[1];

            which_option = OPTIONS_OPTION_PLAYER_TWO;
            if (old_which_option == which_option)
              old_which_option = -1;
          }
        }
        else if (by >= HEIGHT - (images[IMG_OPTIONS_OK]->h) &&
                 bx >= (WIDTH - (images[IMG_OPTIONS_OK]->w)) / 2 &&
                 bx <= ((WIDTH - (images[IMG_OPTIONS_OK]->w))
                        / 2) + (images[IMG_OPTIONS_OK]->w))
        {
          /* OK button: */

          which_option = OPTIONS_OPTION_OK;
          if (old_which_option == which_option)
            old_which_option = -1;

          done = 1;
        }


#ifndef NOSOUND_CONTROLS
        if (use_sound == 1)
        {
          if (event.button.y >= 312 &&
              event.button.y <= (312 + (images[IMG_OPTIONS_0PERCENT]->h)))
          {
            /* Volume controls: */

            if (event.button.x >= 220 &&
                event.button.x <= (220 +
                                   ((images[IMG_OPTIONS_0PERCENT]->w) * 9)))
            {
              /* Effects: */

              effects_volume = ((event.button.x - 220) /
                                (images[IMG_OPTIONS_0PERCENT]->w));
              MIX_SetTrackGain(track_sfx, (float) effects_volume / 8.0);
              MIX_SetTrackGain(track_sfx2, (float) effects_volume / 8.0);
              MIX_SetTrackGain(track_fuse, (float) effects_volume / 8.0);

              which_option = OPTIONS_OPTION_EFFECTS;
              if (old_which_option == which_option)
                old_which_option = -1;
            }
            else if (event.button.x >= (WIDTH -
                                        ((images[IMG_OPTIONS_0PERCENT]->w) *
                                         9)))
            {
              /* Music: */

              music_volume = ((event.button.x -
                               (WIDTH -
                                ((images[IMG_OPTIONS_0PERCENT]->w) * 9))) /
                              (images[IMG_OPTIONS_0PERCENT]->w));

              MIX_SetTrackGain(track_music, (float) music_volume / 8.0);

              which_option = OPTIONS_OPTION_MUSIC;
              if (old_which_option == which_option)
                old_which_option = -1;
            }
          }
        }
#endif
      }
      else if (event.type == SDL_EVENT_QUIT)
      {
        done = 1;
        quit = 1;
      }
    }


    /* Draw a new option? */

    if (which_option != old_which_option)
    {
      /* Erase the previously-selected option: */

      if (old_which_option == OPTIONS_OPTION_DETAIL)
        show_option_img(1, 84, IMG_OPTIONS_NORMAL_OFF + zen * 2);
      else if (old_which_option == OPTIONS_OPTION_PLAYER_ONE)
      {
        if (width[0] == 1)
          show_option_img(0, 198, IMG_OPTIONS_HARD_OFF);
        else
          show_option_img(0, 198, IMG_OPTIONS_NORMAL_OFF);
      }
      else if (old_which_option == OPTIONS_OPTION_PLAYER_TWO)
      {
        if (width[1] == 1)
          show_option_img(1, 198, IMG_OPTIONS_HARD_OFF);
        else
          show_option_img(1, 198, IMG_OPTIONS_NORMAL_OFF);
      }
      else if (old_which_option == OPTIONS_OPTION_EFFECTS)
      {
        show_option_meter(0, effects_volume, 0);
      }
      else if (old_which_option == OPTIONS_OPTION_MUSIC)
      {
        show_option_meter(1, music_volume, 0);
      }
      else if (old_which_option == OPTIONS_OPTION_OK)
      {
        dest.x = (WIDTH - (images[IMG_OPTIONS_OK]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_OPTIONS_OK]->h);
        dest.w = images[IMG_OPTIONS_OK]->w;
        dest.h = images[IMG_OPTIONS_OK]->h;

        my_blit(images[IMG_OPTIONS_OK_OFF], NULL, screen, &dest);
        SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
        SDL_RenderPresent(renderer);
      }


      /* Draw the newly-selected option: */

      if (which_option == OPTIONS_OPTION_DETAIL)
        show_option_img(1, 84, IMG_OPTIONS_NORMAL + zen * 2);
      else if (which_option == OPTIONS_OPTION_PLAYER_ONE)
      {
        if (width[0] == 1)
          show_option_img(0, 198, IMG_OPTIONS_HARD);
        else
          show_option_img(0, 198, IMG_OPTIONS_NORMAL);
      }
      else if (which_option == OPTIONS_OPTION_PLAYER_TWO)
      {
        if (width[1] == 1)
          show_option_img(1, 198, IMG_OPTIONS_HARD);
        else
          show_option_img(1, 198, IMG_OPTIONS_NORMAL);
      }
      else if (which_option == OPTIONS_OPTION_EFFECTS)
      {
        show_option_meter(0, effects_volume, 1);
      }
      else if (which_option == OPTIONS_OPTION_MUSIC)
      {
        show_option_meter(1, music_volume, 1);
      }
      else if (which_option == OPTIONS_OPTION_OK)
      {
        dest.x = (WIDTH - (images[IMG_OPTIONS_OK]->w)) / 2;
        dest.y = HEIGHT - (images[IMG_OPTIONS_OK]->h);
        dest.w = images[IMG_OPTIONS_OK]->w;
        dest.h = images[IMG_OPTIONS_OK]->h;

        my_blit(images[IMG_OPTIONS_OK], NULL, screen, &dest);
        SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
        SDL_RenderPresent(renderer);
      }


      /* Play selection sound: */

      playsound(SND_SELECT, -1, 1);

      old_which_option = which_option;
    }


#ifndef NOSOUND
    /* Keep playing music: */

    if (use_sound == 1)
    {
      if (!MIX_TrackPlaying(track_music))
      {
        MIX_SetTrackAudio(track_music, title_music);
#ifdef VOLUME_SUPPORT
        MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
        MIX_PlayTrack(track_music, mix_opts_forever);
      }
    }
#endif

    SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
    SDL_RenderPresent(renderer);

    /* Pause: */

    SDL_Delay(50);
  }
  while (done == 0);


  /* Return whether or not we ended pause because we're quitting: */

  return (quit);
}


/* Explode all of the bombs (self-contained animation loop): */

void explodebombs(void)
{
  int i, bottom_most, lowest;
  SDL_Rect dest;
#ifndef NOSOUND
  int posn;
#endif


  /* Explode each bomb, one at a time: */

  do
  {
    /* Find the bottom-most bomb: */

    bottom_most = -1;
    lowest = 0;

    for (i = 0; i < MAX_BOMBS; i++)
    {
      if (bombs[i].alive == 1)
      {
        if (bombs[i].y > lowest)
        {
          lowest = bombs[i].y;
          bottom_most = i;
        }
      }
    }


    /* Explode it! */

    if (bottom_most != -1)
    {
      /* Turn the bomb off: */

      bombs[bottom_most].alive = 0;


      /* Play an explosion sound: */

      playsound(SND_EXPLOSION, 1, 1);

#ifndef NOSOUND
      posn = (bombs[bottom_most].x * 255) / screen->w;
      my_Mix_SetPanning(1, 255 - posn, posn);
#endif


      /* Draw the explosion animation: */

      for (i = 0; i < 4; i++)
      {
        dest.x = bombs[bottom_most].x;
        dest.y = bombs[bottom_most].y;
        dest.w = 32;
        dest.h = 32;

        my_blit(images[IMG_EXPLOSION1 + (i % 2)], NULL, screen, &dest);
        SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
        SDL_RenderPresent(renderer);

        SDL_Delay(30);
      }


      /* Erase the explosion animation: */

      dest.x = bombs[bottom_most].x;
      dest.y = bombs[bottom_most].y;
      dest.w = 32;
      dest.h = 32;

      erase(dest);


      /* Make sure the bomber doesn't get cropped: */

      dest.x = bomber_x;
      dest.y = 67;
      dest.w = 32;
      dest.h = 64;

      if (score[player] < 10000 || vs_mode == 1)
        my_blit(images[IMG_BOMBER_HAPPY], NULL, screen, &dest);
      else
        my_blit(images[IMG_BOMBER_AMAZED], NULL, screen, &dest);


      /* Make sure the buckets don't get cropped: */

      for (i = 0; i < num_buckets[player]; i++)
      {
        dest.x = x[player];
        dest.y = 352 + i * 32;
        dest.w = 32 * width[player];
        dest.h = 32;

        my_blit(images[IMG_BUCKET1 + (((frame / 3) + i) % 3) +
                       (player * 3) + 12 - (width[player] * 6)],
                NULL, screen, &dest);
      }
    }
    SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
    SDL_RenderPresent(renderer);
  }
  while (bottom_most != -1);

#ifndef NOSOUND
  my_Mix_SetPanning(1, 255, 255);


  /* Play a BIG explosion sound: */

  playsound(SND_BIGEXPLOSION, 1, 1);
#endif


  /* Flash screen: */

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = HEIGHT;


  /* (draw white) */

  my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0xFF, 0xFF, 0xFF));
  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


  /* (wait a brief moment) */

  SDL_Delay(50);


  /* (return to normal) */

  /* ((redraw background)) */

  erase(dest);


  /* ((redraw bomber)) */

  dest.x = bomber_x;
  dest.y = 67;
  dest.w = 32;
  dest.h = 64;

  if (score[player] < 10000 || vs_mode == 1)
    my_blit(images[IMG_BOMBER_HAPPY], NULL, screen, &dest);
  else
    my_blit(images[IMG_BOMBER_AMAZED], NULL, screen, &dest);


  /* ((redraw buckets)) */

  for (i = 0; i < num_buckets[player] - 1; i++)
  {
    dest.x = x[player];
    dest.y = 352 + i * 32;
    dest.w = 32 * width[player];
    dest.h = 32;

    my_blit(images[IMG_BUCKET1 + (((frame / 3) + i) % 3) +
                   (player * 3) + 12 - (width[player] * 6)],
            NULL, screen, &dest);
  }


  /* ((redraw score)) */

  drawscore(score[player], player);


  /* ((update it all)) */

  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


#ifndef NOSOUND
  if (use_sound == 1)
  {
    do
    {
      /* Wait... */
      SDL_Delay(30);
    }
    while (my_Mix_Playing(1));
  }
#endif
}


/* Erase part of the screen back to the background: */

void erase(SDL_Rect dest)
{
  /* Copy the background bitmap onto the screen: */

  if (zen == 0)
  {
    my_blit(images[IMG_BACKGROUND], &dest, screen, &dest);
  }
  else
  {
    my_blit(zen_background, &dest, screen, &dest);
  }
}


/* Open the option file: */

FILE *open_option_file(char *mode)
{
  char *filename, *home;
  FILE *fi;


#ifndef WIN32
  /* Get home directory (from $HOME variable)... if we can't determine it,
     use the current directory ("."): */

  if (getenv("HOME") != NULL)
    home = getenv("HOME");
  else
    home = ".";


  /* Create the buffer for the filename: */

  filename = (char *) malloc(sizeof(char) * (strlen(home) +
                                             strlen("/.madbomber") + 1));

  strcpy(filename, home);
  strcat(filename, "/.madbomber");
#else
  filename = "madbomber.dat";
#endif


  /* Try opening the file: */

  fi = fopen(filename, mode);

  if (fi == NULL)
  {
    fprintf(stderr, "\nWarning: I could not open the options file ");

    if (strcmp(mode, "r") == 0)
      fprintf(stderr, "for read:");
    else if (strcmp(mode, "w") == 0)
      fprintf(stderr, "for write:");

    fprintf(stderr, "\n%s\n"
            "The error that occured was:\n"
            "%s\n\n", filename, strerror(errno));
  }

  return (fi);
}


/* Show an option image: */

void show_option_img(int horiz, int y, int img)
{
  SDL_Rect dest;


  /* Determine horizontal location: */

  if (horiz == 0)
    dest.x = 220;
  else
    dest.x = WIDTH - (images[img]->w);

  dest.y = y;
  dest.w = images[img]->w;
  dest.h = images[img]->h;


  /* Draw or erase the spot: */

  my_blit(images[img], NULL, screen, &dest);
  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);
}


/* Display a volume meter: */

void show_option_meter(int horiz, int value, int selected)
{
  int img, i, x;
  SDL_Rect dest;


  /* Determine horizontal location: */

  if (horiz == 0)
    x = 220;
  else
    x = WIDTH - ((images[IMG_OPTIONS_0PERCENT]->w) * 9);


  /* Erase meter: */

  dest.x = x;
  dest.y = 312;
  dest.w = (images[IMG_OPTIONS_0PERCENT]->w) * 9;
  dest.h = images[IMG_OPTIONS_0PERCENT]->h;

  my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0x00, 0x00, 0x00));


  /* Draw the meter: */

  for (i = 0; i <= value; i++)
  {
    img = IMG_OPTIONS_0PERCENT + ((i / 2) * 2) + (1 - selected);

    dest.x = x + i * (images[IMG_OPTIONS_0PERCENT]->w);
    dest.y = 312;
    dest.w = images[IMG_OPTIONS_0PERCENT]->w;
    dest.h = images[IMG_OPTIONS_0PERCENT]->h;

    my_blit(images[img], NULL, screen, &dest);
  }


  /* Update the screen: */

  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);
}


/* Draw flying numbers on the screen: */

void draw_flying_numbers(int number, int scale, int r, int g, int b)
{
  SDL_Rect dest;
  int i;

  for (i = 0; i < 7; i++)
  {
    /* If this "light" of the LED is on, then draw it: */

    if (flying_number_layouts[number][i])
    {
      /* Determine where the "light" is: */

      if (i == 0 || i == 1 || i == 3 || i == 4 || i == 6)
        dest.x = 320 + (-scale * 5);
      else
        dest.x = 320 + (scale * 5);

      if (i == 0 || i == 1 || i == 2)
        dest.y = 240 + (-scale * 10);
      else if (i == 3 || i == 4 || i == 5)
        dest.y = 240;
      else if (i == 6)
        dest.y = 240 + (scale * 10);


      /* ...And what shape it is: */

      if (i == 0 || i == 3 || i == 6)
      {
        dest.w = scale * 8;
        dest.h = scale * 2;
      }
      else
      {
        dest.w = scale * 2;
        dest.h = scale * 8;
      }


      /* Draw it: */

      my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, r, g, b));
      addrect(dest);
    }
  }
}


/* Erase flying numbers: */

void erase_flying_numbers(int scale)
{
  SDL_Rect dest;

  dest.x = 320 + (-scale * 5);
  dest.y = 240 + (-scale * 10);
  dest.w = scale * 15;
  dest.h = scale * 22;

  erase(dest);
  addrect(dest);
}


/* High Score Screen: */

int highscorescreen(void)
{
  int done, i, img, y;
  char temp[10];
  SDL_Event event;
  SDL_Keycode keycode;
  SDL_Rect src, dest;


  /* Draw game background: */

  my_blit(images[IMG_BACKGROUND], NULL, screen, NULL);
  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


  /* Clear all spray drips: */

  for (i = 0; i < MAX_SPRAYDRIPS; i++)
  {
    spraydrips[i].alive = 0;
  }


  /* Draw text onto it: */

  quick_spray = 0;

  done = spraytext("HIGH SCORE", 175, IMG_SPRAY_CYAN, 5);

  if (done == 0)
    done = spraytext(highscorer, 225, IMG_SPRAY_BLACK, 7);

  if (done == 0)
  {
    sprintf(temp, "%d", highscore);
    done = spraytext(temp, 300, IMG_SPRAY_BLUE, 7);
  }


  /* Which bomber will we draw? */

  if (highscore >= 10000)
    img = IMG_BOMBER_AMAZED;
  else if (highscore > 5000)
    img = IMG_BOMBER_SAD;
  else
    img = IMG_BOMBER_HAPPY;

  y = 0;


  if (done == 0)
  {
    do
    {
      /* Handle events: */

      while (SDL_PollEvent(&event))
      {
        if (event.type == SDL_EVENT_KEY_DOWN)
        {
          keycode =
            SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

          if (keycode == SDLK_ESCAPE)
            done = 1;
        }
        else if (event.type == SDL_EVENT_QUIT)
          done = 2;
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
          done = 1;
      }


      /* Handle spray drips: */

      handle_spraydrips();


      /* Draw bomber: */

      if (y < 64)
      {
        y++;

        src.x = 0;
        src.y = 0;
        src.w = 32;
        src.h = y;

        dest.x = 500;
        if (y < 61)
          dest.y = 126 - y;
        else
          dest.y = 67;

        dest.w = 32;
        dest.h = y;


        my_blit(images[IMG_BACKGROUND], &dest, screen, &dest);
        my_blit(images[img], &src, screen, &dest);
      }


#ifndef NOSOUND
      /* Keep playing music: */

      if (use_sound == 1)
      {
        if (!MIX_TrackPlaying(track_music))
        {
          MIX_SetTrackAudio(track_music, title_music);
#ifdef VOLUME_SUPPORT
          MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
          MIX_PlayTrack(track_music, mix_opts_forever);
        }
      }
#endif

      SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
      SDL_RenderPresent(renderer);

      SDL_Delay(33);
    }
    while (done == 0);
  }


  /* Return whether or not we're done because the user requested a quit: */

  if (done == 0 || done == 1)
    return (0);
  else
    return (1);
}


/* Animate spraying of text onto the screen: */

int spraytext(char *str, int y, int img, int scale)
{
  int ltr, line, c, x, z;
  SDL_Event event;
  SDL_Keycode keycode;


  /* Play shaking-can noise: */

#ifndef NOSOUND
  if (use_sound == 1)
  {
    if (quick_spray == 0)
    {
      playsound(SND_CAN_SHAKE, 2, 1);

      do
      {
        SDL_Delay(100);
      }
      while (my_Mix_Playing(2));
    }
  }
#endif


  /* Place our virtual cursor (we want each line centered): */

  x = (WIDTH - (strlen(str) * (scale * 6))) / 2;


  /* Draw each letter: */

  for (ltr = 0; ltr < strlen(str); ltr++)
  {
    c = str[ltr];


    /* Where in our graffiti array is this particular character? */

    if (c >= 'A' && c <= 'Z')
      c = c - 'A' + 10;
    else if (c >= '0' && c <= '9')
      c = c - '0';
    else
      c = -1;


    /* If it's a valid character, draw it! */

    if (c != -1)
    {
      for (line = 0; line < 5 && graffiti[c][line][0][0] != -1; line++)
      {
        z = rand() % 6;

        sprayline(graffiti[c][line][0][0] * scale + x,
                  graffiti[c][line][0][1] * scale + y + z,
                  graffiti[c][line][1][0] * scale + x,
                  graffiti[c][line][1][1] * scale + y + z, img);
      }
    }


    /* Move the virtual cursor over one character: */

    x = x + (scale * 6);

    SDL_Delay(30);


    /* Handle events: */

    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_ESCAPE)
          return (1);
        else
          quick_spray = 1;
      }
      else if (event.type == SDL_EVENT_QUIT)
        return (2);
      else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        quick_spray = 1;
    }
  }

  SDL_Delay(100);

#ifndef NOSOUND
  if (use_sound == 1)
  {
    MIX_StopTrack(track_fuse, 0);
  }
#endif

  return (0);
}


/* Draw a line with spray paint: */

void sprayline(int x1, int y1, int x2, int y2, int img)
{
  int x, y, z, steep, e, dx, dy, i;


  /* Play spraying noise: */

#ifndef NOSOUND
  if (use_sound == 1)
  {
    if (quick_spray == 0)
    {
      if (!my_Mix_Playing(2))
        playsound(SND_SPRAY, 2, 1);
    }
  }
#endif


  /* Draw the line: */

  if (x1 == x2)
  {
    /* Vertical line: */

    if (y1 > y2)
    {
      z = y1;
      y1 = y2;
      y2 = z;
    }

    for (y = y1; y <= y2; y++)
      spraydot(x1, y, img);
  }
  else if (y1 == y2)
  {
    /* Horizontal line: */

    if (x1 > x2)
    {
      z = x1;
      x1 = x2;
      x2 = z;
    }

    for (x = x1; x <= x2; x++)
      spraydot(x, y1, img);
  }
  else
  {
    /* Angled line: */

    steep = 0;

    dx = abs(x2 - x1);
    x = ((x2 - x1) > 0) ? 1 : -1;

    dy = abs(y2 - y1);
    y = ((y2 - y1) > 0) ? 1 : -1;


    if (dy > dx)
    {
      steep = 1;

      z = x1;
      x1 = y1;
      y1 = z;

      z = dy;
      dy = dx;
      dx = z;

      z = y;
      y = x;
      x = z;
    }

    e = 2 * dy - dx;

    for (i = 0; i < dx; i++)
    {
      if (steep == 1)
        spraydot(y1, x1, img);
      else
        spraydot(x1, y1, img);

      while (e >= 0)
      {
        y1 = y1 + y;
        e = e - 2 * dx;
      }

      x1 = x1 + x;
      e = e + 2 * dy;
    }

    spraydot(x2, y2, img);
  }
}


/* Spray one dot: */

void spraydot(int x, int y, int img)
{
  SDL_Rect src, dest;


  /* Pick a semi-random spot with a random spray bit: */

  dest.x = x + (rand() % 3);
  dest.y = y + (rand() % 4);
  dest.w = 4;
  dest.h = 4;

  src.x = (rand() % ((images[img]->w) - 4));
  src.y = (rand() % ((images[img]->h) - 4));
  src.w = 4;
  src.h = 4;


  /* Draw it: */

  my_blit(images[img], &src, screen, &dest);

  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);


  /* Pause: */

  spray_count++;

  if ((spray_count % 3) == 0 && quick_spray == 0)
    SDL_Delay(10);


  /* Make a drip: */

  if ((rand() % 10) == 0)
  {
    add_spraydrip(dest.x, dest.y, img);
  }


  /* Handle spray drips: */

  handle_spraydrips();
}


void handle_spraydrips(void)
{
  int i;
  SDL_Rect src, dest;


  for (i = 0; i < MAX_SPRAYDRIPS; i++)
  {
    if (spraydrips[i].alive)
    {
      /* Move drip: */

      spraydrips[i].y++;


      /* Make drip run out of time: */

      spraydrips[i].timer--;

      if (spraydrips[i].timer <= 0)
        spraydrips[i].alive = 0;


      /* Draw spraydrip: */

      src.x = (rand() % ((images[spraydrips[i].img]->w) - 2));
      src.y = (rand() % ((images[spraydrips[i].img]->h) - 2));
      src.w = 2;
      src.h = 2;

      dest.x = spraydrips[i].x;
      dest.y = spraydrips[i].y;
      dest.w = 2;
      dest.h = 2;

      my_blit(images[spraydrips[i].img], &src, screen, &dest);
      SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
      SDL_RenderPresent(renderer);
    }
  }
}


/* Turn a spraydrip on: */

void add_spraydrip(int x, int y, int img)
{
  int found;

  found = (rand() % MAX_SPRAYDRIPS);

  spraydrips[found].alive = 1;
  spraydrips[found].timer = (rand() % 10) + 5;
  spraydrips[found].img = img;
  spraydrips[found].x = x;
  spraydrips[found].y = y;
}


/* Have player sign their name for a high score: */

int sign_highscore(int player)
{
  SDL_Rect src, dest;
  int done, l, draw_text, i;
  SDL_Event event;
  SDL_Keycode keycode;


  /* Draw high score signature screen: */

  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = HEIGHT;

  my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0, 0, 0));


  dest.x = 0;
  dest.y = 0;
  dest.w = WIDTH;
  dest.h = images[IMG_HIGHSCORE_HIGHSCORE]->h;

  my_blit(images[IMG_HIGHSCORE_HIGHSCORE], NULL, screen, &dest);

  SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
  SDL_RenderPresent(renderer);

  strcpy(highscorer, "");
  l = 0;

  done = 0;
  draw_text = 1;

  do
  {
    /* Handle events: */

    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_KEY_DOWN)
      {
        keycode =
          SDL_GetKeyFromScancode(event.key.scancode, event.key.mod, false);

        if (keycode == SDLK_ESCAPE)
          return (0);
        else if (keycode == SDLK_DELETE || keycode == SDLK_BACKSPACE)
        {
          if (l > 0)
          {
            l--;
            highscorer[l] = '\0';

            draw_text = 1;
            playsound(SND_CONFIRM, 0, 1);
          }
        }
        else if ((keycode >= SDLK_A && keycode <= SDLK_Z) ||
                 (keycode >= SDLK_0 && keycode <= SDLK_9) ||
                 keycode == SDLK_SPACE)
        {
          if (l < sizeof(highscorer))
          {
            if (keycode >= SDLK_A && keycode <= SDLK_Z)
              keycode = keycode - SDLK_A + 'A';

            highscorer[l] = keycode;
            l++;
            highscorer[l] = '\0';

            draw_text = 1;
            playsound(SND_SELECT, 0, 1);
          }
        }
        else if (keycode == SDLK_RETURN)
        {
          done = 1;
          playsound(SND_EXPLOSION, 0, 1);
        }
      }
      else if (event.type == SDL_EVENT_QUIT)
        return (2);
    }


    /* Draw text? */

    if (draw_text == 1)
    {
      /* Erase first: */

      dest.x = 0;
      dest.y = 200;
      dest.w = WIDTH;
      dest.h = images[IMG_HIGHSCORE_LETTERS]->h;

      my_fillrect(screen, &dest, SDL_MapSurfaceRGB(screen, 0, 0, 0));


      /* Now draw each letter: */

      for (i = 0; i < strlen(highscorer); i++)
      {
        if (highscorer[i] != ' ')
        {
          if (highscorer[i] >= '0' && highscorer[i] <= '9')
            src.x = ((highscorer[i] - '0') *
                     (images[IMG_HIGHSCORE_LETTERS]->w) / 36);
          else if (highscorer[i] >= 'A' && highscorer[i] <= 'Z')
            src.x = ((highscorer[i] - 'A' + 10) *
                     (images[IMG_HIGHSCORE_LETTERS]->w) / 36);

          src.y = 0;
          src.w = (images[IMG_HIGHSCORE_LETTERS]->w) / 36;
          src.h = images[IMG_HIGHSCORE_LETTERS]->h;

          dest.x = ((WIDTH - (strlen(highscorer) *
                              ((images[IMG_HIGHSCORE_LETTERS]->w) /
                               36)))
                    / 2) + (i * (images[IMG_HIGHSCORE_LETTERS]->w) / 36);
          dest.y = 200;
          dest.w = src.w;
          dest.h = src.h;

          my_blit(images[IMG_HIGHSCORE_LETTERS], &src, screen, &dest);

        }
      }


      /* Update the screen: */

      dest.x = 0;
      dest.y = 200;
      dest.w = WIDTH;
      dest.h = images[IMG_HIGHSCORE_LETTERS]->h;

      SDL_UpdateTexture(screenTexture, NULL, screen->pixels, screen->pitch);
      SDL_RenderClear(renderer);
      SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
      SDL_RenderPresent(renderer);

      draw_text = 0;
    }


#ifndef NOSOUND
    /* Keep playing music: */

    if (use_sound == 1)
    {
      if (!MIX_TrackPlaying(track_music))
      {
        MIX_SetTrackAudio(track_music, highscore_music);
#ifdef VOLUME_SUPPORT
        MIX_SetTrackGain(track_music, (float) music_volume / 8.0);
#endif
        MIX_PlayTrack(track_music, mix_opts_forever);
      }
    }
#endif


    /* Pause: */

    SDL_Delay(50);
  }
  while (done == 0);

  if (done == 0 || done == 1)
    return (0);
  else
    return (1);
}


/* Set the application's icon: */

void seticon(void)
{
  SDL_Surface *icon;

  /* Load icon into a surface: */
  icon = IMG_Load(DATA_PREFIX "images/icon.png");
  if (icon == NULL)
  {
    fprintf(stderr,
            "\nError: I could not load the icon image: %s\n"
            "The Simple DirectMedia error that occured was:\n"
            "%s\n\n", DATA_PREFIX "images/icon.png", SDL_GetError());
    exit(1);
  }

  /* Set icon: */
  SDL_SetWindowIcon(window, icon);

  /* Free icon surface: */
  SDL_DestroySurface(icon);
}


void my_blit(SDL_Surface *src_img, SDL_Rect *src_rect,
             SDL_Surface *dest_img, SDL_Rect *dest_rect)
{
  SDL_BlitSurface(src_img, src_rect, dest_img, dest_rect);
}


void my_fillrect(SDL_Surface *surf, SDL_Rect *dest, Uint32 color)
{
  SDL_FillSurfaceRect(surf, dest, color);
}

MIX_Track *chanToTrack(int chan)
{
  if (chan == 2)
  {
    return (track_fuse);
  }
  else if (chan == 3)
  {
    return (track_sfx2);
  }

  return (track_sfx);
}

#ifndef NOSOUND
/* FIXME: We're doing, and then undoing, a lot of math */
void my_Mix_SetPanning(int chan, int l, int r)
{
#ifdef VOLUME_SUPPORT
  MIX_StereoGains g;

  g.left = ((float) l) / 255.0;
  g.right = ((float) r) / 255.0;
  MIX_SetTrackStereo(chanToTrack(chan), &g);
#endif
}

int my_Mix_Playing(int chan)
{
  return MIX_TrackPlaying(chanToTrack(chan));
}
#endif
