#include "graphics.h"

int32_t owgfx_width(void) {
    int w=0,h=0; if(owgfx_window)glfwGetWindowSize(owgfx_window,&w,&h); return w;
}
int32_t owgfx_height(void) {
    int w=0,h=0; if(owgfx_window)glfwGetWindowSize(owgfx_window,&w,&h); return h;
}
int32_t owgfx_begin(int32_t rgb) {
    if(!owgfx_window)return 0;
    int w,h;glfwGetFramebufferSize(owgfx_window,&w,&h);
    if(w<1||h<1)return 0;
    glViewport(0,0,w,h);glDepthMask(GL_TRUE);
    glClearColor(((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    return glGetError()==GL_NO_ERROR;
}
int owgfx_submit(const float *vertices,int count,int mode,
                 float x,float y,float z,float scale,int rgb) {
    if(!owgfx_window||!vertices||count<3||count>3000)return 0;
    int w,h;glfwGetFramebufferSize(owgfx_window,&w,&h);
    if(w<1||h<1)return 0;
    if(mode==1){glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);}
    else {glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);}
    glUseProgram(owgfx_program);glBindVertexArray(owgfx_vao);
    glBindBuffer(GL_ARRAY_BUFFER,owgfx_vbo);
    glBufferData(GL_ARRAY_BUFFER,(size_t)count*3*sizeof(float),vertices,GL_STREAM_DRAW);
    glUniform1i(glGetUniformLocation(owgfx_program,"mode"),mode);
    glUniform1f(glGetUniformLocation(owgfx_program,"aspect"),(float)w/h);
    glUniform4f(glGetUniformLocation(owgfx_program,"model"),x,y,z,scale);
    glUniform3f(glGetUniformLocation(owgfx_program,"tint"),
        ((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f);
    glDrawArrays(GL_TRIANGLES,0,count);
    return glGetError()==GL_NO_ERROR;
}
int32_t owgfx_present(void) {
    if(!owgfx_window)return 0;
    glfwSwapBuffers(owgfx_window);return 1;
}
