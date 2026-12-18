#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <debug.h>
#include <unistd.h>
static unsigned char padbuf[256] __attribute__((aligned(64)));
int main(void) {
 SifInitRpc(0);
 init_scr();
 scr_printf("OpenGM-PS2 v0.0.1\nPS2 startup test\n");
 SifLoadModule("rom0:SIO2MAN",0,0);
 SifLoadModule("rom0:PADMAN",0,0);
 padInit(0);
 if (!padPortOpen(0,0,padbuf)) { scr_printf("Controller initialization failed\n"); SleepThread(); return 0; }
 scr_printf("Press CROSS to test controller\n");
 int shown=0;
 for (;;) {
  struct padButtonStatus buttons;
  int state=padGetState(0,0);
  if ((state==PAD_STATE_STABLE || state==PAD_STATE_FINDCTP1) && padRead(0,0,&buttons)) {
   if (!(buttons.btns & PAD_CROSS) && !shown) { scr_printf("Controller OK!\n"); shown=1; }
  }
  usleep(16000);
 }
}
