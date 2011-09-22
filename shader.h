/*
** シェーダのソースプログラムの読み込みに使う関数
*/
#ifndef SHADERSOURCE_H
#define SHADERSOURCE_H

#include "gg.h"

extern GLuint loadShader(const char *vert, const char *frag, const char *geom = 0, GLenum input = GL_TRIANGLES, GLenum output = GL_TRIANGLE_STRIP);

#endif
