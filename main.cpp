#include <cstdio>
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
    return vertex[i].num();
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
  //    points: 頂点数, gravity: 重力
  GgDrops(int points = 10000, float gravity = -0.0001f)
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
  virtual void draw(GLenum mode = GL_POINTS)
  {
    // 偶数・奇数フレーム
    static int frame = 0;
    
    // 一つ目の頂点バッファオブジェクトを attribute 変数 pos の頂点属性に設定する
    glBindBuffer(GL_ARRAY_BUFFER, pbuf(0 + frame));
    glEnableVertexAttribArray(ploc(0));
    glVertexAttribPointer(ploc(0), 3, GL_FLOAT, GL_FALSE, 0, 0);

    // 二つ目の頂点バッファオブジェクトを attribute 変数 vel の頂点属性に設定する
    glBindBuffer(GL_ARRAY_BUFFER, pbuf(1 + frame));
    glEnableVertexAttribArray(ploc(1));
    glVertexAttribPointer(ploc(1), 3, GL_FLOAT, GL_FALSE, 0, 0);

    // 三つ目の頂点バッファオブジェクトを pos のターゲットとして指定
    glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 0, pbuf(2 - frame));

    // 四つ目の頂点バッファオブジェクトをターゲットとして指定
    glBindBufferBase(GL_TRANSFORM_FEEDBACK_BUFFER, 1, pbuf(3 - frame));

    // Transform Feedback 開始
    //GLuint query, primitives_written = 0;
    //glBeginQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN, query);
    glBeginTransformFeedback(GL_POINTS);

    // 図形の描画
    glDrawArrays(mode, 0, pnum(0));

    // Transform Feedback 終了
    glEndTransformFeedback();
    //glEndQuery(GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN);
    //glGetQueryObjectuiv(query, GL_QUERY_RESULT, &primitives_written);
    //printf("%d, %d\n", frame, primitives_written);

    // attribute 変数の頂点属性の設定を解除
    glDisableVertexAttribArray(ploc(0));
    glDisableVertexAttribArray(ploc(1));

    // 偶数・奇数フレームの入れ替え
    frame = 2 - frame;
  }
};

static GgDrops *drops = 0;

/*
** 落下する点群のシェーダ
*/
class GgDropsShader
  : public GgShader
{
  // プログラム名
  GgShader *shader;
  
  // attribute 変数の場所
  GLint positionLocation;
  GLint velocityLocation;
  
  // uniform 変数の場所
  GLint transformMatrixLocation;
  GLint gravityLocation;
  
public:
  
  // デストラクタ
  ~GgDropsShader(void)
  {
    delete shader;
  }
  
  // コンストラクタ
  GgDropsShader(void)
  {
    // Transform Feedback する varying 変数
    const static char *varyings[] = { "pos", "vel" };
    
    // シェーダーのソースファイルの読み込み
    shader = new GgShader("GgDropsShader.vert", "GgDropsShader.frag", 0, 0, 0, sizeof varyings / sizeof varyings[0], varyings);
    positionLocation = glGetAttribLocation(shader->name(), "position");
    velocityLocation = glGetAttribLocation(shader->name(), "velocity");
    transformMatrixLocation = glGetUniformLocation(shader->name(), "transformMatrix");
    gravityLocation = glGetUniformLocation(shader->name(), "gravity");
  }
  
  // シェーダプログラムを使用する
  void use(GgMatrix &matrix, GLfloat gravity) const
  {
    glUseProgram(shader->name());
    glUniformMatrix4fv(transformMatrixLocation, 1, GL_FALSE, matrix.get());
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

static GgDropsShader *dropsShader = 0;

/*
** 後始末
*/
static void leave(void)
{
  // 点データの削除
  delete drops;
  
  // シェーダの削除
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
  
  // 点データ
  drops = new GgDrops(POINTS, GRAVITY);
  
  // 点データ用のシェーダ
  dropsShader = new GgDropsShader();
  
  // attribute 変数 position の場所を取得して 0 番のバッファオブジェクトに割り当てる
  drops->ploc(0, dropsShader->getPositionLocation());
  
  // attribute 変数 velocity の場所を取得して 1 番のバッファオブジェクトに割り当てる
  drops->ploc(1, dropsShader->getVelocityLocation());
  
  // 視野変換行列の設定
  viewMatrix.loadLookat(0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
  
  // トラックボール処理
  trackball = new GgTrackball;
  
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
  // 画面クリア
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // シェーダプログラムの適用
  GgMatrix modelviewMatrix = viewMatrix * trackball->get();
  GgMatrix transformMatrix = projectionMatrix * modelviewMatrix;
  dropsShader->use(transformMatrix, GRAVITY);
  
  // 点群の描画
  drops->draw();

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
static int pressed;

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
