#include "assets.h"
#include <math.h>
/* Planar Z rotations and XYZ translation, supplied as final skin transforms.
   Weight 0..1000, angles milliradians. Always starts from immutable bind pose. */
static OwVertex transform(OwVertex v,int x,int y,int z,int angle){
    float c=cosf(angle/1000.f),s=sinf(angle/1000.f);
    OwVertex out={v.x*c-v.y*s+x/1000.f,v.x*s+v.y*c+y/1000.f,
                  v.z+z/1000.f,v.u,v.v};return out;
}
int32_t owgfx_skin_vertex(int32_t id,int32_t i,int32_t weight,
    int32_t ax,int32_t ay,int32_t az,int32_t aa,
    int32_t bx,int32_t by,int32_t bz,int32_t ba){
    if(!owgfx_mesh_valid(id)||i<0||i>=meshes[id].n||weight<0||weight>1000)return 0;
    OwVertex a=transform(meshes[id].bind[i],ax,ay,az,aa);
    OwVertex b=transform(meshes[id].bind[i],bx,by,bz,ba);
    float t=weight/1000.f;
    meshes[id].vertices[i]=(OwVertex){a.x*t+b.x*(1-t),a.y*t+b.y*(1-t),
        a.z*t+b.z*(1-t),a.u,a.v};
    return 1;
}
int32_t owgfx_skin_reset(int32_t id){
    if(!owgfx_mesh_valid(id))return 0;
    for(int i=0;i<meshes[id].n;i++)meshes[id].vertices[i]=meshes[id].bind[i];
    return 1;
}
