#version 120
//
// simple.vert
//
attribute vec3 pos, vel;
uniform mat4 transformMatrix;
varying vec3 position, velocity;
const float g = -0.0001;
 
void main(void)
{
  gl_Position = transformMatrix * vec4(pos, 1.0);
  velocity = vel + vec3(0.0, g, 0.0);           // 速度に加速度を加える
  position = pos + velocity;                    // 点の位置を移動する
  if (position.y < -1.0) {                      // 点が範囲外に出たら
    position.y += 2.0;                          // 位置を反対側に戻す
    velocity = vec3(0.0, 0.0, 0.0);             // 速度を 0 にする
  }
}
