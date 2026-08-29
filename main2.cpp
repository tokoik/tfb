#include <cstdlib>







// 補助ライブラリ



#include "Gg.h"







// 点の数



#define POINTS 100000







// 重力（負の数）



#define GRAVITY -0.0001f







// 補助ライブラリの名前空間



using namespace gg;







// 変換行列



static GgMatrix projectionMatrix;



static GgMatrix viewMatrix;







// トラックボール処理



static GgTrackball *trackball = 0;







/*



** 落下する点群



**



**    頂点バッファオブジェクトを使用する形状データのための基底クラス



*/



class Drops



{



  // 頂点バッファオブジェクト



  GgBuffer<GLfloat[3]> vertex[4];







public:







  // デストラクタ



  virtual ~Drops(void) {}







  // コンストラクタ



  //    points: 頂点数, gravity: 重力



  Drops(int points = 10000, float gravity = -0.0001f)



  {



    // 持続時間



    static const float tmax = sqrt(-4.0f / gravity);



    



    // 発生時刻



    float *btime = new float[points];



    for (int i = 0; i < points; ++i) btime[i] = tmax * (float)rand() / (float)RAND_MAX;







    // 一つ目の頂点バッファオブジェクト



    vertex[0].load(GL_ARRAY_BUFFER, points, 0, GL_DYNAMIC_COPY);



    GLfloat (*pos)[3] = (GLfloat (*)[3])glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);







    // 頂点の初期位置の設定



    for (int i = 0; i < points; ++i)



    {



      float t = btime[i] * btime[i];







      pos[i][0] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;



      pos[i][1] = 1.0f + 0.5f * gravity * t;



      pos[i][2] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;



    }







    // 一つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間からアンマップ



    glUnmapBuffer(GL_ARRAY_BUFFER);







    // 二つ目の頂点バッファオブジェクト



    vertex[1].load(GL_ARRAY_BUFFER, points, 0, GL_DYNAMIC_COPY);



    GLfloat (*vel)[3] = (GLfloat (*)[3])glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);







    // 頂点の初速度の設定



    for (int i = 0; i < points; ++i)



    {



      vel[i][0] = 0.0f;



      vel[i][1] = gravity * btime[i];



      vel[i][2] = 0.0f;



    }







    // 二つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間からアンマップ



    glUnmapBuffer(GL_ARRAY_BUFFER);







    // 三つ目の頂点バッファオブジェクト



    vertex[2].load(GL_ARRAY_BUFFER, points, 0, GL_DYNAMIC_COPY);







    // 四つ目の頂点バッファオブジェクト



    vertex[3].load(GL_ARRAY_BUFFER, points, 0, GL_DYNAMIC_COPY);







    // 時刻用に確保したメモリの開放



    delete[] btime;



  }







  // コピーコンストラクタ



  Drops(const Drops &o)



  {



    for (int i = 0; i < 4; ++i)



    {



      vertex[i] = o.vertex[i];



    }



  }







  // 代入演算子



  Drops &operator=(const Drops &o)



  {



    if (this != &o)



    {



      for (int i = 0; i < 4; ++i)



      {



        vertex[i] = o.vertex[i];



      }



    }







    return *this;



  }







  // 点群を描画する手続き



  virtual void draw(GLint positionLocation, GLint velocityLocation, GLenum mode = GL_POINTS)



  {



    // 偶数・奇数フレーム



    static int frame = 0;



    



    // 一つ目の頂点バッファオブジェクトを attribute 変数 pos の頂点属性に設定する



    glBindBuffer(GL_ARRAY_BUFFER, vertex[0 + frame].buf());



    glEnableVertexAttribArray(positionLocation);



    glVertexAttribPointer(positionLocation, 3, GL_FLOAT, GL_FALSE, 0, 0);







    // 二つ目の頂点バッファオブジェクトを attribute 変数 vel の頂点属性に設定する



    glBindBuffer(GL_ARRAY_BUFFER, vertex[1 + frame].buf());



    glEnableVertexAttribArray(velocityLocation);



    glVertexAttribPointer(velocityLocation, 3, GL_FLOAT, GL_FALSE, 0, 0);







    // 三つ目の頂点バッファオブジェクトを pos のターゲットとして指定



    glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 0, vertex[2 - frame].buf());







    // 四つ目の頂点バッファオブジェクトをターゲットとして指定



    glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 1, vertex[3 - frame].buf());







    // Transform Feedback 開始



    //GLuint query, primitives_written = 0;



    //glBeginQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN, query);



    glBeginTransformFeedback(GL_POINTS);







    // 図形の描画



    glDrawArrays(mode, 0, vertex[0].num());







    // Transform Feedback 終了



    glEndTransformFeedback();



    //glEndQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN);



    //glGetQueryObjectuiv(query, GL_QUERY_RESULT, &primitives_written);



    //printf("%d, %d\n", frame, primitives_written);







    // attribute 変数の頂点属性の設定を解除



    glDisableVertexAttribArray(positionLocation);



    glDisableVertexAttribArray(velocityLocation);







    // 偶数・奇数フレームの入れ替え



    frame = 2 - frame;



  }



};







static Drops *drops = 0;







/*



** 落下する点群のシェーダ



*/



class DropsShader



  : public GgShader



{



  // attribute 変数の場所



  GLint positionLocation;



  GLint velocityLocation;



  



  // uniform 変数の場所



  GLint transformMatrixLocation;



  GLint gravityLocation;



  



public:



  



  // デストラクタ



  ~DropsShader(void) {}



  



  // コンストラクタ



  DropsShader(void)



  {



    // Transform Feedback する varying 変数



    const static char *varyings[] = { "pos", "vel" };



    



    // シェーダーのソースファイルの読み込み



    load("DropsShader.vert", "DropsShader.frag", 0, 0, 0, sizeof varyings / sizeof varyings[0], varyings);



    positionLocation = glGetAttribLocation(getProgram(), "position");



    velocityLocation = glGetAttribLocation(getProgram(), "velocity");



    transformMatrixLocation = glGetUniformLocation(getProgram(), "transformMatrix");



    gravityLocation = glGetUniformLocation(getProgram(), "gravity");



  }



  



  // シェーダプログラムを使用する



  void use(GgMatrix &projection, GgMatrix &modelview, GLfloat gravity) const



  {



    glUseProgram(getProgram());



    glUniformMatrix4fv(transformMatrixLocation, 1, GL_FALSE, (projection * modelview).get());



    glUniform1f(gravityLocation, gravity);



  }



  



  // attribute 変数 pos の場所を得る



  GLint getPositionLocation(void) const



  {



    return positionLocation;



  }



  



  // attribute 変数 vel の場所を得る



  GLint getVelocityLocation(void) const



  {



    return velocityLocation;



  }



};







static DropsShader *dropsShader = 0;







/*



** 後始末



*/



static void leave(void)



{



  // 点データの削除



  delete drops;



  



  // 点データ用のシェーダの削除



  delete dropsShader;



  



  // トラックボールの削除



  delete trackball;



}







/*



** 初期化



*/



static void init(void)



{



  // ゲームグラフィックス特論の都合にもとづく初期化



  ggInit();



  



  // ビュー変換行列の設定



  viewMatrix.loadLookat(0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);



  



  // トラックボール処理



  trackball = new GgTrackball;



  



  // 点データ



  drops = new Drops(POINTS, GRAVITY);



  



  // 点データ用のシェーダ



  dropsShader = new DropsShader();



  



  // 背景色の設定



  glClearColor(0.0f, 0.1f, 0.3f, 1.0f);



  



  // 隠面消去処理の有効化



  glEnable(GL_DEPTH_TEST);



  



  // 後始末



  atexit(leave);



}







/*



** 画面表示



*/



static void display(void)



{



  // モデルビュー変換行列



  GgMatrix modelviewMatrix = viewMatrix * trackball->get();



  



  // 画面クリア



  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);



  



  // 点群の描画



  dropsShader->use(projectionMatrix, modelviewMatrix, GRAVITY);



  drops->draw(dropsShader->getPositionLocation(), dropsShader->getVelocityLocation());



  



  // シェーダプログラムの指定の解除



  glUseProgram(0);



  



  // ダブルバッファリング



  glutSwapBuffers();



}







/*



** ウィンドウサイズ



*/



static void resize(int w, int h)



{



  // ビューポートはウィンドウ全体



  glViewport(0, 0, w, h);



  



  // 透視投影変換行列



  projectionMatrix.loadPerspective(GG_DEG_TO_RAD(30.0f), (GLfloat)w / (GLfloat)h, 3.0f, 7.0f);



  



  // トラックボールする範囲



  trackball->region(w, h);



}







/*



** キーボード



*/



static void keyboard(unsigned char key, int x, int y)



{



  switch (key)



  {



    // ESC, q, Q のタイプで終了



    case '\033':



    case 'q':



    case 'Q':



      exit(0);



    default:



      break;



  }



}







/*



** アニメーション



*/



static void idle(void)



{



  // 画面の描き替え



  glutPostRedisplay();



}







/*



** 押されているマウスのボタン



*/



static int pressed = -1;







/*



** マウスのクリック



*/



static void mouse(int button, int state, int x, int y)



{



  switch (pressed = button)



  {



    case GLUT_LEFT_BUTTON:



      if (state == GLUT_DOWN)



      {



        // トラックボール開始



        trackball->start(x, y);



      }



      else



      {



        // トラックボール停止



        trackball->stop(x, y);



      }



      break;



    default:



      break;



  }



}







/*



** マウスのドラッグ



*/



static void motion(int x, int y)



{



  switch (pressed)



  {



    case GLUT_LEFT_BUTTON:



      // トラックボール移動



      trackball->motion(x, y);



      break;



    default:



      break;



  }



}







/*



** メインプログラム



*/



int main(int argc, char *argv[])



{



  glutInit(&argc, argv);



  glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);



  glutCreateWindow(argv[0]);



  glutDisplayFunc(display);



  glutReshapeFunc(resize);



  glutIdleFunc(idle);



  glutMouseFunc(mouse);



  glutMotionFunc(motion);



  glutKeyboardFunc(keyboard);



  init();



  glutMainLoop();







  return 0;



}



