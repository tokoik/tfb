﻿#version 120

//

// simple.vert

//

attribute vec3 position, velocity;

uniform mat4 transformMatrix;

uniform float gravity;

varying vec3 pos, vel;

const float tstep = 1.0;

 

void main(void)

{

  gl_Position = transformMatrix * vec4(position, 1.0);

  vel = velocity + vec3(0.0, gravity, 0.0) * tstep;     // 速度に加速度×時間を加える

  pos = position + vel * tstep;                         // 点の位置を移動する

  if (pos.y < -1.0) {                                   // 点が範囲外に出たら

    pos.y += 2.0;                                       // 位置を反対側に戻す

    vel = vec3(0.0, 0.0, 0.0);                          // 速度を 0 にする

  }

}

