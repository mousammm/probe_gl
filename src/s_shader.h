#ifndef S_SHADER_H
#define S_SHADER_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include <_glad/gl.h>

static const char* __get_shader_type_as_cstr(GLuint shader)
{
    GLint type = 0;
    glGetShaderiv(shader, GL_SHADER_TYPE, &type);
    switch (type) {
    case GL_VERTEX_SHADER:
        return "GL_VERTEX_SHADER";
    case GL_FRAGMENT_SHADER:
        return "GL_FRAGMENT_SHADER";
    default:
        return "UNKNOWN";
    }
}

static bool __compile_shader_src(const GLchar *source, GLenum shader_type, GLuint *shader)
{
    *shader = glCreateShader(shader_type);
    glShaderSource(*shader, 1, &source, NULL);
    glCompileShader(*shader);

    GLint compiled = 0;
    glGetShaderiv(*shader, GL_COMPILE_STATUS, &compiled);

    if (!compiled) {
        GLchar message[1024];
        GLsizei message_size = 0;
        glGetShaderInfoLog(*shader, sizeof(message), &message_size, message);
        fprintf(stderr, "ERROR::%s_COMPILE_FAILED::\n\t%.*s", __get_shader_type_as_cstr(*shader) , message_size, message);
        glDeleteShader(*shader);
        *shader = 0;
        return false;
    }

    return true;
}

static bool __link_shader_program(GLuint vert_shader, GLuint frag_shader, GLuint *program)
{
    *program = glCreateProgram();

    glAttachShader(*program, vert_shader);
    glAttachShader(*program, frag_shader);
    glLinkProgram(*program);

    GLint linked = 0;
    glGetProgramiv(*program, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLsizei message_size = 0;
        GLchar message[1024];

        glGetProgramInfoLog(*program, sizeof(message), &message_size, message);
        fprintf(stderr, "ERROR::SHADER_PROGRAM_LINKING::%.*s\n", message_size, message);
        glDeleteProgram(*program);
        *program = 0;
    }

    glDeleteShader(vert_shader);
    glDeleteShader(frag_shader);

    return linked == GL_TRUE;
}

static GLuint s_load_shader_src(const char *vertex_shader_src, const char *fragment_shader_src)
{
    GLuint shader_program, vertex_shader, fragment_shader;

    if(!__compile_shader_src(vertex_shader_src, GL_VERTEX_SHADER, &vertex_shader)) return 0;
    if(!__compile_shader_src(fragment_shader_src, GL_FRAGMENT_SHADER, &fragment_shader)) {
        glDeleteShader(vertex_shader);
        return 0;
    }
    if(!__link_shader_program(vertex_shader, fragment_shader, &shader_program)) return 0;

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
    long fsz = ftell(f);

    if (fsz < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);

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
