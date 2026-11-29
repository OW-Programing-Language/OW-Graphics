#include "graphics.h"

int32_t owgfx_rect(int32_t x,int32_t y,int32_t w,int32_t h,int32_t rgb) {
    int width=owgfx_width(),height=owgfx_height();
    if(width<1||height<1||w<0||h<0)return 0;
    if(w==0||h==0)return 1;
    float l=2.f*x/width-1.f, r=2.f*((float)x+w)/width-1.f;
    float t=1.f-2.f*y/height, b=1.f-2.f*((float)y+h)/height;
    float v[]={l,t,0,l,b,0,r,b,0,l,t,0,r,b,0,r,t,0};
    return owgfx_submit(v,6,0,0,0,0,1,rgb);
}
int32_t owgfx_cube(int32_t x,int32_t y,int32_t z,int32_t scale,int32_t rgb) {
    if(scale<=0)return 0;
    static const float cube[]={
        -1,-1,1, 1,-1,1, 1,1,1, -1,-1,1, 1,1,1, -1,1,1,
        1,-1,-1, -1,-1,-1, -1,1,-1, 1,-1,-1, -1,1,-1, 1,1,-1,
        -1,-1,-1, -1,-1,1, -1,1,1, -1,-1,-1, -1,1,1, -1,1,-1,
        1,-1,1, 1,-1,-1, 1,1,-1, 1,-1,1, 1,1,-1, 1,1,1,
        -1,1,1, 1,1,1, 1,1,-1, -1,1,1, 1,1,-1, -1,1,-1,
        -1,-1,-1, 1,-1,-1, 1,-1,1, -1,-1,-1, 1,-1,1, -1,-1,1
    };
    return owgfx_submit(cube,36,1,x/1000.f,y/1000.f,z/1000.f,scale/1000.f,rgb);
}
int32_t owgfx_pixel(int32_t x,int32_t y,int32_t rgb) {
    if(!owgfx_window)return 0;
    int w,h;glfwGetFramebufferSize(owgfx_window,&w,&h);
    if(x<0||y<0||x>=w||y>=h)return 0;
    unsigned char p[4]={0};
    glReadBuffer(GL_BACK);glReadPixels(x,h-1-y,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
    return glGetError()==GL_NO_ERROR &&
        p[0]==((rgb>>16)&255)&&p[1]==((rgb>>8)&255)&&p[2]==(rgb&255);
}
