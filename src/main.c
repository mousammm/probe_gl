#include <stdio.h>
#include <stdlib.h>

#include <_glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <_glfw/glfw3.h>

#define WIN_WIDTH  800
#define WIN_HEIGHT 800

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void error_callback(int error, const char* description)
{
    fprintf(stderr, "ERROR::%s\n", description);
}

void fb_size_callback(GLFWwindow* window, int width, int height)
{
    // update aspect ratio when window resize
    (void)window;
    glViewport(0, 0, width, height);
}


int main()
{
    if (!glfwInit()) {
        fprintf(stderr, "ERROR::glfwInit::failed\n");
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    GLFWwindow* window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, "game", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR::glfwCreateWindow::failed\n");
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1); // enable v-sync

    int fb_win_width, fb_win_height;
    glfwGetFramebufferSize(window, &fb_win_width, &fb_win_height);
    glViewport(0, 0, fb_win_width, fb_win_height);

    glfwSetFramebufferSizeCallback(window, fb_size_callback); // not needed if window !resizable
    glfwSetErrorCallback(error_callback);
    glfwSetKeyCallback(window, key_callback);

    printf("INFO::GL_RENDERER::%s\n", glGetString(GL_RENDERER));
    printf("INFO::GL_VERSION::%s\n", glGetString(GL_VERSION));

    while (!glfwWindowShouldClose(window)) {
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    exit(EXIT_SUCCESS);
}
