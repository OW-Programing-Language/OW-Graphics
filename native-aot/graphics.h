#ifndef OW_GRAPHICS_AOT_H
#define OW_GRAPHICS_AOT_H
#if defined(_WIN32)
#include <GL/glew.h>
#define GLFW_INCLUDE_NONE
#elif defined(__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#else
#define GL_GLEXT_PROTOTYPES
#endif
#include <GLFW/glfw3.h>
#include <stdint.h>

extern GLFWwindow *owgfx_window;
extern GLuint owgfx_program, owgfx_vao, owgfx_vbo;
int owgfx_resources_open(void);
void owgfx_resources_close(void);
int owgfx_submit(const float *vertices, int count, int mode,
                 float x, float y, float z, float scale, int rgb);
int32_t owgfx_open(int32_t w, int32_t h, const char *title);
int32_t owgfx_close(void);
int32_t owgfx_poll(void);
int32_t owgfx_frame_ms(void);
int32_t owgfx_mouse_x(void);
int32_t owgfx_mouse_y(void);
int32_t owgfx_mouse_down(void);
int32_t owgfx_begin(int32_t rgb);
int32_t owgfx_rect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rgb);
int32_t owgfx_cube(int32_t x, int32_t y, int32_t z, int32_t scale, int32_t rgb);
int32_t owgfx_present(void);
int32_t owgfx_pixel(int32_t x, int32_t y, int32_t rgb);
int32_t owgfx_width(void);
int32_t owgfx_height(void);
#endif
