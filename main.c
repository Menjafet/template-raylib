#include <stdio.h>
#include "raylib.h"
#include <string.h>
#include <stdlib.h>
#include <limits.h>//properties of the basic types aka CHAR_BIT
#include <stdint.h>
#include <stdbool.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <mach/mach.h>
#include <math.h>

struct point {
  float x;
  float y;
  float z;
};

struct square {
  float x;
  float xi;
  float y;
  float yi;
};

struct cube {
  struct point p1, p2, p3, p4;
  struct point p1_2, p2_2,p3_2, p4_2;
  struct square sq;
  float bz_f;
  float bz_b;
};


char* to_bin(uint8_t val)
{
  //uint8_t(raw binary size) >= unsigned char(can change of size)
  static char buffers[4][2];//4 rows of 9bytes
  static uint8_t ring_index=0;//static=>persist through calls and remember its value
  //static=> initialzed once when the program starts
  
  char* current_buffer = buffers[ring_index];
  ring_index = (ring_index+1) % 4;// 0,1,2,3,0
  

  uint8_t mask=1 << (sizeof (uint8_t) * (CHAR_BIT - 1));
  uint8_t i=0;
  while(mask){
   current_buffer[i++]= (val & mask) ? '1':'0' ;    
   mask >>=1;//pushes until it reaches 0 and breaks
  }
  current_buffer[8]= '\0';
  //  printf("%s \n",current_buffer);
  return current_buffer;  
}

void to_bin_alt(int a,char * out_str ){
  uint8_t mask=1 << (sizeof (uint8_t) * (CHAR_BIT - 1));
  uint8_t i=0; //uint8_t a=0b00000001;
  while(mask){
    // sprintf(s, "%d", (a & mask ? 1:0));//ALSO this appends nicely 
    out_str[i++]= (a & mask) ? '1':'0' ;      
    mask >>=1;//pushes until it reaches 0 and breaks
  }
  out_str[8]= '\0'; //  printf("%s \n",out_str);
}

long memory_usage(void)
{
  struct mach_task_basic_info info;
  mach_msg_type_number_t count= MACH_TASK_BASIC_INFO_COUNT;

  if(task_info(mach_task_self(),  MACH_TASK_BASIC_INFO,(task_info_t)&info, &count)==KERN_SUCCESS)
  {
      return  info.resident_size/1024;
      
  }
  
  return 0;
  
}


long memory_peak_usage(void)
{
  struct rusage usage;//ram usage
  if(getrusage(RUSAGE_SELF, &usage)==0)
    {
      
#ifdef __APPLE__
      // macOs return  maxrss in bytes
      long rss_kb =usage.ru_maxrss/1024; //1.4kb
      
#else
      //linux retrieves in kylobites
      long rss_kb =usage.ru_maxrss;
      
      
#endif
      return rss_kb;
      
    }else
    {
      perror("error retrieving memory usage");
      exit(2);
      
    }
}
//press i shows this data
void numbers_display(int increment, uint8_t bounce,bool up,struct cube * c ){
  
  // printf(" %lu \n",  sizeof (uint64_t)*CHAR_BIT );
  //printf(" %lu \n",  sizeof (uint16_t)*CHAR_BIT );
  //printf(" %lu \n",  sizeof (uint32_t)*CHAR_BIT );
  
    //RAM USAGE
    Color THEME_FONT=GREEN;
    DrawText(TextFormat( "RAM %ld kb",memory_usage()) ,10,30,20,THEME_FONT);
    DrawText(TextFormat( "I=%d",increment) ,10,50,20,THEME_FONT);
    DrawText(TextFormat( "X=%x",increment) ,10,80,20,THEME_FONT);
    DrawText(TextFormat( "B=%s",to_bin(increment)) ,10,110,20,THEME_FONT);    
    DrawText(TextFormat("p1  x=%.2f y=%.2f z=%.2f ",  c->p1.x   ,c->p1.y   ,c->p1.z ), 10  ,140,15,THEME_FONT );
    DrawText(TextFormat("p2  x=%.2f y=%.2f z=%.2f ",  c->p2.x   ,c->p2.y   ,c->p2.z ), 10  ,160,15,THEME_FONT );
    DrawText(TextFormat("p3  x=%.2f y=%.2f z=%.2f ",  c->p3.x   ,c->p3.y   ,c->p3.z ), 10  ,180,15,THEME_FONT );
    DrawText(TextFormat("p4  x=%.2f y=%.2f z=%.2f ",  c->p4.x   ,c->p4.y   ,c->p4.z ), 10  ,200,15,THEME_FONT );
    DrawText(TextFormat("p1_2 x=%.2f y=%.2f z=%.2f ",c->p1_2.x ,c->p1_2.y ,c->p1_2.z ),10 ,220,15,THEME_FONT );
    DrawText(TextFormat("p2_2 x=%.2f y=%.2f z=%.2f ",c->p2_2.x ,c->p2_2.y ,c->p2_2.z ),10 ,240,15,THEME_FONT );
    DrawText(TextFormat("p3_2 x=%.2f y=%.2f z=%.2f ",c->p3_2.x ,c->p3_2.y ,c->p3_2.z ),10 ,260,15,THEME_FONT );
    DrawText(TextFormat("p4_2 x=%.2f y=%.2f z=%.2f ",c->p4_2.x ,c->p4_2.y ,c->p4_2.z ),10 ,280,15,THEME_FONT );


    DrawText(TextFormat("p1   "),  c->p1.x   ,c->p1.y ,2,THEME_FONT );
    DrawText(TextFormat("p2 "),  c->p2.x   ,c->p2.y ,2,THEME_FONT );
    DrawText(TextFormat("p3 "),  c->p3.x   ,c->p3.y ,2,THEME_FONT );
    DrawText(TextFormat("p4"),  c->p4.x   ,c->p4.y ,2,THEME_FONT );
    DrawText(TextFormat("p1_2" ),c->p1_2.x ,c->p1_2.y,2,THEME_FONT );
    DrawText(TextFormat("p2_2" ),c->p2_2.x ,c->p2_2.y,2,THEME_FONT );
    DrawText(TextFormat("p3_2" ),c->p3_2.x ,c->p3_2.y,2,THEME_FONT );
    DrawText(TextFormat("p4_2" ),c->p4_2.x ,c->p4_2.y,2,THEME_FONT );








    
    //    DrawText(TextFormat( "%f ",c->p1.) ,10,110,20,THEME_FONT);    
    if(up){

      DrawText(TextFormat( "I=%d",bounce) ,200,50,20,THEME_FONT);
      DrawText(TextFormat( "%s << 1",to_bin(bounce)) ,200,80,20,THEME_FONT);

    }else{
     
      DrawText(TextFormat( "I=%d",bounce) ,200,50,20,THEME_FONT);
      DrawText(TextFormat( "%s >> 1",to_bin(bounce)) ,200,80,20,THEME_FONT);
    }

 
}

float dz= 0;//offset

void project(struct point* p){
  p->x/=p->z+dz;
  p->y/=p->z+dz;
  
}

void screen(struct point * p ){
  // -1...1=> 0..wh
  project(p);
  p->x= (p->x + 1 )/ 2*GetScreenWidth(); //0...w
  p->y=(1- (p->y + 1 )/ 2)*GetScreenHeight();
}

void rotate_xz(struct point *p, float angle){
  
  float c =cosf(angle);
  float s =sinf(angle);
  
  float original_x=p->x;
  p->x = original_x *c - p->z*s;
  p->z = original_x *s + p->z*c;
  
}

void rotate_cube(struct  cube * c, float angle){

  rotate_xz(&c->p1  ,angle );
  rotate_xz(&c->p2  ,angle );
  rotate_xz(&c->p3  ,angle );
  rotate_xz(&c->p4  ,angle );
  rotate_xz(&c->p1_2, angle );
  rotate_xz(&c->p2_2, angle );
  rotate_xz(&c->p3_2, angle );
  rotate_xz(&c->p4_2, angle );

}

struct cube * get_cube(float gx ,float gy){
  static struct cube buffers [2];//2cubes
  static uint8_t ring_index=0 ;

  struct  cube  *current_buffer=& buffers[ring_index];
  ring_index=(ring_index +1)%2;//0,1,

  struct square sq={.xi=-gx,.x=gx,.y=gy ,.yi= -gy };
  current_buffer->bz_f=-(gx);
  //z=0 is at our eyes
  // current_buffer->bz_b=(gx+0.7)-2;
  current_buffer->bz_b=gx;
  
  current_buffer->p1  =(struct point){.x =sq.x  , .y=sq.y , .z=current_buffer->bz_f };
  current_buffer->p2  =(struct point){.x =sq.xi , .y=sq.y , .z=current_buffer->bz_f };
  current_buffer->p3  =(struct point){.x =sq.x  , .y=sq.yi, .z=current_buffer->bz_f };
  current_buffer->p4  =(struct point){.x =sq.xi , .y=sq.yi, .z=current_buffer->bz_f };
  //second square
  current_buffer->p1_2=(struct point){.x =sq.x , .y=sq.y , .z=current_buffer->bz_b };
  current_buffer->p2_2=(struct point){.x =sq.xi, .y=sq.y , .z=current_buffer->bz_b };
  current_buffer->p3_2=(struct point){.x =sq.x , .y=sq.yi, .z=current_buffer->bz_b };
  current_buffer->p4_2=(struct point){.x =sq.xi, .y=sq.yi, .z=current_buffer->bz_b };

  current_buffer->sq=sq;

  screen(&current_buffer->p1);
  screen(&current_buffer->p2);
  screen(&current_buffer->p3);
  screen(&current_buffer->p4);
  //second square
  screen(&current_buffer->p1_2);
  screen(&current_buffer->p2_2);
  screen(&current_buffer->p3_2);
  screen(&current_buffer->p4_2);
    
  
  return current_buffer;
  
} 

void Draw_cube(struct cube* c, float s ){
  // does the screen
  
  DrawRectangle(c->p1.x   ,c->p1.y    ,s,  s ,GREEN );//x y w h c
  DrawRectangle(c->p2.x   ,c->p2.y   ,s,  s ,GREEN );//x y w h c
  DrawRectangle(c->p3.x   ,c->p3.y   ,s,  s ,GREEN );//x y w h c
  DrawRectangle(c->p4.x   ,c->p4.y   ,s,  s,GREEN );//x y w h c
  DrawRectangle(c->p1_2.x ,c->p1_2.y ,s,  s,GREEN );//x y w h c
  DrawRectangle(c->p2_2.x ,c->p2_2.y ,s,  s,GREEN );//x y w h c
  DrawRectangle(c->p3_2.x ,c->p3_2.y ,s,  s,GREEN );//x y w h c
  DrawRectangle(c->p4_2.x ,c->p4_2.y ,s,  s,GREEN );//x y w h c
  //4DrawL4ne(int startPosX, int startPosY, int endPosX, int endPosY, Color color);
  
  
  DrawLine(c->p1.x,c-> p1.y+(s/2) , c->p2.x,c-> p2.y +(s/2) , GREEN);
  DrawLine(c->p1.x,c-> p1.y+(s/2) , c->p3.x,c-> p3.y +(s/2) , GREEN);
  DrawLine(c->p4.x,c-> p4.y+(s/2) , c->p3.x,c-> p3.y +(s/2) , GREEN);
  DrawLine(c->p4.x,c-> p4.y+(s/2) , c->p2.x,c-> p2.y +(s/2) , GREEN);

  DrawLine(c->p1_2.x,c-> p1_2.y+(s/2) , c->p2_2.x,c-> p2_2.y +(s/2) , GREEN);
  DrawLine(c->p1_2.x,c-> p1_2.y+(s/2) , c->p3_2.x,c-> p3_2.y +(s/2) , GREEN);
  DrawLine(c->p4_2.x,c-> p4_2.y+(s/2) , c->p3_2.x,c-> p3_2.y +(s/2) , GREEN);
  DrawLine(c->p4_2.x,c-> p4_2.y+(s/2) , c->p2_2.x,c-> p2_2.y +(s/2) , GREEN);
  
  DrawLine(c->p1.x,c-> p1.y+(s/2) , c->p1_2.x,c-> p1_2.y +(s/2) , GREEN);
  DrawLine(c->p2.x,c-> p2.y+(s/2) , c->p2_2.x,c-> p2_2.y +(s/2) , GREEN);
  DrawLine(c->p3.x,c-> p3.y+(s/2) , c->p3_2.x,c-> p3_2.y +(s/2) , GREEN);
  DrawLine(c->p4.x,c-> p4.y+(s/2) , c->p4_2.x,c-> p4_2.y +(s/2) , GREEN);
}    
void update_cube(struct cube* c,float angle,float gz,float zcenter){
  struct square sq=c->sq;
  c->bz_f=zcenter;
  //reset all points
  c->p1   = (struct point){.x = sq.x,  .y = sq.y,  .z = c->bz_f};
  c->p2   = (struct point){.x = sq.xi, .y = sq.y,  .z = c->bz_f};
  c->p3   = (struct point){.x = sq.x,  .y = sq.yi, .z = c->bz_f};
  c->p4   = (struct point){.x = sq.xi, .y = sq.yi, .z = c->bz_f};  
  c->p1_2 = (struct point){.x = sq.x,  .y = sq.y,  .z = c->bz_b};
  c->p2_2 = (struct point){.x = sq.xi, .y = sq.y,  .z = c->bz_b};
  c->p3_2 = (struct point){.x = sq.x,  .y = sq.yi, .z = c->bz_b};
  c->p4_2 = (struct point){.x = sq.xi, .y = sq.yi, .z = c->bz_b};
   
  rotate_cube(c,angle);
  //push the cube away along the z axis into the screen distance gz
  c->p1  .z +=gz;
  c->p2  .z +=gz;
  c->p3  .z +=gz;
  c->p4  .z +=gz;
  c->p1_2.z +=gz;
  c->p2_2.z +=gz;
  c->p3_2.z +=gz;
  c->p4_2.z +=gz;
  

  screen(&c->p1 );
  screen(&c->p2 );
  screen(&c->p3 );
  screen(&c->p4 );
  screen(&c->p1_2 );
  screen(&c->p2_2 );
  screen(&c->p3_2 );
  screen(&c->p4_2 );

  
}


int main(void){
  const size_t w =800;
  const size_t h =800;
  
  InitWindow(w, h, "bits demo");
  SetTargetFPS(30);
  int increment=0,push=1,roof=20;
  uint8_t bounce=0b00000001;
  uint8_t l_bound=bounce, r_bound=bounce;
  //push the bits to the last one

  while(0 == (1 & (r_bound >> 7 )  )) r_bound <<= 1;
  bool up=true, display_numbers=true;

  //REFRESH LOGIC
  float timer=0.0f,updateInterval=1.0f;//1sec updates
  struct cube * c=get_cube( 0.4f, 0.4f);
  
  float angle=0.0f;
  float  gz=2.0;
  float  zcenter=0;
  const  uint8_t s=5; 
    
  //  float timer_rotation=0.0f;
  //rn thinks [0][0] is the 0 of the vanishing point
  //  Color THEME_FONT=GREEN ; 
  while( ! WindowShouldClose()){
   
    update_cube(c,angle,gz,zcenter);
    if(IsKeyPressed(KEY_I)) display_numbers=!display_numbers;
    BeginDrawing();
    ClearBackground(BLACK);
    
    if(display_numbers) numbers_display(increment, bounce,up,c);
    Draw_cube(c,s);    
    EndDrawing();
 
    if(IsKeyDown(KEY_W))  dz+=(1/GetFrameTime())/360;
    if(IsKeyDown(KEY_S) ) dz-= (1/GetFrameTime())/360;//smooth sliding into teh viewers eye
    if(IsKeyDown(KEY_A))   angle+=0.1;
    if(IsKeyDown(KEY_D))   angle-=0.1;
    if(IsKeyDown(KEY_Q))   zcenter+=0.1;
    if(IsKeyDown(KEY_E))   zcenter-=0.1;
    if(IsKeyDown(KEY_R))   zcenter=0.0;//reset
    
    // Trigger exactly once every second
    if ((timer+=GetFrameTime()) >= updateInterval)
      {
	timer -= updateInterval; 

	if(display_numbers){
	  increment+= push;
	  if(increment==roof||increment==0){push*=-1; }//bounce 1 to-1
	
	  bounce = up ? (bounce<<1):(bounce>>1);
	  if(bounce >= r_bound) { up=false; bounce=r_bound;}
	  if(bounce <= l_bound) { up=true; bounce=l_bound;}
	}
	
      }
  }
  CloseWindow();
  return 0;
} 
