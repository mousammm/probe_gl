#ifndef S_SHADER_H
#define S_SHADER_H

#include <stddef.h>
#include <stdio.h>
#include <_glad/gl.h>
#include <stdlib.h>

static char* __get_shader_type_as_cstr(GLuint shader)
{
    GLint type = 0;
    glGetShaderiv(shader, GL_SHADER_TYPE, &type);
    switch (type) {
    case GL_VERTEX_SHADER:
        return "GL_VERTEX_SHADER";
    case GL_FRAGMENT_SHADER:
        return "GL_FRAGMENT_SHADER";
    default:
        return "(Unknown)";
    }
}

static void __check_shader_status(GLuint shader)
{
    GLint shader_status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &shader_status);
    if (shader_status != GL_TRUE)
    {
        GLsizei log_length = 0;
        GLchar message[1024];
        glGetShaderInfoLog(shader, 1024, &log_length, message);
        fprintf(stderr, "ERROR::%s::%s\n", __get_shader_type_as_cstr(shader), message);
    }
}

static GLuint s_load_shader_src(const char *vertex_shader_src, const char *fragment_shader_src)
{
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_shader_src, NULL);
    glCompileShader(vertex_shader);
    __check_shader_status(vertex_shader);

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_src, NULL);
    glCompileShader(fragment_shader);
    __check_shader_status(fragment_shader);

    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    __check_shader_status(shader_program);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    return shader_program;
}

static char *__load_shader_file(const char *filename)
{
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "ERROR::fopen::%s\n", filename);
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    size_t fsz = ftell(f);
    rewind(f);

    if (fsz < 0) {
        fclose(f);
        return NULL;
    }

    char *buff = malloc((size_t)fsz + 1);
    if (!buff) {
        fprintf(stderr, "ERROR::malloc::failed\n");
        fclose(f);
        return NULL;
    }

    size_t bytes_read = fread(buff, 1, (size_t)fsz, f);
    buff[bytes_read] = '\0';

    fclose(f);
    return buff; 
}

static GLuint s_load_shader_file(const char *vertex_shader_path, const char *fragment_shader_path)
{
    const char *vertex_shader_src = __load_shader_file(vertex_shader_path);
    const char *fragment_shader_src = __load_shader_file(fragment_shader_path);

    if (!vertex_shader_src || !fragment_shader_src) {
        free((void*)vertex_shader_src);
        free((void*)fragment_shader_src);
        return 0;
    }

    GLuint shader_program = s_load_shader_src(vertex_shader_src, fragment_shader_src);

    free((void*)vertex_shader_src);
    free((void*)fragment_shader_src);

    return shader_program;
}

#endif // !S_SHADER_H
