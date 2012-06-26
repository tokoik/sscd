/*
** 単純な陰影付け
*/
#include "GgSimpleShader.h"

/*
    シェーダのクラスを派生する場合，派生クラスで使用するシェーダプログラムも，
    基底クラスで使用するシェーダプログラムから「派生」して作成する．
    基底クラスのシェーダの attribute/uniform 変数を派生クラスでも使用する場合は，
    派生クラスでも同じ変数名で宣言する必要がある．
    この基底クラス GgPointShader のシェーダプログラムの変数 pv, mc, kdiff は，
    この GgSimpleShader クラスのシェーダプログラムにも存在しないといけない．
*/

using namespace gg;

/*
** コンストラクタ
*/
GgSimpleShader::GgSimpleShader(const char *vert, const char *frag,
  const char *geom, GLenum input, GLenum output,
  int nvarying, const char **varyings)
  : GgPointShader(vert, frag, geom, input, output, nvarying, varyings)
{
  // 光源を初期化する
  light = 0;

  // uniform 変数の場所のキューのポインタを初期化する
  nl = 0;
  
  // プログラム名を得る
  GLuint program = getProgram();
  
  // 頂点の法線の attribute 変数の場所を得る
  nvLoc = glGetAttribLocation(program, "nv");
  
  // 変換行列の数がキューに収まるなら
  if (nm + 2 <= sizeof mLoc / sizeof mLoc[0])
  {
    // 変換行列の uniform 変数の場所を得る
    mLoc[nm++] = glGetUniformLocation(program, "mw");
    mLoc[nm++] = glGetUniformLocation(program, "mg");
  }
  
  // 光源の数がキューに収まるなら
  if (nl + 4 <= sizeof lLoc / sizeof lLoc[0])
  {
    // 光源のパラメータの uniform 変数の場所を得る
    lLoc[nl++] = glGetUniformLocation(program, "ldiff");
    lLoc[nl++] = glGetUniformLocation(program, "lspec");
    lLoc[nl++] = glGetUniformLocation(program, "lamb");
    lLoc[nl++] = glGetUniformLocation(program, "lpos");
  }
  
  // 材質の数がキューに収まるなら
  if (nk + 3 <= sizeof kLoc / sizeof kLoc[0])
  {
    // 材質のパラメータの uniform 変数の場所を得る
    kLoc[nk++] = glGetUniformLocation(program, "kspec");
    kLoc[nk++] = glGetUniformLocation(program, "kamb");
    kLoc[nk++] = glGetUniformLocation(program, "kshi");
  }
}

/*
** シェーダの初期設定
*/
unsigned int GgSimpleShader::use(GLint *loc, unsigned int n) const
{
  // 基底クラスの use() を呼び出して既に設定されている attribute 変数の数を得る
  unsigned int i = GgPointShader::use(loc, n);

  // このクラスのシェーダで使用する attribute 変数の場所を追加する
  if (i < n) loc[i] = nvLoc;
  
  // 変換行列の uniform 変数に値を設定する
  getTransform()->use(mLoc, nm);

  // 光源の uniform 変数に値を設定する
  getLight()->use(lLoc, nl);
  
  // 材質の uniform 変数に値を設定する
  getMaterial()->use(kLoc, nk);

  // i にはこのクラスで追加した attribute 変数の場所の数を加算する
  return i + 1;
}
