//
// shader.cpp
//
#include <iostream>
#include <fstream>
#include <vector>

#include "shader.h"

/*
** シェーダーのソースプログラムを読み込む
*/
static bool readShaderSource(GLuint shader, const char *name)
{
  bool ret = false;

  std::ifstream file(name, std::ios::binary);

  if (file.fail()) {
    std::cerr << "Error: Can't open source file: " << name << std::endl;
  }
  else {
    file.seekg(0L, std::ios::end);
    GLsizei length = static_cast<GLsizei>(file.tellg());
    std::vector<GLchar> source(length + 1);

    file.seekg(0L, std::ios::beg);
    file.read(source.data(), length);
    source[length] = '\0';

    if (file.bad()) {
      std::cerr << "Error: Could not read file: " << name << std::endl;
    }
    else {
      const GLchar *src = source.data();
      glShaderSource(shader, 1, &src, &length);
      glCompileShader(shader);

      GLint compiled;
      glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
      printShaderInfoLog(shader);

      if (compiled == GL_FALSE) {
        std::cerr << "Error: Compile failed in " << name << std::endl;
      }
      else {
        ret = true;
      }
    }
  }

  return ret;
}

/*
** シェーダのコンパイル結果を表示する
*/
void printShaderInfoLog(GLuint shader)
{
  GLsizei bufSize;
  glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &bufSize);

  if (bufSize > 1) {
    std::vector<GLchar> infoLog(bufSize);
    GLsizei length;
    glGetShaderInfoLog(shader, bufSize, &length, infoLog.data());
    std::cerr << "InfoLog:\n" << infoLog.data() << std::endl;
  }
}

/*
** プログラムのリンク結果を表示する
*/
void printProgramInfoLog(GLuint program)
{
  GLsizei bufSize;
  glGetProgramiv(program, GL_INFO_LOG_LENGTH, &bufSize);

  if (bufSize > 1) {
    std::vector<GLchar> infoLog(bufSize);
    GLsizei length;
    glGetProgramInfoLog(program, bufSize, &length, infoLog.data());
    std::cerr << "InfoLog:\n" << infoLog.data() << std::endl;
  }
}

/*
** シェーダーソースファイルの読み込み
*/
GLuint loadShader(const char *vert, const char *frag, const char *geom, GLenum input, GLenum output)
{
  GLuint program = glCreateProgram();

  if (vert && *vert) {
    GLuint vshader = glCreateShader(GL_VERTEX_SHADER);
    if (readShaderSource(vshader, vert)) {
      glAttachShader(program, vshader);
      glDeleteShader(vshader);
    }
  }

  if (frag && *frag) {
    GLuint fshader = glCreateShader(GL_FRAGMENT_SHADER);
    if (readShaderSource(fshader, frag)) {
      glAttachShader(program, fshader);
      glDeleteShader(fshader);
    }
  }

  if (geom && *geom) {
    GLuint gshader = glCreateShader(GL_GEOMETRY_SHADER);
    if (readShaderSource(gshader, geom)) {
      glAttachShader(program, gshader);
      glDeleteShader(gshader);
      glProgramParameteri(program, GL_GEOMETRY_INPUT_TYPE_EXT, input);
      glProgramParameteri(program, GL_GEOMETRY_OUTPUT_TYPE_EXT, output);
    }
  }

  const static char *varyings[] = { "position", "velocity" };
  glTransformFeedbackVaryings(program, sizeof varyings / sizeof varyings[0], varyings, GL_SEPARATE_ATTRIBS);

  glLinkProgram(program);

  GLint linked;
  glGetProgramiv(program, GL_LINK_STATUS, &linked);
  printProgramInfoLog(program);

  if (linked == GL_FALSE) {
    std::cerr << "Error: Could not link shader program" << std::endl;
    glDeleteProgram(program);
    return 0;
  }

  return program;
}
