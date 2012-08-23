#include <cstdlib>

#include "Gg.h"

/*
** シェーダ
*/
#include "GgPointShader.h"
#include "GgSimpleShader.h"

using namespace gg;

/*
** トラックボール処理
*/
static GgTrackball *tb = 0;

/*
** 光源データ
*/
static GgSimpleLight *light = 0;

/*
** 変換
*/
static GgPointTransform *dropsTrans = 0;
static GgSimpleTransform *bunnyTrans = 0;

/*
** 点データ
*/
static GgPoints *drops = 0;

/*
** OBJ データ
*/
static GgObj *bunny = 0;

/*
** 終了処理
*/
static void leave(void)
{
  // GgAttribute から派生したクラスのインスタンスで形状データに結合したものは，
  // 形状データを削除する際に自動的に削除されるので，ここで削除する必要はない．
  delete tb;
  delete drops;
  delete bunny;
}

/*
** 初期化処理
*/
static void init(void)
{
  // ゲームグラフィックス特論の都合にもとづく初期化
  ggInit();

  // 光源
  light = new GgSimpleLight();
  light->setDiffuse(1.0f, 1.0f, 1.0f);
  light->setSpecular(1.0f, 1.0f, 1.0f);
  light->setAmbient(0.2f, 0.2f, 0.2f);
  light->setPosition(0.0f, 0.0f, 5.0f);
  
  // 変換
  //    GgSimpleTransform は GgPointTransform を継承しているので，
  //    GgSimpleTransform を GgPointTransform として使うことができる．
  //    したがって GgPointTransform と GgSimpleTransform で同じ変換を共用できる．
  dropsTrans = new GgSimpleTransform();
  bunnyTrans = new GgSimpleTransform();
  
  // 点の初期位置
  const int npos = 100000;
  GLfloat (*pos)[3] = new GLfloat[npos][3];
  for (int i = 0; i < npos; ++i)
  {
#if 0
    // 立方体状にに散布
    pos[i][0] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    pos[i][1] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    pos[i][2] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
#elif 1
    // 円柱状に散布
    float r = sqrt(2.0f * (float)rand() / ((float)RAND_MAX + 1.0f));
    float t = 6.283185f * (float)rand() / ((float)RAND_MAX + 1.0f);
    pos[i][0] = r * cos(t);
    pos[i][1] = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    pos[i][2] = r * sin(t);
#else
    // 球状に散布
    float r = pow(3.0f * (float)rand() / (float)RAND_MAX, 1.0f / 3.0f);
    float t = 6.283185f * (float)rand() / ((float)RAND_MAX + 1.0f);
    float cp = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
    float sp = sqrt(1.0f - cp * cp);
    float ct = cos(t), st = sin(t);
    pos[i][0] = r * sp * ct;
    pos[i][1] = r * sp * st;
    pos[i][2] = r * cp;
#endif
  }
  
  // 点群
  GgPointShader *point = new GgPointShader();
  point->setTransform(dropsTrans);
  point->setMaterial(new GgPointMaterial(1.0f, 1.0f, 1.0f));
  drops = new GgPoints;
  drops->load(npos, pos);
  drops->setShader(point);
  delete[] pos;
  
  // 材質
  GgSimpleMaterial *color = new GgSimpleMaterial();
  color->setDiffuse(0.5f, 0.5f, 0.2f);
  color->setSpecular(0.5f, 0.5f, 0.5f);
  color->setAmbient(0.4f, 0.3f, 0.3f);
  color->setShininess(50.0f);
  
  // ウサギ
  GgSimpleShader *simple = new GgSimpleShader();
  simple->setTransform(bunnyTrans);
  simple->setLight(light);
  simple->setMaterial(color);
  bunny = new GgObj("bunny.obj", 2.0f);
  bunny->setShader(simple);
  
  // トラックボール処理
  tb = new GgTrackball;
  
  // 初期設定
  glClearColor(0.0f, 0.2f, 0.4f, 1.0f);
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  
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

  // 視野変換行列
  GgMatrix mv;
  mv.loadLookat(0.0f, 4.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
  light->loadModelviewMatrix(mv);
  dropsTrans->loadModelViewMatrix(mv);
  bunnyTrans->loadModelViewMatrix(mv * tb->get());
  
  // 図形の描画
  drops->draw();
  bunny->draw();

  // ダブルバッファリング
  glutSwapBuffers();
}

/*
** ウィンドウのリサイズ
*/
static void resize(int w, int h)
{
  // ウィンドウ全体に表示
  glViewport(0, 0, w, h);
  
  // 投影変換行列
  GgMatrix mp;
  mp.loadPerspective(0.6f, (GLfloat)w / (GLfloat)h, 1.0f, 10.0f);
  dropsTrans->loadProjectionMatrix(mp);
  bunnyTrans->loadProjectionMatrix(mp);

  // トラックボールする範囲
  tb->region(w, h);
}

/*
** キーボード処理
*/
static void keyboard(unsigned char key, int kx, int ky)
{
  switch (key)
  {
    // ESC か q か Q をタイプしたら終了
    case 'Q':
    case 'q':
    case '\033':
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
** 押されているボタン
*/
static int press = -1;

/*
** マウスボタンの操作
*/
static void mouse(int button, int state, int x, int y)
{
  switch (press = button)
  {
  case GLUT_LEFT_BUTTON:
    if (state == GLUT_DOWN)
    {
      // トラックボール開始
      tb->start(x, y);
      glutIdleFunc(idle);
    }
    else
    {
      // トラックボール停止
      tb->stop(x, y);
      glutIdleFunc(0);
    }
    break;
  case GLUT_RIGHT_BUTTON:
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
  switch (press)
  {
  case GLUT_LEFT_BUTTON:
    // トラックボール移動
    tb->motion(x, y);
    break;
  case GLUT_RIGHT_BUTTON:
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
  glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
  glutCreateWindow("Dropping");
  glutDisplayFunc(display);
  glutReshapeFunc(resize);
  glutKeyboardFunc(keyboard);
  glutMouseFunc(mouse);
  glutMotionFunc(motion);
  init();
  glutMainLoop();
  return 0;
}
