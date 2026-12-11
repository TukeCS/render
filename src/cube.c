#include <stdio.h>
#include <stdlib.h>

#include "cube.h"
#include "renderer.h"

// Everything the cube needs on the GPU, made once in cube_init
static GLuint vao, vbo, program, texture;
static GLint loc_model, loc_view, loc_proj;

static const GLchar* vertex_src =
    "#version 330 core\n"
    "layout (location = 0) in vec3 a_pos;\n"
    "layout (location = 1) in vec2 a_uv;\n"
    "layout (location = 2) in vec3 a_color;\n"
    "uniform mat4 u_model;\n"
    "uniform mat4 u_view;\n"
    "uniform mat4 u_proj;\n"
    "out vec2 v_uv;\n"
    "out vec3 v_color;\n"
    "void main()\n"
    "{\n"
    "    v_uv = a_uv;\n"
    "    v_color = a_color;\n"
    "    gl_Position = u_proj * u_view * u_model * vec4(a_pos, 1.0);\n"
    "}\n";

static const GLchar* fragment_src =
    "#version 330 core\n"
    "in vec2 v_uv;\n"
    "in vec3 v_color;\n"
    "uniform sampler2D u_tex;\n"
    "out vec4 frag_color;\n"
    "void main()\n"
    "{\n"
    "    frag_color = vec4(texture(u_tex, v_uv).rgb * v_color, 1.0);\n"
    "}\n";

// 6 faces * 2 triangles * 3 vertices = 36 vertices
// Layout per vertex: x, y, z,  u, v,  r, g, b
// Each face winds counter-clockwise when you look at it from outside
static const float vertices[] = {
    // front (z = +0.5), red
    -0.5f, -0.5f,  0.5f,  0, 0,  1.0f, 0.4f, 0.4f,
     0.5f, -0.5f,  0.5f,  1, 0,  1.0f, 0.4f, 0.4f,
     0.5f,  0.5f,  0.5f,  1, 1,  1.0f, 0.4f, 0.4f,
     0.5f,  0.5f,  0.5f,  1, 1,  1.0f, 0.4f, 0.4f,
    -0.5f,  0.5f,  0.5f,  0, 1,  1.0f, 0.4f, 0.4f,
    -0.5f, -0.5f,  0.5f,  0, 0,  1.0f, 0.4f, 0.4f,

    // back (z = -0.5), green
     0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 1.0f, 0.4f,
    -0.5f, -0.5f, -0.5f,  1, 0,  0.4f, 1.0f, 0.4f,
    -0.5f,  0.5f, -0.5f,  1, 1,  0.4f, 1.0f, 0.4f,
    -0.5f,  0.5f, -0.5f,  1, 1,  0.4f, 1.0f, 0.4f,
     0.5f,  0.5f, -0.5f,  0, 1,  0.4f, 1.0f, 0.4f,
     0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 1.0f, 0.4f,

    // left (x = -0.5), blue
    -0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 0.5f, 1.0f,
    -0.5f, -0.5f,  0.5f,  1, 0,  0.4f, 0.5f, 1.0f,
    -0.5f,  0.5f,  0.5f,  1, 1,  0.4f, 0.5f, 1.0f,
    -0.5f,  0.5f,  0.5f,  1, 1,  0.4f, 0.5f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0, 1,  0.4f, 0.5f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 0.5f, 1.0f,

    // right (x = +0.5), yellow
     0.5f, -0.5f,  0.5f,  0, 0,  1.0f, 1.0f, 0.4f,
     0.5f, -0.5f, -0.5f,  1, 0,  1.0f, 1.0f, 0.4f,
     0.5f,  0.5f, -0.5f,  1, 1,  1.0f, 1.0f, 0.4f,
     0.5f,  0.5f, -0.5f,  1, 1,  1.0f, 1.0f, 0.4f,
     0.5f,  0.5f,  0.5f,  0, 1,  1.0f, 1.0f, 0.4f,
     0.5f, -0.5f,  0.5f,  0, 0,  1.0f, 1.0f, 0.4f,

    // top (y = +0.5), magenta
    -0.5f,  0.5f,  0.5f,  0, 0,  1.0f, 0.4f, 1.0f,
     0.5f,  0.5f,  0.5f,  1, 0,  1.0f, 0.4f, 1.0f,
     0.5f,  0.5f, -0.5f,  1, 1,  1.0f, 0.4f, 1.0f,
     0.5f,  0.5f, -0.5f,  1, 1,  1.0f, 0.4f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0, 1,  1.0f, 0.4f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0, 0,  1.0f, 0.4f, 1.0f,

    // bottom (y = -0.5), cyan
    -0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1, 0,  0.4f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1, 1,  0.4f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1, 1,  0.4f, 1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0, 1,  0.4f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0, 0,  0.4f, 1.0f, 1.0f,
};

static GLuint compile_shader(GLenum type, const GLchar* src)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        fprintf(stderr, "Shader compile error:\n%s\n", log);
        exit(1);
    }
    return shader;
}

static GLuint create_program(void)
{
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vertex_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fragment_src);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetProgramInfoLog(prog, sizeof(log), NULL, log);
        fprintf(stderr, "Program link error:\n%s\n", log);
        exit(1);
    }

    // The program keeps its own copy, so the shaders can go
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

// Black and white checkerboard made in code, so there's no image file to load
static GLuint create_checker_texture(void)
{
    enum { SIZE = 64, CHECKS = 4 };
    static unsigned char pixels[SIZE * SIZE * 3];

    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++)
        {
            int on = ((x * CHECKS / SIZE) + (y * CHECKS / SIZE)) % 2;
            unsigned char v = on ? 255 : 90;
            unsigned char* p = &pixels[(y * SIZE + x) * 3];
            p[0] = p[1] = p[2] = v;
        }

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, SIZE, SIZE, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    return tex;
}

void cube_init(void)
{
    program = create_program();
    loc_model = glGetUniformLocation(program, "u_model");
    loc_view  = glGetUniformLocation(program, "u_view");
    loc_proj  = glGetUniformLocation(program, "u_proj");

    // The sampler always reads texture unit 0
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, "u_tex"), 0);

    // Core profile needs a VAO bound, it remembers the attribute layout below
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    GLsizei stride = 8 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);                   // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float))); // uv
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(5 * sizeof(float))); // color
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    texture = create_checker_texture();
}

void cube_draw(mat4 model, mat4 view, mat4 proj)
{
    glUseProgram(program);
    // GL_FALSE = don't transpose, our matrices are already column-major
    glUniformMatrix4fv(loc_model, 1, GL_FALSE, model.m);
    glUniformMatrix4fv(loc_view,  1, GL_FALSE, view.m);
    glUniformMatrix4fv(loc_proj,  1, GL_FALSE, proj.m);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void cube_shutdown(void)
{
    glDeleteTextures(1, &texture);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);
}
