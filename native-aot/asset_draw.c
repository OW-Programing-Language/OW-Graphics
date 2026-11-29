#include "assets.h"
int owgfx_asset_draw(int mesh,int material,int x,int y,int z,int scale){
    if(!owgfx_window||!owgfx_mesh_valid(mesh)||!owgfx_material_valid(material)||scale<=0)return 0;
    OwMesh *m=&meshes[mesh];OwMaterial *mat=&materials[material];
    int w,h;glfwGetFramebufferSize(owgfx_window,&w,&h);if(w<1||h<1)return 0;
    glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glUseProgram(asset_program);glBindVertexArray(asset_vao);
    glBindBuffer(GL_ARRAY_BUFFER,asset_vbo);
    glBufferData(GL_ARRAY_BUFFER,(size_t)m->n*sizeof(OwVertex),m->vertices,GL_STREAM_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,asset_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,(size_t)m->count*sizeof(unsigned int),m->indices,GL_STREAM_DRAW);
    glUniform4f(glGetUniformLocation(asset_program,"model"),x/1000.f,y/1000.f,z/1000.f,scale/1000.f);
    glUniform1f(glGetUniformLocation(asset_program,"aspect"),(float)w/h);
    glUniform3f(glGetUniformLocation(asset_program,"tint"),((mat->rgb>>16)&255)/255.f,
        ((mat->rgb>>8)&255)/255.f,(mat->rgb&255)/255.f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,mat->texture?textures[mat->texture].texture:0);
    glUniform1i(glGetUniformLocation(asset_program,"image"),0);
    glUniform1i(glGetUniformLocation(asset_program,"textured"),mat->texture!=0);
    glDrawElements(GL_TRIANGLES,m->count,GL_UNSIGNED_INT,NULL);
    glDisable(GL_BLEND);
    return glGetError()==GL_NO_ERROR;
}
