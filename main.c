#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>
#include "gm_form.h"
#include "ogt_texture.h"
#include <string.h>
#include <malloc.h>
#include <stdlib.h>
static int demo_texture(GSGLOBAL *gs,GSTEXTURE *t) {
 memset(t,0,sizeof(*t));
 t->Width=64; t->Height=32; t->PSM=GS_PSM_CT32; t->Filter=GS_FILTER_NEAREST;
 t->Mem=memalign(128,64*32*4);
 if(!t->Mem) return -1;
 unsigned char *p=(unsigned char *)t->Mem;
 for(int y=0;y<32;y++) for(int x=0;x<64;x++) {
  int i=(y*64+x)*4; int tile=((x/8+y/8)&1);
  p[i]=x<32?(tile?240:40):(tile?40:240);
  p[i+1]=tile?200:100; p[i+2]=tile?40:220; p[i+3]=128;
 }
 t->Vram=gsKit_vram_alloc(gs,gsKit_texture_size(64,32,t->PSM),GSKIT_ALLOC_USERBUFFER);
 if(t->Vram==GSKIT_ALLOC_ERROR){free(t->Mem);t->Mem=NULL;return -1;}
 gsKit_texture_upload(gs,t);return 0;
}
static int report_chunk(const char tag[5], uint32_t offset, uint32_t size, void *ctx) {
 unsigned int *flags=ctx;
 printf("GM %.4s offset=%lu size=%lu\n",tag,(unsigned long)offset,(unsigned long)size);
 if(!strcmp(tag,"TXTR")) *flags|=1;
 if(!strcmp(tag,"SPRT")) *flags|=2;
 if(!strcmp(tag,"CODE")) *flags|=4;
 return 0;
}
static int probe_data(int argc,char **argv,unsigned int *flags) {
 const char *path=(argc>1 && argv[1])?argv[1]:"host:data.win";
 FILE *f=fopen(path,"rb");
 if(!f) { printf("GameMaker data not found: %s\n",path); return 0; }
 int result=gm_form_scan(f,report_chunk,flags);
 fclose(f);
 printf("GameMaker scan: %s\n",result?"invalid":"OK");
 return result?-1:1;
}
static unsigned char padbuf[256] __attribute__((aligned(64)));
int main(int argc,char **argv) {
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
 unsigned int flags=0;
 int scan=probe_data(argc,argv,&flags);
 GSTEXTURE texture;
 const char *texture_path=(argc>2 && argv[2])?argv[2]:"host:test.ogt";
 int textured=ogt_load(gs,&texture,texture_path)==0;
 int atlas=0;
 if(!textured){textured=demo_texture(gs,&texture)==0;atlas=textured;}
 unsigned frame=0;
 printf("Texture: %s\n",textured?"loaded":"not loaded");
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
  if(textured) {
   if(keys&(PAD_LEFT|PAD_RIGHT)) frame++; else frame=0;
   float u=atlas?((frame/8)%2)*32:0;
   float right=atlas?u+32:texture.Width;
   gsKit_prim_sprite_texture(gs,&texture,x,y,u,0,x+24,y+32,right,texture.Height,2,GS_SETREG_RGBAQ(128,128,128,128,0));
  } else {
   gsKit_prim_sprite(gs,x,y,x+24,y+32,2,GS_SETREG_RGBAQ(230,180,50,0x80,0));
  }
  u64 status=scan>0?GS_SETREG_RGBAQ(40,220,80,0x80,0):scan<0?GS_SETREG_RGBAQ(220,40,40,0x80,0):GS_SETREG_RGBAQ(180,180,180,0x80,0);
  gsKit_prim_sprite(gs,8,8,28,28,3,status);
  if(scan>0) for(int i=0;i<3;i++) {
   u64 color=(flags&(1u<<i))?GS_SETREG_RGBAQ(40,220,80,0x80,0):GS_SETREG_RGBAQ(90,90,90,0x80,0);
   gsKit_prim_sprite(gs,36+i*24,8,56+i*24,28,3,color);
  }
  gsKit_queue_exec(gs);
  gsKit_sync_flip(gs);
 }
}
