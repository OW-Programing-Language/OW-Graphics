#ifndef OWGFX_ASSETS_H
#define OWGFX_ASSETS_H
#include "graphics.h"
#define ASSET_CAP 32
#define VERTEX_CAP 2048
#define INDEX_CAP 6144
typedef struct { float x,y,z,u,v; } OwVertex;
typedef struct { int live,n,count; OwVertex vertices[VERTEX_CAP],bind[VERTEX_CAP];
    unsigned int indices[INDEX_CAP]; } OwMesh;
typedef struct { int live,w,h; GLuint texture; } OwTexture;
typedef struct { int live,texture,rgb; } OwMaterial;
extern OwMesh meshes[ASSET_CAP];
extern OwTexture textures[ASSET_CAP];
extern OwMaterial materials[ASSET_CAP];
int owgfx_asset_slot(int kind);
int owgfx_mesh_valid(int id);
int owgfx_texture_valid(int id);
int owgfx_material_valid(int id);
void owgfx_assets_close(void);
int owgfx_assets_open(void);
int owgfx_asset_draw(int mesh,int material,int x,int y,int z,int scale);
extern GLuint asset_program,asset_vao,asset_vbo,asset_ebo;
#endif
