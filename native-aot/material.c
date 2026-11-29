#include "assets.h"
int32_t owgfx_material_new(int32_t texture,int32_t rgb){
    if(texture&&!owgfx_texture_valid(texture))return 0;
    int id=owgfx_asset_slot(3);if(!id)return 0;
    materials[id]=(OwMaterial){1,texture,rgb};return id;
}
int32_t owgfx_material_destroy(int32_t id){
    if(!owgfx_material_valid(id))return 0;
    materials[id].live=0;return 1;
}
int32_t owgfx_mesh_draw(int32_t mesh,int32_t material,int32_t x,int32_t y,int32_t z,int32_t scale){
    return owgfx_asset_draw(mesh,material,x,y,z,scale);
}
