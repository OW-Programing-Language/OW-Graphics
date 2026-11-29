#include "graphics.h"
#include <stdio.h>

GLuint owgfx_program, owgfx_vao, owgfx_vbo;
static GLuint compile(GLenum type, const char *src) {
    GLuint shader=glCreateShader(type);
    glShaderSource(shader,1,&src,NULL);
    glCompileShader(shader);
    GLint ok=0; glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);
    if (!ok) {
        char log[1024]; glGetShaderInfoLog(shader,sizeof(log),NULL,log);
        fprintf(stderr,"%s\n",log); glDeleteShader(shader); return 0;
    }
    return shader;
}
int owgfx_resources_open(void) {
    const char *vs="#version 330 core\nlayout(location=0) in vec3 p;\n"
      "uniform vec4 model; uniform int mode; uniform float aspect;\n"
      "void main(){vec3 v=p*model.w+model.xyz;"
      "if(mode==0)gl_Position=vec4(p.xy,0,1);"
      "else gl_Position=vec4(v.x/aspect,v.y,-1.020202*v.z-0.2020202,-v.z);}";
    const char *fs="#version 330 core\nuniform vec3 tint;out vec4 color;"
      "void main(){color=vec4(tint,1);}";
    GLuint v=compile(GL_VERTEX_SHADER,vs), f=compile(GL_FRAGMENT_SHADER,fs);
    if (!v || !f) { if(v)glDeleteShader(v);if(f)glDeleteShader(f);return 0; }
    owgfx_program=glCreateProgram();
    glAttachShader(owgfx_program,v); glAttachShader(owgfx_program,f);
    glLinkProgram(owgfx_program); glDeleteShader(v); glDeleteShader(f);
    GLint ok=0; glGetProgramiv(owgfx_program,GL_LINK_STATUS,&ok);
    if(!ok)return 0;
    glGenVertexArrays(1,&owgfx_vao);glGenBuffers(1,&owgfx_vbo);
    glBindVertexArray(owgfx_vao);glBindBuffer(GL_ARRAY_BUFFER,owgfx_vbo);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,NULL);glEnableVertexAttribArray(0);
    return glGetError()==GL_NO_ERROR;
}
void owgfx_resources_close(void) {
    if(owgfx_vbo)glDeleteBuffers(1,&owgfx_vbo);
    if(owgfx_vao)glDeleteVertexArrays(1,&owgfx_vao);
    if(owgfx_program)glDeleteProgram(owgfx_program);
    owgfx_program=owgfx_vao=owgfx_vbo=0;
}
