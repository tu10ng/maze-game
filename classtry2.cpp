#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include <conio.h>		// for getting keyboard
#include <easyx.h>
#include <graphics.h>		// graphics...

#include <time.h>
#include <mmsystem.h>

#pragma comment(lib, "Winmm.lib"); // music
// https://blog.csdn.net/keilert/article/details/84946782?utm_medium=distribute.pc_relevant.none
// -task-blog-2%7Edefault%7EBlogCommendFromBaidu%7Edefault-5.
// control&depth_1-utm_source=distribute.pc_relevant.none-task-blog-2%7Edefault
// %7EBlogCommendFromBaidu%7Edefault-5.control

// window size
#define WIDTH 1190		// 900 + 190
#define HEIGHT 930		// = framewidth(15) * 2 + 20 * blockwidth(45)

// maze
#define MAZE_SIZE 20 		// 10 * 10
#define ROAD 0
#define WALL 1
int maze[MAZE_SIZE][MAZE_SIZE] = {{1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1},
				  {1, 0, 0, 0,   0, 0, 0, 0,   0, 0, 0, 0,   1, 1, 1, 1,   0, 0, 0, 1},
				  {1, 0, 1, 1,   1, 0, 1, 1,   0, 1, 1, 0,   1, 0, 0, 0,   0, 1, 1, 1},
				  {1, 0, 0, 0,   0, 1, 0, 0,   0, 1, 0, 0,   0, 0, 1, 1,   0, 1, 0, 1},
				  
				  {1, 0, 1, 1,   1, 0, 0, 1,   1, 1, 0, 1,   1, 1, 0, 0,   0, 1, 1, 1},
				  {1, 1, 0, 0,   0, 0, 1, 1,   0, 1, 0, 0,   0, 0, 1, 1,   0, 0, 0, 1},
				  {1, 1, 0, 1,   1, 1, 0, 0,   0, 1, 1, 0,   1, 0, 0, 1,   0, 1, 0, 1},
				  {1, 0, 0, 0,   1, 0, 0, 1,   0, 0, 1, 0,   1, 1, 0, 1,   0, 1, 0, 1},
				  
				  {1, 0, 1, 0,   0, 0, 1, 0,   0, 1, 0, 0,   0, 1, 0, 1,   0, 1, 0, 1},
				  {1, 0, 1, 1,   1, 1, 1, 1,   1, 0, 0, 1,   1, 1, 1, 1,   0, 1, 0, 1},
				  {1, 0, 0, 0,   0, 0, 0, 1,   0, 0, 1, 0,   0, 0, 0, 0,   0, 1, 0, 1},
				  {1, 1, 1, 1,   1, 1, 0, 1,   1, 1, 1, 0,   1, 1, 1, 1,   1, 1, 0, 1},

				  {1, 0, 0, 0,   0, 0, 0, 0,   0, 0, 0, 1,   0, 0, 0, 0,   0, 1, 1, 1},
				  {1, 0, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1,   0, 1, 0, 1,   0, 0, 0, 1},
				  {1, 0, 0, 1,   0, 0, 0, 0,   0, 0, 0, 0,   0, 1, 0, 1,   1, 1, 1, 1},
				  {1, 1, 0, 1,   0, 1, 1, 1,   1, 1, 0, 1,   0, 1, 1, 1,   0, 0, 0, 1},
				  
				  {1, 0, 0, 1,   0, 0, 0, 0,   0, 1, 0, 0,   1, 0, 0, 1,   0, 1, 0, 1},
				  {1, 0, 1, 1,   0, 1, 1, 0,   1, 1, 1, 0,   1, 1, 0, 1,   0, 1, 0, 1},
				  {1, 0, 0, 0,   0, 0, 1, 1,   0, 0, 1, 0,   0, 0, 0, 0,   0, 1, 0, 1},
				  {1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1,   1, 1, 1, 1}

				  
				  
};

int maze_bool[MAZE_SIZE][MAZE_SIZE] = {0};

// structures
// the point of user and end
typedef struct Point
{
  int x;
  int y;
} Point;

// the list for treasures
typedef struct Treasure *TSList;
typedef struct Treasure
{
  int x;
  int y;
  int type;
  TSList next;
} Treasure;
#define BOMB 0
#define DIAMOND 1

typedef struct User
{
  char name[20];
  int score;
} User;
  

// global variables
struct Point beginning { 1, 1 };
struct Point end { MAZE_SIZE - 2, MAZE_SIZE - 2 };
struct Point you { -1, -1 };
TSList head = NULL;

int pre_number_of_treasures;
int number_of_treasures = 0;
int max_posible_of_treasures;
struct User user { "you", 9999 };
IMAGE backgnd, start, add, reduce, save, showts, quit, restart;  
static unsigned int timer_beginning;



// metas
#define OUT_TITLE(x, y, z); {setbkcolor(TRANSPARENT);	\
    for (int i = 0; i <= 3; i++)			\
      {							\
	settextcolor(RGB(100, 100, 100));		\
	settextstyle(WIDTH/9, 0, "微软雅黑");		\
	outtextxy(x + 3*i, y + 3*i, z);			\
      }							\
    settextcolor(WHITE);				\
    settextstyle(WIDTH/9, 0, "微软雅黑");		\
    outtextxy(x + 3, y + 3, z);				\
  }
// buttun messages
#define BUTTON_SIZE (50)	// 50 * 50
#define BUTTON_INTERVAL (80)	// spaces between buttons
#define BUTTON_STARTING_X (WIDTH - 210)	// the x and y of the first button.
#define BUTTON_STARTING_Y (HEIGHT/3)

#define BUTTON(a, b) ((ms.x > a && ms.x < a+BUTTON_SIZE) && (ms.y > b && ms.y < b+BUTTON_SIZE ))
#define START BUTTON(BUTTON_STARTING_X, BUTTON_STARTING_Y)
#define ADD  BUTTON(BUTTON_STARTING_X + BUTTON_INTERVAL, BUTTON_STARTING_Y)
#define REDUCE BUTTON(BUTTON_STARTING_X, BUTTON_STARTING_Y + BUTTON_INTERVAL)
#define SAVE BUTTON(BUTTON_STARTING_X + BUTTON_INTERVAL, BUTTON_STARTING_Y + BUTTON_INTERVAL)
#define SHOWTS BUTTON(BUTTON_STARTING_X, BUTTON_STARTING_Y + 2 * BUTTON_INTERVAL)
#define QUIT BUTTON(BUTTON_STARTING_X + BUTTON_INTERVAL, BUTTON_STARTING_Y + 2 * BUTTON_INTERVAL)

// 15 is the frame's width
#define BLOCK(a, b, color, width) {setfillcolor((color));		\
    solidrectangle(b * width + 15, a * width + 15, (b + 1) * width + 15, (a + 1) * width + 15);	\
  }
#define ELLIPSE(a, b, color, width) {setfillcolor((color));		\
    solidellipse(b * width + 15, a * width + 15, (b + 1) * width + 15, (a + 1) * width + 15); \
  }
	  
#define DRAW_DIAMONDS(a, b) {setfillcolor(BLUE);		\
    POINT pts[] = { {(b) * 45 + 45 / 4 + 15, (a) * 45 + 15},	\
	{(b) * 45 + 45 * 3 / 4 + 15, (a) * 45 + 15},		\
	  {((b) + 1) * 45 + 15, (a) * 45 + 45 / 4 + 15},	\
	    {(b) * 45 + 45 / 2 + 15, ((a) + 1) * 45 + 15},	\
	      {(b) * 45 + 15, (a) * 45 + 45 / 4 + 15} };	\
    solidpolygon(pts,5);					\
  }
  
#define DRAW_BOMBS(a, b) {setfillcolor(RED);				\
    POINT pts[] = { {(b) * 45 + 45 * 3 / 4 + 15, (a) * 45 + 15},	\
	{((b) + 1) * 45 + 15, (a) * 45 + 45 * 1 / 4 + 15},		\
	  {(b) * 45 + 45 * 1 / 4 + 15, ((a) + 1) * 45 + 15},		\
	    {(b) * 45 + 15, (a) * 45 + 45 * 3 / 4 + 15} };		\
    solidpolygon(pts,4);						\
  }

#define DRAW_BUTTONS(dx, dy, color, text)  {				\
    setfillcolor(color);						\
    solidrectangle(BUTTON_STARTING_X + dx * BUTTON_INTERVAL , BUTTON_STARTING_Y + dy * BUTTON_INTERVAL,	\
		   BUTTON_STARTING_X + BUTTON_SIZE + dx * BUTTON_INTERVAL, BUTTON_STARTING_Y + BUTTON_SIZE + dy * BUTTON_INTERVAL); \
    settextcolor(RGB(0, 18, 232));					\
    settextstyle(20, 0, "微软雅黑");					\
    outtextxy(BUTTON_STARTING_X + 10 + dx * BUTTON_INTERVAL , BUTTON_STARTING_Y + 15 + dy * BUTTON_INTERVAL, text); \
  }

#define DRAW_START {DRAW_BUTTONS(0, 0, RGB(63,224,224), "开始");}
#define DRAW_RESTART {DRAW_BUTTONS(0, 0, RGB(63,224,224), "重开");}
#define DRAW_ADD {DRAW_BUTTONS(1, 0, RGB(63,224,224), "添加");}
#define DRAW_REDUCE {DRAW_BUTTONS(0, 1, RGB(63,224,224), "减少");}
#define DRAW_SAVE {DRAW_BUTTONS(1, 1, RGB(63,224,224), "保存");}
#define DRAW_SHOWTS {DRAW_BUTTONS(0, 2, RGB(63,224,224), "显示");}
#define DRAW_QUIT {DRAW_BUTTONS(1, 2, RGB(63,224,224), "退出");}


#define DRAW_START2 {DRAW_BUTTONS(0, 0, RGB(63,150,150), "开始");}
#define DRAW_RESTART2 {DRAW_BUTTONS(0, 0, RGB(63,150,150), "重开");}
#define DRAW_ADD2 {DRAW_BUTTONS(1, 0, RGB(63,150,150), "添加");}
#define DRAW_REDUCE2 {DRAW_BUTTONS(0, 1, RGB(63,150,150), "减少");}
#define DRAW_SAVE2 {DRAW_BUTTONS(1, 1, RGB(63,150,150), "保存");}
#define DRAW_SHOWTS2 {DRAW_BUTTONS(0, 2, RGB(63,150,150), "显示");}
#define DRAW_QUIT2 {DRAW_BUTTONS(1, 2, RGB(63,150,150), "退出");}









// functions
void init_welcome();
void draw_game();
bool update();
// mouse and button activities
bool option_activity(void);

void game_start(void);
void game_add(void);
void game_reduce(void);
void game_save(void);
void game_showts(void);

void restart_game();

int main()
{
  initgraph(WIDTH, HEIGHT);
  setbkmode(TRANSPARENT);
  setbkcolor(RGB(0, 100, 200));
  BeginBatchDraw();

  init_welcome();

  while(1)
    {
      if (!option_activity())
	break;
 
      if (!update())
	break;

      // time showing
      char temp_string[20];
      static unsigned int timer_every_second = time(NULL);
      if (time(NULL) - timer_every_second >= 1)
	{
	  // 只擦除那一部分!!!!
	  //	  draw_game();
	  setfillcolor(RGB(0, 100, 200));
	  clearrectangle(WIDTH - 200, 240, WIDTH - 50, 280);

	  settextcolor(WHITE);
	  settextstyle(30, 0, "黑体");
	  outtextxy(WIDTH - 200, 240, itoa( time(NULL) - timer_beginning, temp_string, 10)); // int to string  	  
	  timer_every_second = time(NULL);
	  FlushBatchDraw();
	}
    }


  mciSendString("stop music", NULL, 0, NULL);
  mciSendString("close music", NULL, 0, NULL);
  EndBatchDraw();
  closegraph();  

  return 0;
}

void init_welcome()
{
  srand((unsigned)time(NULL));
      
  timer_beginning = time(NULL);

  
  InputBox(user.name, 20, "Please enter your name: ");
  if (user.name[0] == 0)
    strcpy(user.name, "User");
  user.score = 0;

  char temp[20];
  InputBox(temp, 20, "Please enter the number of treasures: (default number is 20)");
  if (temp[0] == 0)     //the char '\0' has ascii of 0
    pre_number_of_treasures = 20;
  else
    pre_number_of_treasures =  atoi(temp);

  int *p, count = 0;
  //for(p = maze[i], p < maze[i] + MAZE_SIZE, p++)
  for (p = &maze[0][0]; p <= &maze[MAZE_SIZE-1][MAZE_SIZE-1]; p++)
    {
      if(*p == 0)
	count++;
    }
  count -= 2;			// pass the begin and the end point
  if (pre_number_of_treasures >= count)
    pre_number_of_treasures = count;
  max_posible_of_treasures = count;

  
  // if can go through, set true in maze_bool
  for (int i = 1; i < MAZE_SIZE - 1; i++)
    {
      for (int j = 1; j < MAZE_SIZE - 1; j++)
	{
	  if (  (maze[i-1][j] + maze[i+1][j] == 0 && maze[i][j-1] + maze[i][j+1] == 2) || \
		(maze[i][j-1] + maze[i][j+1] == 0 && maze[i-1][j] + maze[i+1][j] == 2)    )
	    maze_bool[i][j] = 1;
	}
    }

  
  OUT_TITLE(WIDTH/2 * 3/4, HEIGHT/3 - WIDTH/18, "迷　宫");
  FlushBatchDraw();
  mciSendString("open ./data/miaopasi.mp3 alias music", NULL, 0, NULL);
  mciSendString("play music repeat", NULL, 0, NULL);

  Sleep(1000);
  draw_game();
}

bool update()
{
  if ((GetAsyncKeyState(VK_UP) & 1) == 1)
    {
      do{
	if (maze[you.x - 1][you.y] != WALL)
	  you.x -= 1;

	draw_game();
      }
      while (maze_bool[you.x][you.y] != 0);
    }
  if ((GetAsyncKeyState(VK_DOWN) & 1) == 1)
    {
      do{
	if (maze[you.x + 1][you.y] != WALL)
	  you.x += 1;

	draw_game();
      }
      while (maze_bool[you.x][you.y] != 0);
    }
  if ((GetAsyncKeyState(VK_LEFT) & 1) == 1)
    {
      do{
	if (maze[you.x][you.y - 1] != WALL)
	  you.y -= 1;

	draw_game();
      }
      while (maze_bool[you.x][you.y] != 0);
    }
  if ((GetAsyncKeyState(VK_RIGHT) & 1) == 1)
    {
      do{
	if (maze[you.x][you.y + 1] != WALL)
	  you.y += 1;

	draw_game();
      }
      while (maze_bool[you.x][you.y] != 0);
    }

  if ((GetAsyncKeyState(VK_SPACE) & 1) == 1)
    {
      for ( TSList p = head, u = p; p != NULL; u = p, p = p->next)
	{
	  // show bomb or diamond and plus score
	  if (you.x == p->x && you.y == p->y)
	    {
	      int temp_d_score = rand() % 10 + 1; // delta of score, avoid 0
	      char temp_string[20];
	      settextcolor(WHITE);
	      settextstyle(30, 0, "黑体");	      
	      if (p->type == BOMB)
		{
		  mciSendString("open ./data/boom.mp3 alias boom", NULL, 0, NULL);
		  mciSendString("play boom", NULL, 0, NULL);
		  temp_d_score = -temp_d_score; // to print '-' later
		  DRAW_BOMBS(you.x, you.y);
		  outtextxy((you.y + 2) * 45, (you.x - 1) * 45, "BOMB!");

		}
	      else if (p->type == DIAMOND)
		{
		  mciSendString("open ./data/diamond.mp3 alias diamond", NULL, 0, NULL);
		  mciSendString("play diamond", NULL, 0, NULL);
		  DRAW_DIAMONDS(you.x, you.y);
		  outtextxy((you.y + 2) * 45, (you.x - 1) * 45, "好耶!");		  

		}
	      else
		exit(999);

	      user.score += temp_d_score;
	      outtextxy((you.y + 1) * 45, (you.x - 1) * 45, itoa(temp_d_score, temp_string, 10)); // int to string
	      
	      FlushBatchDraw();
	      Sleep(1000);
	      mciSendString("stop boom", NULL, 0, NULL);
	      mciSendString("close boom", NULL, 0, NULL);
	      mciSendString("stop diamond", NULL, 0, NULL);
	      mciSendString("close diamond", NULL, 0, NULL);
  


	      // recover the maze_bool
	      if (  (maze[p->x-1][p->y] + maze[p->x+1][p->y] == 0 && maze[p->x][p->y-1] + maze[p->x][p->y+1] == 2) || \
		    (maze[p->x][p->y-1] + maze[p->x][p->y+1] == 0 && maze[p->x-1][p->y] + maze[p->x+1][p->y] == 2)    )
		maze_bool[p->x][p->y] = 1;
	      else
		maze_bool[p->x][p->y] = 0;
	      
	      if (head->next == NULL)
		{
		  head = NULL;
		  
		  free(p);
		}
	      else if (p == head)
		{
		  head = head->next;
		  free(p);
		}
	      else
		{
		  u->next = p->next;
		  free(p);
		}

	      number_of_treasures--;
	      draw_game();
	      
	      break;
	    }
	  
	}
      
      Sleep(100);
    }


  if (you.x == end.x && you.y == end.y)
    {
      OUT_TITLE(50, 85, "CONGRATULATIONS!");
      FlushBatchDraw();
      Sleep(1000);

      int result = MessageBox(NULL, "是否重新开始?", "提示", MB_ICONINFORMATION | MB_YESNO | MB_SYSTEMMODAL);
      // if yes, restart; if not, continue.
      if (result == IDYES)
	{
	  game_save();	
	  restart_game();
	  return true;
	}
      else
	{
	  game_save();
	  return false;
	}
    }

  return true;
}

void draw_game()
{
  Sleep(30);
  setbkcolor(RGB(0, 100, 200));
  cleardevice();
  
  putimage(0, 0, &backgnd);
  // buttons
  if
    (you.x == -1 && you.y == -1)
    {
      DRAW_START;
    }
  else 
    DRAW_RESTART;

  DRAW_ADD;
  DRAW_REDUCE;
  DRAW_SAVE;
  DRAW_SHOWTS;
  DRAW_QUIT;
  
  // text on the right showing score
  settextcolor(WHITE);
  settextstyle(30, 0, "黑体");
  outtextxy(WIDTH - 200, 40, user.name);
  char temp_string[20];
  outtextxy(WIDTH - 200, 80, itoa(user.score, temp_string, 10)); // int to string
  outtextxy(WIDTH - 200, 120, "treasure:");  
  outtextxy(WIDTH - 200, 160, itoa(number_of_treasures, temp_string, 10)); // int to string
  outtextxy(WIDTH - 200, 200, "time:");  
  outtextxy(WIDTH - 200, 240, itoa( time(NULL) - timer_beginning, temp_string, 10)); // int to string  

  FILE *fp;
  User temp_user[4];
  for (int i = 0; i < 4; i++)
    {
      strcpy(temp_user[i].name, "");
      temp_user[i].score = -1000;
    }
  
  fp = fopen("./data/user.txt", "r");
  if (fp != NULL)
    {
      while(!feof(fp))
	{
	  fscanf(fp, "%d %s", &temp_user[0].score, temp_user[0].name);
	  if (temp_user[0].score >= temp_user[1].score)
	    {
	      //	  temp_user[0].score = temp_user[1].score;
	      //	  temp_user[0].name = temp_user[1].name;
	      //	  temp_user[1].score = temp_user[2].score;
	      //	  temp_user[1].name = temp_user[2].name;
	      temp_user[1].score = temp_user[0].score;
	      strcpy(temp_user[1].name, temp_user[0].name);

	      if (temp_user[1].score >= temp_user[2].score)
		{
		  temp_user[0].score = temp_user[2].score;
		  strcpy(temp_user[0].name, temp_user[2].name);
		  temp_user[2].score = temp_user[1].score;
		  strcpy(temp_user[2].name, temp_user[1].name);
		  temp_user[1].score = temp_user[0].score;
		  strcpy(temp_user[1].name, temp_user[0].name);

		  if (temp_user[2].score >= temp_user[3].score)
		    {
		      temp_user[0].score = temp_user[3].score;
		      strcpy(temp_user[0].name, temp_user[3].name);
		      temp_user[3].score = temp_user[2].score;
		      strcpy(temp_user[3].name, temp_user[2].name);
		      temp_user[2].score = temp_user[0].score;
		      strcpy(temp_user[2].name, temp_user[0].name);
		    }
		}
	    }
	}


      fclose(fp);
      settextcolor(WHITE);
      settextstyle(15, 0, "黑体");
      outtextxy(WIDTH - 250, 540, "high score:");
      settextstyle(30, 0, "黑体");
      for (int i = 1; i <= 3; i++)
	{
	  outtextxy(WIDTH - 250, 560 + (i - 1) * 40, temp_user[4-i].name);
	  outtextxy(WIDTH - 100, 560 + (i - 1) * 40, itoa(temp_user[4-i].score, temp_string, 10)); // int to string
	}
  
    }


  settextcolor(WHITE);
  settextstyle(14, 0, "黑体");
  outtextxy(WIDTH - 250, HEIGHT - 140, "点击\"开始\"开始游戏. ");
  outtextxy(WIDTH - 250, HEIGHT - 120, "开始按钮会变成重新开始");
  outtextxy(WIDTH - 250, HEIGHT - 100, "玩家会自动停在岔路口,或者花上");
  outtextxy(WIDTH - 250, HEIGHT - 80, "在花上按空格来拾取花下的物品");    
  outtextxy(WIDTH - 250, HEIGHT - 60, "\"显示\"会显示所有宝石炸弹三秒");    
  outtextxy(WIDTH - 250, HEIGHT - 40, "宝石和炸弹的分数是随机的");    

  // maze
  for (int i = 0; i < MAZE_SIZE; i++)
    {
      for (int j = 0; j < MAZE_SIZE; j++)
	{
	  if (maze[i][j] == WALL)
	    {
	      BLOCK(i, j, RGB(0,100,0), 45);
	    }
	  
	  else if (maze[i][j] == ROAD)
	    {
	      BLOCK(i, j, BROWN, 45);
	    }

	  // end point
	  BLOCK(end.x, end.y, RGB(100, 0, 0), 45);

	  // treasures
	  for (TSList p = head; p != NULL; p = p->next)
	    {
 	      if (i == p->x && j == p->y)
		{
		  setfillcolor(YELLOW); 
		  solidellipse(p->y * 45 + 15 + 17, p->x * 45 + 15 + 17, (p->y + 1) * 45 + 15 - 17, (p->x + 1) * 45 + 15 - 17);
		  for (int k = 0; k < 11; k++)
		    {
		      setfillcolor(HSVtoRGB(360 * k / 11, 1, 0.7));
		      //setfillcolor((k % 2) ? RED : BLUE);
		      solidpie(j * 45 + 15, i * 45 + 15, (j + 1) * 45 + 15, (i + 1) * 45 + 15, 6.3/11 * k, 6.3/11 * k + 6.3/(11*2));
		    }
		  //ELLIPSE(RED, 45);
		}
	    }

	  // you point
	  ELLIPSE(you.x, you.y, YELLOW, 45);
	}

    }


  
  FlushBatchDraw();
  
}

bool option_activity(void)
{
  MOUSEMSG ms;
  if (MouseHit())
    {
      ms = GetMouseMsg();

      if (START)
	{
	  if (you.x == -1)
	    {DRAW_START2;}
	  else
	    {DRAW_RESTART2;}
	  FlushBatchDraw();
	}
      else
	{
	  if (you.x == -1)
	    {DRAW_START;}
	  else
	    {DRAW_RESTART;}
	  FlushBatchDraw();
	}

      if (ADD)
	{DRAW_ADD2;FlushBatchDraw();}
      else
	{DRAW_ADD;FlushBatchDraw();}

      if (REDUCE)
	{DRAW_REDUCE2;FlushBatchDraw();}
      else
	{DRAW_REDUCE;FlushBatchDraw();}

      if (SAVE)
	{DRAW_SAVE2;FlushBatchDraw();}
      else
	{DRAW_SAVE;FlushBatchDraw();}	

      if (SHOWTS)
	{DRAW_SHOWTS2;FlushBatchDraw();}
      else
	{DRAW_SHOWTS;FlushBatchDraw();}

      if (QUIT)
	{DRAW_QUIT2;FlushBatchDraw();}
      else
	{DRAW_QUIT;FlushBatchDraw();}

      if (ms.uMsg == WM_LBUTTONUP)
	//if (ms.mkLButton)
	{
	  if (START)
	    game_start();

	  else if (ADD)
	    game_add();

	  else if (REDUCE)
	    game_reduce();

	  else if (SAVE)
	    game_save();

	  else if (SHOWTS)
	    game_showts();

	  else if (QUIT)
	    {
	      int result = MessageBox(NULL, "是否退出?", "提示", MB_ICONINFORMATION | MB_YESNO | MB_SYSTEMMODAL);
	      if (result == IDYES)
		{
		  game_save();
		  return false;		// also can use exit(0) instead 
		}
	    }

	  else
	    return true;
	}
      else
	return true;
    }
  return true;
}

///////////////////////////////////////
// Bottons'(on the right) activities //
///////////////////////////////////////
void game_start(void)
{
  static int game_start_flag = 0;

  if (game_start_flag == 1)
    {
      int result = MessageBox(NULL, "是否重新开始?", "提示", MB_ICONINFORMATION | MB_YESNO | MB_SYSTEMMODAL);
      // if yes, restart; if not, continue.
      if (result == IDYES)
	restart_game();
    }

  // fist time running, add treasures and set person from (-1, -1) to (1, 1)
  else
    {
      game_start_flag = 1;

      // add treasures
      for (int i = 0; i < pre_number_of_treasures; i++)
	game_add();
      
      you.x = beginning.x;
      you.y = beginning.y;

      draw_game();
    }
  
}

void game_add()
{
  number_of_treasures++;	// everytime a call will +1;
  if (number_of_treasures > max_posible_of_treasures)
    {
      number_of_treasures--;
      return;
    }
  
  TSList p = NULL;
  int randomnumber1, randomnumber2;

  // the  treasure cant be on walls or beginnings or ends
  int list_flag = 0;
  while (list_flag != 1)
    {
      while (maze[(randomnumber1 = rand() % MAZE_SIZE)][(randomnumber2 = rand() % MAZE_SIZE)] != ROAD || \
	     ((you.x == -1 && you.y == -1) ? (randomnumber1 == beginning.x && randomnumber2 == beginning.y) : (randomnumber1 == you.x && randomnumber2 == you.y))  || \
	     (randomnumber1 == end.x && randomnumber2 == end.y))
	Sleep(1);
		  

      if (head == NULL)
	{
	  list_flag = 1;
	  break;
	}
      
      for (TSList v = head; v != NULL; v = v->next)
	{
	  if (randomnumber1 == v->x && randomnumber2 == v->y)
	    {
	      list_flag = 0;
	      break;
	    }
	  else
	    {
	      list_flag = 1;
	    }
	  
	}
    }

  // add p to list
  p = (TSList)malloc(sizeof(Treasure));
  if (p == NULL)
    exit(999);

  p->x = randomnumber1;
  p->y = randomnumber2;
  p->type =rand() % 2;

  // for you to stop in the treasure
  maze_bool[randomnumber1][randomnumber2] = 0;

  
  if (head == NULL)
    p->next = NULL;

  else
    p->next = head;
	
  head = p;

  draw_game();
}


void game_reduce(void)
{
  if (number_of_treasures <= 0)
    return;

  number_of_treasures--;
  
  TSList p = head;

  if (head != NULL)
    {
      head = head->next;

      // recover the maze_bool
      if (  (maze[p->x-1][p->y] + maze[p->x+1][p->y] == 0 && maze[p->x][p->y-1] + maze[p->x][p->y+1] == 2) || \
	    (maze[p->x][p->y-1] + maze[p->x][p->y+1] == 0 && maze[p->x-1][p->y] + maze[p->x+1][p->y] == 2)    )
	maze_bool[p->x][p->y] = 1;
      else
	maze_bool[p->x][p->y] = 0;

      free(p);
    }

  draw_game();
}

void game_save(void)
{
  FILE *fp;

  fp = fopen("./data/user.txt", "a");
  if (fp == NULL)
    return ;

  fprintf(fp, "%d %s\n", user.score, user.name);

  settextcolor(WHITE);
  settextstyle(30, 0, "黑体");	      
  outtextxy(WIDTH - 250, HEIGHT - 200, "SAVED!");
  FlushBatchDraw();

  Sleep(500);
  fclose(fp);

  draw_game();
  
  
}

void game_showts(void)
{
  // avoid the sleep 2s while no treasures
  if (number_of_treasures == 0)
    return;

  // don't draw the treasures for now
  TSList p = head;
  head = NULL;
  draw_game();
  head = p;

  // draw treasures
  for ( TSList p = head, u = p; p != NULL; u = p, p = p->next)
    {
      // show treasures
      if (p->type == BOMB)
	{
	  DRAW_BOMBS(p->x, p->y);
	}
      else if (p->type == DIAMOND)
	{
	  DRAW_DIAMONDS(p->x, p->y);
	}
      else
	exit(999);

    }
  FlushBatchDraw();
  Sleep(2000);

  draw_game();
	      
}

void restart_game()
{
  cleardevice();

  // free treasure
  if (head != NULL)
    {
      for (TSList p = head; head->next != NULL; p = head)
	{
	  head = head->next;
	  free(p);
	}

      free(head);
      head = NULL;
    }

  // add
  number_of_treasures = 0;
  for (int i = 0; i < pre_number_of_treasures; i++)
    game_add();


  you.x = beginning.x;
  you.y = beginning.y;
  user.score = 0;  
  draw_game();
}
  
  












