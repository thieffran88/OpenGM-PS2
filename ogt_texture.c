#include "ogt_texture.h"
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <stdint.h>
int ogt_load(GSGLOBAL *gs, GSTEXTURE *tex, const char *path) {
 unsigned char h[12];
 FILE *f=fopen(path,"rb");
 if(!f) return -1;
 if(fread(h,1,12,f)!=12 || memcmp(h,"OGT1",4)) { fclose(f); return -1; }
 unsigned w=h[4]|(h[5]<<8), height=h[6]|(h[7]<<8);
 uint32_t n=(uint32_t)h[8]|((uint32_t)h[9]<<8)|((uint32_t)h[10]<<16)|((uint32_t)h[11]<<24);
 if(!w || !height || w>512 || height>512 || n!=w*height*4) { fclose(f); return -1; }
 memset(tex,0,sizeof(*tex));
 tex->Width=w; tex->Height=height; tex->PSM=GS_PSM_CT32; tex->Filter=GS_FILTER_NEAREST;
 unsigned size=gsKit_texture_size_ee(w,height,tex->PSM);
 if(size<n) size=n;
 tex->Mem=memalign(128,(size+127)&~127u);
 if(!tex->Mem) { fclose(f); return -1; }
 memset(tex->Mem,0,(size+127)&~127u);
 if(fread(tex->Mem,1,n,f)!=n) { fclose(f); free(tex->Mem); tex->Mem=NULL; return -1; }
 fclose(f);
 tex->Vram=gsKit_vram_alloc(gs,gsKit_texture_size(w,height,tex->PSM),GSKIT_ALLOC_USERBUFFER);
 if(tex->Vram==GSKIT_ALLOC_ERROR) { free(tex->Mem); tex->Mem=NULL; return -1; }
 gsKit_texture_upload(gs,tex);
 return 0;
}
