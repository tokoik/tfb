//
// shader.h
//
#ifndef SHADERSOURCE_H
#define SHADERSOURCE_H

#include "gg_compat.h"

extern GLuint loadShader(const char *vert, const char *frag, const char *geom = 0, GLenum input = GL_TRIANGLES, GLenum output = GL_TRIANGLE_STRIP);
extern bool readShaderSource(GLuint shader, const char *name);
extern void printShaderInfoLog(GLuint shader);
extern void printProgramInfoLog(GLuint program);

#endif
