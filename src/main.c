#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#include <_glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <_glfw/glfw3.h>

#define WIN_WIDTH  800
#define WIN_HEIGHT 800

const char *vertex_shader_src = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";
const char* fragment_shader_src = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";

bool cursor_hidden = false;
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_Q && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        fprintf(stdout, "INFO::QUIT\n");
    }
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        if (cursor_hidden) {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            cursor_hidden = false;
        } else {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
            cursor_hidden = true;
        }
    }
}

void error_callback(int error, const char* description)
{
    fprintf(stderr, "ERROR::%s\n", description);
}

void fb_size_callback(GLFWwindow* window, int width, int height)
{
    (void)window;
    glViewport(0, 0, width, height);
    // fprintf(stdout, "INFO::WINDOW_RESIZE::%d::%d\n", width, height);
}

void gl_debug_message_callback(GLenum source,
                     GLenum type,
                     GLuint id,
                     GLenum severity,
                     GLsizei length,
                     const GLchar* message,
                     const void* userParam)
{
    (void) source;
    (void) id;
    (void) length;
    (void) userParam;
    fprintf(stderr, "ERROR::GL_CALLBACK\n\t%s(0x%x)::SEVERITY(0x%x)::MESSAGE(%s)\n",
            (type == GL_DEBUG_TYPE_ERROR ? "** GL_ERROR **" : "GL_INFO"),
            type, severity, message);
}


int main()
{
    glfwSetErrorCallback(error_callback);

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

    // CALLBACKS
    glfwSetFramebufferSizeCallback(window, fb_size_callback); // not needed if window !resizable
    glfwSetKeyCallback(window, key_callback);

    // DEBUG::INFO
    printf("INFO::GL_RENDERER::%s\n", glGetString(GL_RENDERER));
    printf("INFO::GL_VERSION::%s\n", glGetString(GL_VERSION));
    printf("INFO::GLFW_VERSION::%d.%d\n", GLFW_VERSION_MAJOR, GLFW_VERSION_MINOR);

    if (glDebugMessageCallback != NULL) {
        glEnable(GL_DEBUG_OUTPUT);
        glDebugMessageCallback(gl_debug_message_callback, 0);
    }

#if 1 // custom cursor
    unsigned char pixels[16 * 16 * 4];
    memset(pixels, 0xff, sizeof(pixels));
     
    GLFWimage image;
    image.width = 16;
    image.height = 16;
    image.pixels = pixels;
 
    GLFWcursor* custom_cursor = glfwCreateCursor(&image, 0, 0);
#else // system cursor
    GLFWcursor* custom_cursor = glfwCreateStandardCursor(GLFW_CROSSHAIR_CURSOR);
#endif
    glfwSetCursor(window, custom_cursor);

    // shader
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_shader_src, NULL);
    glCompileShader(vertex_shader);
    // TODO: check compile error

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_src, NULL);
    glCompileShader(fragment_shader);
    // TODO: check compile error

    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // send vertices data from cpu to gpu
	GLfloat triangle_vertices[] =
	{
        -0.5f, -0.5f, 0.0f, // Bottom-left
         0.5f, -0.5f, 0.0f, // Bottom-right
         0.0f,  0.5f, 0.0f, // Top-center
	};

    GLuint  vertex_array, vertex_buffer;

    // GEN::vertex_array, vertex_buffer
    glGenVertexArrays(1, &vertex_array);
    glGenBuffers(1, &vertex_buffer);

    // BIND::vertex_array, vertex_buffer
    glBindVertexArray(vertex_array);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);

    {
        // vertex_buffer + fill
        glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_vertices), triangle_vertices, GL_STATIC_DRAW);

        // vertex_array + fill
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }

    // unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    while (!glfwWindowShouldClose(window)) {
        float r = (sin(glfwGetTime() * 2.0) + 1.0f) / 2.0f;
        glClearColor(r, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        {
            glUseProgram(shader_program);
            glBindVertexArray(vertex_array);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //shaders cleanup
    glDeleteVertexArrays(1, &vertex_array);
    glDeleteBuffers(1, &vertex_buffer);
    glDeleteProgram(shader_program);

    // glfw cleanup
    glfwDestroyCursor(custom_cursor);
    glfwDestroyWindow(window);
    glfwTerminate();

    exit(EXIT_SUCCESS);
}
