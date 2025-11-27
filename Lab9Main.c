// Lab9Main.c
// Runs on MSPM0G3507
// Lab 9 ECE319K
// Your name
// Last Modified: 04/21/2025

//#include <cstdlib>
#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/TExaS.h"
#include "../inc/Timer.h"
#include "../inc/ADC1.h"
#include "../inc/DAC5.h"
#include "../inc/Arabic.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "Sound.h"
#include "images/images.h"
#include <stdlib.h>
#include <time.h>

int getRandomval(void) {
  return (rand() % (70 - 5 + 1)) + 5;
}

// #define ROWS 6
// #define COLS 7



// ****note to ECE319K students****
// the data sheet says the ADC does not work when clock is 80 MHz
// however, the ADC seems to work on my boards at 80 MHz
// I suggest you try 80MHz, but if it doesn't work, switch to 40MHz
void PLL_Init(void){ // set phase lock loop (PLL)
  // Clock_Init40MHz(); // run this line for 40MHz
  Clock_Init80MHz(0);   // run this line for 80MHz
}

Arabic_t ArabicAlphabet[]={
alif,ayh,baa,daad,daal,dhaa,dhaal,faa,ghayh,haa,ha,jeem,kaaf,khaa,laam,meem,noon,qaaf,raa,saad,seen,sheen,ta,thaa,twe,waaw,yaa,zaa,space,dot,null
};
Arabic_t Hello[]={alif,baa,ha,raa,meem,null}; // hello
Arabic_t WeAreHonoredByYourPresence[]={alif,noon,waaw,ta,faa,raa,sheen,null}; // we are honored by your presence
int main0(void){ // main 0, demonstrate Arabic output
  Clock_Init80MHz(0);
  LaunchPad_Init();
  ST7735_InitR(INITR_GREENTAB);
  ST7735_FillScreen(ST7735_WHITE);
  Arabic_SetCursor(0,15);
  Arabic_OutString(Hello);
  Arabic_SetCursor(0,31);
  Arabic_OutString(WeAreHonoredByYourPresence);
  Arabic_SetCursor(0,63);
  Arabic_OutString(ArabicAlphabet);
  while(1){
  }
}
uint32_t M=1;
uint32_t Random32(void){
  M = 1664525*M+1013904223;
  return M;
}
uint32_t Random(uint32_t n){
  return (Random32()>>16)%n;
}


// games  engine runs at 30Hz
uint8_t TExaS_LaunchPadLogicPB27PB26(void){
  return (0x80|((GPIOB->DOUT31_0>>26)&0x03));
}

typedef enum {English, Spanish, Portuguese, French} Language_t;
Language_t myLanguage=English;
typedef enum {HELLO, GOODBYE, LANGUAGE} phrase_t;
const char Hello_English[] ="Hello";
const char Hello_Spanish[] ="\xADHola!";
const char Hello_Portuguese[] = "Ol\xA0";
const char Hello_French[] ="All\x83";
const char Goodbye_English[]="Goodbye";
const char Goodbye_Spanish[]="Adi\xA2s";
const char Goodbye_Portuguese[] = "Tchau";
const char Goodbye_French[] = "Au revoir";
const char Language_English[]="English";
const char Language_Spanish[]="Espa\xA4ol";
const char Language_Portuguese[]="Portugu\x88s";
const char Language_French[]="Fran\x87" "ais";
const char *Phrases[3][4]={
  {Hello_English,Hello_Spanish,Hello_Portuguese,Hello_French},
  {Goodbye_English,Goodbye_Spanish,Goodbye_Portuguese,Goodbye_French},
  {Language_English,Language_Spanish,Language_Portuguese,Language_French}
};

Language_t lang;
const char done_E[] = "U LOST!";
const char Score_E[] = "Score: ";
const char done_S[] = "Juego Terminado";
const char Score_S[] = "Puntaje ";
const char *langua[2][2] = {
  {done_E, done_S},
  {Score_E, Score_S}
};
// use main1 to observe special characters
int main1(void){ // main1
    char l;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitR(INITR_GREENTAB);
  ST7735_FillScreen(0x0000);            // set screen to black
  for(phrase_t myPhrase=HELLO; myPhrase<= GOODBYE; myPhrase++){
    for(Language_t myL=English; myL<= French; myL++){
         ST7735_OutString((char *)Phrases[LANGUAGE][myL]);
      ST7735_OutChar(' ');
         ST7735_OutString((char *)Phrases[myPhrase][myL]);
      ST7735_OutChar(13);
    }
  }
  Clock_Delay1ms(3000);
  ST7735_FillScreen(0x0000);       // set screen to black
  l = 128;
  while(1){
    Clock_Delay1ms(2000);
    for(int j=0; j < 3; j++){
      for(int i=0;i<16;i++){
        ST7735_SetCursor(7*j+0,i);
        ST7735_OutUDec(l);
        ST7735_OutChar(' ');
        ST7735_OutChar(' ');
        ST7735_SetCursor(7*j+4,i);
        ST7735_OutChar(l);
        l++;
      }
    }
  }
}

// use main2 to observe graphics
int main2(void){ // main2
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitR(INITR_GREENTAB);
    //note: if you colors are weird, see different options for
    // ST7735_InitR(INITR_REDTAB); inside ST7735_InitPrintf()
  ST7735_FillScreen(ST7735_GREEN);
  ST7735_DrawBitmap(22, 159, PlayerShip0, 18,8); // player ship bottom
  ST7735_DrawBitmap(53, 151, Bunker0, 18,5);
  ST7735_DrawBitmap(42, 159, PlayerShip1, 18,8); // player ship bottom
  ST7735_DrawBitmap(62, 159, PlayerShip2, 18,8); // player ship bottom
  ST7735_DrawBitmap(82, 159, PlayerShip3, 18,8); // player ship bottom
  ST7735_DrawBitmap(0, 9, SmallEnemy10pointA, 16,10);
  ST7735_DrawBitmap(20,9, SmallEnemy10pointB, 16,10);
  ST7735_DrawBitmap(40, 9, SmallEnemy20pointA, 16,10);
  ST7735_DrawBitmap(60, 9, SmallEnemy20pointB, 16,10);
  ST7735_DrawBitmap(80, 9, SmallEnemy30pointA, 16,10);

  for(uint32_t t=500;t>0;t=t-5){
    SmallFont_OutVertical(t,104,6); // top left
    Clock_Delay1ms(50);              // delay 50 msec
  }
  ST7735_FillScreen(0x0000);   // set screen to black
  ST7735_SetCursor(1, 1);
  ST7735_OutString("GAME OVER");
  ST7735_SetCursor(1, 2);
  ST7735_OutString("Nice try,");
  ST7735_SetCursor(1, 3);
  ST7735_OutString("Earthling!");
  ST7735_SetCursor(2, 4);
  ST7735_OutUDec(1234);
  while(1){
  }
}

// use main3 to test switches and LEDs
int main3(void){ // main3
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  while(1){
    // write code to test switches and LEDs
    
  }
}
// use main4 to test sound outputs
int main4(void){ uint32_t last=0,now;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  Sound_Init();  // initialize sound
  TExaS_Init(ADC0,6,0); // ADC1 channel 6 is PB20, TExaS scope
  __enable_irq();
  while(1){
    now = Switch_In(); // one of your buttons
    if((last == 0)&&(now == 1)){
      Sound_Shoot(); // call one of your sounds
    }
    if((last == 0)&&(now == 2)){
      Sound_Killed(); // call one of your sounds
    }
    if((last == 0)&&(now == 4)){
      Sound_Explosion(); // call one of your sounds
    }
    if((last == 0)&&(now == 8)){
      Sound_Fastinvader1(); // call one of your sounds
    }
    // modify this to test all your sounds
  }
}
uint32_t laseractive = 0;
uint32_t score = 0;
volatile uint32_t slideplot = 0;
uint32_t flag = 1;
uint32_t end = 0;
uint32_t respawn = 0;
struct ship {
  uint16_t *pic;
  int32_t posx;
  int32_t posy;
  int32_t w;
  int32_t l;
  int32_t health;
  int32_t vx;
  int32_t vy;
  int32_t prevx;
  int32_t prevy;
};
typedef struct ship ship_t;

ship_t bguys;
ship_t me;
ship_t laser;



void bguys_init(void) {
  bguys.pic = SmallEnemy30pointA;
  bguys.health = 1;
  bguys.w = 16;
  bguys.l = 10;
  bguys.posx = getRandomval();
  bguys.posy = 5;
  bguys.vx = 0;
  bguys.vy = 2;
  bguys.prevx = bguys.posx;
  bguys.prevy = bguys.posy;
}

void me_init(void) {
  me.pic = PlayerShip0;
  me.health = 2;
  me.w = 18;
  me.l = 8;
  me.posx = 0;
  me.posy = 155;
  me.vx = 0;
  me.vy = 0;
   me.prevx = me.posx;
  me.prevy = me.posy;
}

void laser_init(void) {
  laser.pic = ycoin;
  laser.w = 16;
  laser.l = 16;
  laser.health = 1;
  laser.posx = 0;
  laser.posy = 0;
  laser.vx = 0;
  laser.vy = 0;
  laser.prevx = laser.posx;
  laser.prevy = laser.posy;
}

void shoot_laser(void) {
  Clock_Delay1ms(15);
  uint32_t check = Switch_In();
  if(check != 0) {
    if(laseractive != 1) {
      laseractive = 1;
      laser.posx = me.posx + (me.w/2 - laser.w/2);
      laser.posy = me.posy;
      laser.vy = -4;
      Sound_Shoot();
    }
  }
}

void laserhit(void) {
  if(laseractive == 0) {
    return;
  }
  if(laseractive == 1) {
    laser.posy += laser.vy;
  }
  if(laser.posy <= 30) {
    laseractive = 0;
  }
  if(bguys.health > 0 && (laser.posx <  bguys.posx + bguys.w) &&   // laser left 
    (laser.posx + laser.w > bguys.posx) &&   // laser right 
    (laser.posy <  bguys.posy + bguys.l) &&   // laser top
    (laser.posy + laser.l > bguys.posy)) {
      bguys.health = 0;
      Sound_Explosion();
      Clock_Delay1ms(1);
      Sound_Explosion();
      laseractive = 0;
      score += 1;
      respawn = 1;
  }
}

void cont(void) {
bguys.prevx = bguys.posx;
bguys.prevy = bguys.posy;
if(respawn ==1) {
    bguys_init();
    respawn = 0;
  }
  slideplot = ADCin();
  Clock_Delay1ms(10);
  me.prevx = me.posx;
  me.posx = slideplot>>5;
  if(bguys.health == 1) {
    if(bguys.posy > 150) {
      bguys.health = 0;
      Sound_Killed();
      end = 1;
    }
    else {
      bguys.posy += bguys.vy;
    }
  }

  if (laseractive == 1) {
  laser.prevx = laser.posx;
  laser.prevy = laser.posy;
  laser.posy += laser.vy;
}
  if(laser.posy < -1) {
    laseractive = 0;
  }
  laserhit();
}

void draw(void){
   
    ST7735_DrawBitmap(me.prevx,   me.prevy,   PlayerShipBlank,       me.w,   me.l);
    ST7735_DrawBitmap(bguys.prevx, bguys.prevy, SmallEnemyBlank,  bguys.w, bguys.l);
    ST7735_DrawBitmap(laser.prevx, laser.prevy, LaserBlank,       laser.w, laser.l);


    ST7735_DrawBitmap(me.posx,     me.posy,     me.pic,      me.w,   me.l);

    if (bguys.health){
        ST7735_DrawBitmap(bguys.posx, bguys.posy, bguys.pic,  bguys.w, bguys.l);
    }

    if (laseractive){
        ST7735_DrawBitmap(laser.posx, laser.posy, laser.pic, laser.w, laser.l);
    }
}






// ALL ST7735 OUTPUT MUST OCCUR IN MAIN
int main(void){
    __disable_irq();
    PLL_Init();
    LaunchPad_Init();
    SysTick_IntArm(400000,2);;
    ST7735_InitR(INITR_GREENTAB);
    ST7735_FillScreen(ST7735_BLACK);
    ADCinit();     // PB18 ADC
    Switch_Init();
    LED_Init();
    Sound_Init();
    me_init(); bguys_init(); laser_init();
    TExaS_Init(0,0,&TExaS_LaunchPadLogicPB27PB26);

    
     ST7735_OutString("*Espanol ");
     ST7735_OutString("or ");
      ST7735_OutString("*English ");
      uint32_t but = 0;
    while(but == 0) {
     but = Switch_In();
      if(but == 2) {
        //spanish
      }
      else if(but == 1) {
        //English
      }
    }
    // 30Hz game tick on TimerG12
    ST7735_FillScreen(ST7735_BLACK);
    TimerG12_IntArm(80000000/30, 3);;
    __enable_irq();
    ST7735_FillScreen(0x0000);
    // game loop
    while (1) {
        if (flag == 1) {
            draw();
            flag = 0;
        }
       if(end == 1) {
         ST7735_FillScreen(0x0000);
          if(but == 2) {
            ST7735_SetCursor(1,3);
            ST7735_OutString("Juego Terminado! ");
            ST7735_SetCursor(1,6);
            ST7735_OutString("Puntaje ");
            ST7735_OutUDec(score);
          }
          else {
           ST7735_SetCursor(1,3);
            ST7735_OutString("You LOSE! Loser ");
            ST7735_SetCursor(1,6);
            ST7735_OutString("Score ");
            ST7735_OutUDec(score);
            Sound_Explosion();
              Sound_Highpitch();
                Sound_Highpitch();
                  Sound_Highpitch();
                    Sound_Highpitch();
                    Sound_Highpitch();
          }
      while(1) {
         Sound_Womp();
      }
        }
    }
}

void TIMG12_IRQHandler(void){
  uint32_t check = 0;
  if((TIMG12->CPU_INT.IIDX) == 1) {
      check = Switch_In();
      if(laseractive == 0) {
        shoot_laser();
      }
      cont();
      flag = 1;
  }
  }


