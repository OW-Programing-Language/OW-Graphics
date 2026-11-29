#include "assets.h"
GLuint asset_program,asset_vao,asset_vbo,asset_ebo;
static GLuint shader(GLenum type,const char *src){
    GLuint s=glCreateShader(type);glShaderSource(s,1,&src,NULL);glCompileShader(s);
    GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
    if(!ok){glDeleteShader(s);return 0;}return s;
}
int owgfx_assets_open(void){
    const char *vs="#version 330 core\nlayout(location=0) in vec3 p;layout(location=1) in vec2 uv;"
      "out vec2 tex;uniform vec4 model;uniform float aspect;"
      "void main(){tex=uv;vec3 v=p*model.w+model.xyz;"
      "gl_Position=vec4(v.x/aspect,v.y,-1.020202*v.z-0.2020202,-v.z);}";
    const char *fs="#version 330 core\nin vec2 tex;out vec4 color;"
      "uniform sampler2D image;uniform int textured;uniform vec3 tint;"
      "void main(){color=vec4(tint,1)*(textured==1?texture(image,tex):vec4(1));}";
    GLuint v=shader(GL_VERTEX_SHADER,vs),f=shader(GL_FRAGMENT_SHADER,fs);
    if(!v||!f){if(v)glDeleteShader(v);if(f)glDeleteShader(f);return 0;}
    asset_program=glCreateProgram();glAttachShader(asset_program,v);glAttachShader(asset_program,f);
    glLinkProgram(asset_program);glDeleteShader(v);glDeleteShader(f);
    GLint ok=0;glGetProgramiv(asset_program,GL_LINK_STATUS,&ok);if(!ok)return 0;
    glGenVertexArrays(1,&asset_vao);glGenBuffers(1,&asset_vbo);glGenBuffers(1,&asset_ebo);
    glBindVertexArray(asset_vao);glBindBuffer(GL_ARRAY_BUFFER,asset_vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,asset_ebo);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(OwVertex),NULL);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(OwVertex),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(0);glEnableVertexAttribArray(1);
    return glGetError()==GL_NO_ERROR;
}
