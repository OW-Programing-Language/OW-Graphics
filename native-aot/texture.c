#include "assets.h"
#include <stdlib.h>
int32_t owgfx_texture_new(int32_t w,int32_t h,int32_t rgb){
    if(w<1||h<1||w>2048||h>2048)return 0;
    int id=owgfx_asset_slot(2);if(!id)return 0;
    size_t n=(size_t)w*h;
    unsigned char *p=malloc(n*4);if(!p)return 0;
    for(size_t i=0;i<n;i++){p[i*4]=(rgb>>16)&255;p[i*4+1]=(rgb>>8)&255;p[i*4+2]=rgb&255;p[i*4+3]=255;}
    GLuint t=0;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,p);
    free(p);
    if(glGetError()!=GL_NO_ERROR){glDeleteTextures(1,&t);return 0;}
    textures[id]=(OwTexture){1,w,h,t};return id;
}
int32_t owgfx_texture_pixel(int32_t id,int32_t x,int32_t y,int32_t rgb,int32_t alpha){
    if(!owgfx_texture_valid(id)||x<0||y<0||x>=textures[id].w||y>=textures[id].h||alpha<0||alpha>255)return 0;
    unsigned char p[]={ (rgb>>16)&255,(rgb>>8)&255,rgb&255,alpha };
    glBindTexture(GL_TEXTURE_2D,textures[id].texture);
    glTexSubImage2D(GL_TEXTURE_2D,0,x,y,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
    return glGetError()==GL_NO_ERROR;
}
int32_t owgfx_texture_destroy(int32_t id){
    if(!owgfx_texture_valid(id))return 0;
    for(int i=1;i<ASSET_CAP;i++)if(materials[i].live&&materials[i].texture==id)return 0;
    glDeleteTextures(1,&textures[id].texture);textures[id].live=0;return 1;
}
