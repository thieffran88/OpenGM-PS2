#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>
static unsigned char padbuf[256] __attribute__((aligned(64)));
int main(void) {
 SifInitRpc(0);
 SifLoadModule("rom0:SIO2MAN",0,0);
 SifLoadModule("rom0:PADMAN",0,0);
 padInit(0);
 int opened=padPortOpen(0,0,padbuf);
 GSGLOBAL *gs=gsKit_init_global();
 if (!gs) return 1;
 gs->ZBuffering=GS_SETTING_OFF;
 dmaKit_init(D_CTRL_RELE_OFF,D_CTRL_MFD_OFF,D_CTRL_STS_UNSPEC,D_CTRL_STD_OFF,D_CTRL_RCYC_8,1<<DMA_CHANNEL_GIF);
 dmaKit_chan_init(DMA_CHANNEL_GIF);
 gsKit_init_screen(gs);
 gsKit_mode_switch(gs,GS_ONESHOT);
 float x=80,y=100,vy=0;
 float floor=(float)gs->Height-40;
 for (;;) {
  unsigned int keys=0;
  struct padButtonStatus b;
  if(opened) {
   int state=padGetState(0,0);
   if((state==PAD_STATE_STABLE || state==PAD_STATE_FINDCTP1) && padRead(0,0,&b)) keys=(~b.btns)&0xffff;
  }
  float speed=(keys&PAD_SQUARE)?6:3;
  if(keys&PAD_LEFT) x-=speed;
  if(keys&PAD_RIGHT) x+=speed;
  if(x<0) x=0;
  if(x>gs->Width-24) x=gs->Width-24;
  if(y>=floor-32 && (keys&PAD_CROSS)) vy=-10;
  vy+=0.5f; y+=vy;
  if(y>floor-32){y=floor-32;vy=0;}
  gsKit_clear(gs,GS_SETREG_RGBAQ(20,30,50,0x80,0));
  gsKit_prim_sprite(gs,0,floor,gs->Width,gs->Height,1,GS_SETREG_RGBAQ(70,100,70,0x80,0));
  gsKit_prim_sprite(gs,x,y,x+24,y+32,2,GS_SETREG_RGBAQ(230,180,50,0x80,0));
  gsKit_queue_exec(gs);
  gsKit_sync_flip(gs);
 }
}
