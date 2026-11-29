#include "assets.h"
#include <stdio.h>

GLFWwindow *owgfx_window;
static double last_frame;

int32_t owgfx_open(int32_t w, int32_t h, const char *title) {
    if (owgfx_window || w < 1 || h < 1 || !title) return 0;
    if (!glfwInit()) return 0;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    owgfx_window = glfwCreateWindow(w,h,title,NULL,NULL);
    if (!owgfx_window) { glfwTerminate(); return 0; }
    glfwMakeContextCurrent(owgfx_window);
#ifdef _WIN32
    glewExperimental=GL_TRUE;
    if(glewInit()!=GLEW_OK){owgfx_close();return 0;}
    glGetError(); /* GLEW may probe an unsupported legacy extension. */
#endif
    glfwSwapInterval(1);
    last_frame = glfwGetTime();
    if (!owgfx_resources_open() || !owgfx_assets_open()) { owgfx_close(); return 0; }
    return 1;
}
int32_t owgfx_close(void) {
    if (owgfx_window) {
        glfwMakeContextCurrent(owgfx_window);
        owgfx_assets_close();
        owgfx_resources_close();
        glfwDestroyWindow(owgfx_window);
        owgfx_window = NULL;
        glfwTerminate();
    }
    return 1;
}
int32_t owgfx_poll(void) {
    if (!owgfx_window) return 0;
    glfwPollEvents();
    return !glfwWindowShouldClose(owgfx_window) &&
        glfwGetKey(owgfx_window,GLFW_KEY_ESCAPE) != GLFW_PRESS;
}
int32_t owgfx_mouse_x(void) {
    double x=0,y=0;
    if (owgfx_window) glfwGetCursorPos(owgfx_window,&x,&y);
    return (int32_t)x;
}
int32_t owgfx_mouse_y(void) {
    double x=0,y=0;
    if (owgfx_window) glfwGetCursorPos(owgfx_window,&x,&y);
    return (int32_t)y;
}
int32_t owgfx_mouse_down(void) {
    return owgfx_window && glfwGetMouseButton(owgfx_window,GLFW_MOUSE_BUTTON_LEFT)==GLFW_PRESS;
}

int32_t owgfx_frame_ms(void) {
    if (!owgfx_window) return 0;
    double now = glfwGetTime();
    double ms = (now - last_frame) * 1000.0;
    if (ms < 0) { last_frame = now; return 0; }
    if (ms > 250) { last_frame = now; return 250; }
    int32_t elapsed = (int32_t)ms;
    last_frame += elapsed / 1000.0;
    return elapsed;
}
