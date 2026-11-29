#include "assets.h"
#include <string.h>
int32_t owgfx_mesh_new(int32_t n,int32_t count){
    if(n<3||n>VERTEX_CAP||count<3||count>INDEX_CAP||count%3)return 0;
    int id=owgfx_asset_slot(1);if(!id)return 0;
    memset(&meshes[id],0,sizeof meshes[id]);
    meshes[id].live=1;meshes[id].n=n;meshes[id].count=count;
    return id;
}
int32_t owgfx_mesh_vertex(int32_t id,int32_t i,int32_t x,int32_t y,int32_t z,int32_t u,int32_t v){
    if(!owgfx_mesh_valid(id)||i<0||i>=meshes[id].n)return 0;
    OwVertex vert={x/1000.f,y/1000.f,z/1000.f,u/1000.f,v/1000.f};
    meshes[id].vertices[i]=meshes[id].bind[i]=vert;return 1;
}
int32_t owgfx_mesh_index(int32_t id,int32_t i,int32_t vertex){
    if(!owgfx_mesh_valid(id)||i<0||i>=meshes[id].count||vertex<0||vertex>=meshes[id].n)return 0;
    meshes[id].indices[i]=(unsigned int)vertex;return 1;
}
int32_t owgfx_mesh_destroy(int32_t id){
    if(!owgfx_mesh_valid(id))return 0;
    meshes[id].live=0;return 1;
}
