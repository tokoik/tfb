#include <cstdio>
#include <cstdlib>

// 補助ライブラリ
#include "Gg.h"

// 補助ライブラリの名前空間
using namespace gg;

// 点の数
#define POINTS 100000

// シェーダ
static GgShader *shader;

/*
** 変換行列
*/
static GgMatrix projectionMatrix;
static GgMatrix modelviewMatrix;
static GLint transformMatrixLocation;

/*
** 落下する点群
**
**    頂点バッファオブジェクトを使用する形状データのための基底クラス
*/
class GgDrops
  : public GgShape
{
  // 頂点バッファオブジェクト
  GgBuffer<GLfloat[3]> vertex[4];

  // 頂点属性の場所
  GLint location[4];

protected:

  // バッファオブジェクト名を得る
  GLuint pbuf(int i) const
  {
    return vertex[i].name();
  }

  // データの数を得る
  unsigned int pnum(int i) const
  {
    return vertex[i].n();
  }

  // 頂点属性の場所を得る
  GLint ploc(int i) const
  {
    return location[i];
  }

public:

  // デストラクタ
  virtual ~GgDrops(void) {}

  // コンストラクタ
  GgDrops(void) {}

  // コンストラクタ
  //    n: 頂点数, pos: 頂点の初期位置, vel: 頂点の初期速度
  GgDrops(int n, const GLfloat (*pos)[3], const GLfloat (*vel)[3])
  {
    // 一つ目の頂点バッファオブジェクト
    glBindBuffer(GL_ARRAY_BUFFER, vertex[0].name);
    glBufferData(GL_ARRAY_BUFFER, sizeof (GLfloat[3]) * POINTS, 0, GL_DYNAMIC_COPY);
    GLfloat (*point)[3] = (GLfloat (*)[3])glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);

    // 頂点の初期位置の設定
    for (int i = 0; i < POINTS; ++i) {
      point[i][0] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
      point[i][1] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
      point[i][2] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    }

    // 一つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間からアンマップ
    glUnmapBuffer(GL_ARRAY_BUFFER);
    load(n, pos, vel);
  }

  // コピーコンストラクタ
  GgDrops(const GgDrops &o)
    : GgShape(o)
  {
    for (int i = 0; i < 4; ++i)
    {
      vertex[i] = o.vertex[i];
      location[i] = o.location[i];
    }
  }

  // 代入演算子
  GgDrops &operator=(const GgDrops &o)
  {
    if (this != &o)
    {
      GgShape::operator=(o);
      for (int i = 0; i < 4; ++i)
      {
        vertex[i] = o.vertex[i];
        location[i] = o.location[i];
      }
    }

    return *this;
  }

  // 頂点属性の場所を設定する
  void ploc(int i, GLint l)
  {
    location[i] = l;
  }

  // 点群を描画する手続き
  virtual void draw(GLenum mode = GL_POINTS);
};

static GLuint buffer[4];
static GLint pointLocation;
static GLint motionLocation;

/*
**トラックボール処理
*/
static GgTrackball trackball;

/*
** 画面表示
*/
static void display(void)
{
  static int frame = 0;
  //GLuint query, primitives_written = 0;

  // 画面クリア
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // シェーダプログラムの適用
  glUseProgram(shader->name());

  // uniform 変数 transformMatrix に変換行列を設定
  GgMatrix transformMatrix = projectionMatrix * modelviewMatrix * trackball.get();
  glUniformMatrix4fv(transformMatrixLocation, 1, GL_FALSE, transformMatrix.get());

  // attribute 変数 point に頂点属性を設定
  glEnableVertexAttribArray(pointLocation);

  // 一つ目の頂点バッファオブジェクトを指定
  glBindBuffer(GL_ARRAY_BUFFER, buffer[frame]);

  // 頂点属性の格納場所と書式を指定
  glVertexAttribPointer(pointLocation, 3, GL_FLOAT, GL_FALSE, 0, 0);

  // 二つ目の頂点バッファオブジェクトをターゲットとして指定
  glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 0, buffer[1 - frame]);

  // attribute 変数 motion に頂点属性を設定
  glEnableVertexAttribArray(motionLocation);

  // 三つ目の頂点バッファオブジェクトを指定
  glBindBuffer(GL_ARRAY_BUFFER, buffer[2 + frame]);

  // 頂点属性の格納場所と書式を指定
  glVertexAttribPointer(motionLocation, 3, GL_FLOAT, GL_FALSE, 0, 0);

  // 四つ目の頂点バッファオブジェクトをターゲットとして指定
  glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 1, buffer[3 - frame]);

  // Transform Feedback 開始
  //glBeginQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN, query);
  glBeginTransformFeedback(GL_POINTS);

  // 図形の描画
  glDrawArrays(GL_POINTS, 0, POINTS);

  // Transform Feedback 終了
  glEndTransformFeedback();
  //glEndQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN);
  //glGetQueryObjectuiv(query, GL_QUERY_RESULT, &primitives_written);
  //printf("%d, %d\n", frame, primitives_written);

  // 頂点バッファオブジェクトの指定の解除
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // attribute 変数 point の頂点属性の設定を解除
  glDisableVertexAttribArray(pointLocation);

  // シェーダプログラムの指定の解除
  glUseProgram(0);
  
  // 頂点バッファオブジェクトのダブルバッファリング
  frame = 1 - frame;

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
  trackball.region(w, h);
}

/*
** キーボード
*/
static void keyboard(unsigned char key, int x, int y)
{
  switch (key) {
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
static int pressed;

/*
** マウスのクリック
*/
static void mouse(int button, int state, int x, int y)
{
  switch (pressed = button) {
    case GLUT_LEFT_BUTTON:
      if (state == GLUT_DOWN) {
        // トラックボール開始
        trackball.start(x, y);
      }
      else {
        // トラックボール停止
        trackball.stop(x, y);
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
  switch (pressed) {
    case GLUT_LEFT_BUTTON:
      // トラックボール移動
      trackball.motion(x, y);
      break;
    default:
      break;
  }
}

/*
** 後始末
*/
static void leave(void)
{
  // シェーダの削除
  delete shader;

  // 頂点バッファオブジェクトの削除
  glDeleteBuffers(sizeof buffer / sizeof buffer[0], buffer);
}

/*
** 初期化
*/
static void init(void)
{
  // ゲームグラフィックス特論の都合にもとづく初期化
  ggInit();

  // Transform Feedback する varying 変数
  const static char *varyings[] = { "position", "velocity" };

  // シェーダーのソースファイルの読み込み
  shader = new GgShader("simple.vert", "simple.frag", 0, 0, 0, sizeof varyings / sizeof varyings[0], varyings);

  // uniform 変数 transformMatrix の場所の取得
  transformMatrixLocation = glGetUniformLocation(shader->name(), "transformMatrix");

  // attribute 変数 point の場所の取得
  pointLocation = glGetAttribLocation(shader->name(), "point");

  // attribute 変数 motion の場所の取得
  motionLocation = glGetAttribLocation(shader->name(), "motion");

  // 視野変換行列の設定
  modelviewMatrix.loadLookat(0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

  // 頂点バッファオブジェクトの作成
  glGenBuffers(sizeof buffer / sizeof buffer[0], buffer);

  // 一つ目の頂点バッファオブジェクト
  glBindBuffer(GL_ARRAY_BUFFER, buffer[0]);

  // 一つ目の頂点バッファオブジェクトのメモリを確保
  glBufferData(GL_ARRAY_BUFFER, sizeof (GLfloat[3]) * POINTS, 0, GL_STATIC_DRAW);

  // 一つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間にマップ
  GLfloat (*point)[3] = (GLfloat (*)[3])glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);

  // 頂点の初期位置の設定
  for (int i = 0; i < POINTS; ++i) {
    point[i][0] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    point[i][1] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    point[i][2] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
  }

  // 一つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間からアンマップ
  glUnmapBuffer(GL_ARRAY_BUFFER);

  // 二つ目の頂点バッファオブジェクト
  glBindBuffer(GL_ARRAY_BUFFER, buffer[1]);

  // 二つ目の頂点バッファオブジェクトのメモリを確保
  glBufferData(GL_ARRAY_BUFFER, sizeof (GLfloat[3]) * POINTS, 0, GL_STATIC_DRAW);

  // 三つ目の頂点バッファオブジェクト
  glBindBuffer(GL_ARRAY_BUFFER, buffer[2]);

  // 三つ目の頂点バッファオブジェクトのメモリを確保
  glBufferData(GL_ARRAY_BUFFER, sizeof (GLfloat[3]) * POINTS, 0, GL_STATIC_DRAW);

  // 三つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間にマップ
  GLfloat (*motion)[3] = (GLfloat (*)[3])glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);

  // 頂点の初速度の設定
  for (int i = 0; i < POINTS; ++i) {
    motion[i][0] = 0.0f;
    motion[i][1] = 0.0f;
    motion[i][2] = 0.0f;
  }

  // 三つ目の頂点バッファオブジェクトのメモリをプログラムのメモリ空間からアンマップ
  glUnmapBuffer(GL_ARRAY_BUFFER);

  // 四つ目の頂点バッファオブジェクト
  glBindBuffer(GL_ARRAY_BUFFER, buffer[3]);

  // 四つ目の頂点バッファオブジェクトのメモリを確保
  glBufferData(GL_ARRAY_BUFFER, sizeof (GLfloat[3]) * POINTS, 0, GL_STATIC_DRAW);

  // 頂点バッファオブジェクトの指定の解除
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // 背景色の設定
  glClearColor(0.0f, 0.1f, 0.3f, 1.0f);

  // 隠面消去処理の有効化
  glEnable(GL_DEPTH_TEST);

  // 後始末
  atexit(leave);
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
