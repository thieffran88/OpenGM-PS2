#include "gm_form.h"
#include <limits.h>
#include <string.h>
static uint32_t le32(const unsigned char *p) {
 return (uint32_t)p[0] | ((uint32_t)p[1]<<8) | ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
}
int gm_form_scan(FILE *f, gm_chunk_cb cb, void *ctx) {
 unsigned char h[8];
 if (!f || fseek(f,0,SEEK_END)) return -1;
 long size=ftell(f);
 if(size<8 || fseek(f,0,SEEK_SET) || fread(h,1,8,f)!=8 || memcmp(h,"FORM",4)) return -1;
 uint64_t end=8ULL+le32(h+4);
 if(end>(uint64_t)size || end>LONG_MAX || end>UINT32_MAX) return -1;
 uint64_t pos=8;
 while(pos<end) {
  if(end-pos<8 || fread(h,1,8,f)!=8) return -1;
  uint32_t n=le32(h+4);
  pos+=8;
  if(n>end-pos) return -1;
  char tag[5]; memcpy(tag,h,4); tag[4]=0;
  if(cb && cb(tag,(uint32_t)pos,n,ctx)) return -1;
  pos+=n;
  if(fseek(f,(long)pos,SEEK_SET)) return -1;
 }
 return 0;
}
