#include "assets.h"
#include <string.h>
OwMesh meshes[ASSET_CAP];
OwTexture textures[ASSET_CAP];
OwMaterial materials[ASSET_CAP];
int owgfx_mesh_valid(int id){return id>0&&id<ASSET_CAP&&meshes[id].live;}
int owgfx_texture_valid(int id){return id>0&&id<ASSET_CAP&&textures[id].live;}
int owgfx_material_valid(int id){return id>0&&id<ASSET_CAP&&materials[id].live;}
int owgfx_asset_slot(int kind){
    if(!owgfx_window)return 0;
    for(int i=1;i<ASSET_CAP;i++){
        if(kind==1&&!meshes[i].live)return i;
        if(kind==2&&!textures[i].live)return i;
        if(kind==3&&!materials[i].live)return i;
    }
    return 0;
}
void owgfx_assets_close(void){
    for(int i=1;i<ASSET_CAP;i++)
        if(textures[i].live)glDeleteTextures(1,&textures[i].texture);
    memset(meshes,0,sizeof(meshes));memset(textures,0,sizeof(textures));
    memset(materials,0,sizeof(materials));
    if(asset_ebo)glDeleteBuffers(1,&asset_ebo);
    if(asset_vbo)glDeleteBuffers(1,&asset_vbo);
    if(asset_vao)glDeleteVertexArrays(1,&asset_vao);
    if(asset_program)glDeleteProgram(asset_program);
    asset_ebo=asset_vbo=asset_vao=asset_program=0;
}
